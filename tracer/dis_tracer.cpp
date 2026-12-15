/*
 * Copyright 2026 Tadashi G. Takaoka
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#include "dis_tracer.h"

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <sstream>

#include "dis_formatter.h"
#include "text_printer.h"
#include "text_reader.h"

namespace libasm {
namespace tracer {

DisTracer::DisTracer(Disassembler &dis, const FlowTable &flow, const BinReader &memory)
    : _dis(dis),
      _flow(flow),
      _unit(dis.config().addressUnit()),
      _prefix("L"),
      _applied(-1),
      _errorout(nullptr),
      _errors(0),
      _listener(this),
      _printing(false),
      _insnAddr(0),
      _insnLen(0) {
    for (auto b = memory.begin(); b != nullptr; b = b->next())
        _blocks.push_back(Block{b->base(), b->size(), b->data(), std::vector<uint8_t>(b->size())});
    std::vector<std::string> initial;
    for (auto s = flow.states; s < flow.statesEnd; s++) {
        auto known = false;
        for (const auto option : _stateOptions)
            known |= strcmp(option, s->option) == 0;
        if (!known) {
            _stateOptions.push_back(s->option);
            _stateDirectives.push_back(s->directive);
            initial.push_back(s->initial);
        }
    }
    _states.push_back(initial);
    _printed = initial;
}

Error DisTracer::setOption(const char *name, const char *value) {
    for (size_t i = 0; i < _stateOptions.size(); i++) {
        if (strcmp(_stateOptions[i], name) == 0)
            _states[0][i] = value;
    }
    return _dis.setOption(name, value);
}

void DisTracer::addInline(uint32_t addr, uint32_t len, Inline what) {
    _inlines[addr] = std::make_pair(len, what);
}

void DisTracer::applyState(uint16_t state) {
    if (state == _applied)
        return;
    for (size_t i = 0; i < _stateOptions.size(); i++) {
        if (_applied < 0 || _states[_applied][i] != _states[state][i])
            _dis.setOption(_stateOptions[i], _states[state][i].c_str());
    }
    _applied = state;
}

/** The state after |insn| in |state|. */
uint16_t DisTracer::nextState(const Insn &insn, uint16_t state) {
    const auto width = static_cast<uint8_t>((_dis.config().opCodeWidth() + 7) / 8);
    auto values = _states[state];
    for (auto s = _flow.states; s < _flow.statesEnd; s++) {
        if (s->len * width > insn.length() || (s->bits && (s->at + 1) * width > insn.length()))
            continue;
        auto match = true;
        for (auto i = 0; match && i < s->len; i++)
            match = (unitAt(insn.bytes() + i * width, width) & ~s->vary[i]) == s->opc[i];
        if (match && s->bits && (unitAt(insn.bytes() + s->at * width, width) & s->bits) == 0)
            match = false;
        if (!match)
            continue;
        for (size_t i = 0; i < _stateOptions.size(); i++) {
            if (strcmp(_stateOptions[i], s->option) == 0)
                values[i] = s->value;
        }
    }
    for (size_t id = 0; id < _states.size(); id++) {
        if (_states[id] == values)
            return id;
    }
    _states.push_back(values);
    return _states.size() - 1;
}

SymbolTable *DisTracer::beginInsn(uint32_t addr, Directives &directives) {
    const auto it = _insnStates.find(addr);
    const uint16_t state = it == _insnStates.end() ? 0 : it->second;
    for (size_t i = 0; i < _stateOptions.size(); i++) {
        if (_printed[i] != _states[state][i])
            directives.emplace_back(_stateDirectives[i], _states[state][i].c_str());
    }
    _printed = _states[state];
    applyState(state);
    _printing = true;
    _insnAddr = addr;
    _insnLen = 1;
    while (role(addr + _insnLen) == R_BODY)
        _insnLen++;
    return &_listener;
}

const DisTracer::Block *DisTracer::blockOf(uint32_t addr) const {
    const auto byte = static_cast<uint64_t>(addr) * _unit;
    for (const auto &b : _blocks) {
        if (byte >= b.base && byte + _unit <= static_cast<uint64_t>(b.base) + b.size)
            return &b;
    }
    return nullptr;
}

uint8_t DisTracer::role(uint32_t addr) const {
    const auto b = blockOf(addr);
    return b ? b->roles[addr * _unit - b->base] : R_DATA;
}

void DisTracer::setRole(uint32_t addr, uint8_t role) {
    const auto byte = static_cast<uint64_t>(addr) * _unit;
    for (auto &b : _blocks) {
        if (byte < b.base || byte + _unit > static_cast<uint64_t>(b.base) + b.size)
            continue;
        for (auto i = 0; i < _unit; i++)
            b.roles[byte - b.base + i] = role;
    }
}

uint8_t DisTracer::byteAt(uint32_t addr, uint32_t offset) const {
    const auto b = blockOf(addr + offset / _unit);
    return b ? b->data[addr * _unit + offset - b->base] : 0;
}

uint32_t DisTracer::unitAt(const uint8_t *bytes, uint8_t width) const {
    uint32_t val = 0;
    for (auto i = 0; i < width; i++) {
        const auto pos = _dis.config().endian() == ENDIAN_BIG ? i : width - 1 - i;
        val = (val << 8) | bytes[pos];
    }
    return val;
}

void DisTracer::addEntry(uint32_t addr, const char *name) {
    if (name)
        _labels[addr] = name;
    _refs.insert(addr);
    _entries.push_back(addr);
}

uint32_t DisTracer::addressMask() const {
    return UINT32_MAX >> (32 - static_cast<uint8_t>(_dis.config().addressWidth()));
}

bool DisTracer::addReset() {
    const auto mask = addressMask();
    for (const auto &reset : _flow.resets) {
        if (reset.kind == RESET_NONE)
            break;
        const auto addr = reset.addr < 0 ? reset.addr & mask : reset.addr;
        if (reset.kind == RESET_ORIGIN || reset.kind == RESET_CDP1802) {
            if (role(addr) == R_DATA)
                continue;
            addEntry(addr);
            // X and P are 0, so that byte is the one at the program counter.
            if (reset.kind == RESET_CDP1802 && (byteAt(addr, 0) & ~1) == 0x70 && inside(addr + 2) &&
                    (byteAt(addr, 1) & 0x0F) == 0)
                addEntry(addr + 2);
            return true;
        }
        const uint8_t size = reset.size ? reset.size : mask > UINT16_MAX ? 4 : 2;
        auto found = true;
        for (auto i = 0; found && i < size; i++)
            found = inside(addr + i / _unit);
        if (!found)
            continue;
        uint8_t bytes[4];
        for (auto i = 0; i < size; i++)
            bytes[i] = byteAt(addr, i);
        auto target = unitAt(bytes, size);
        if (reset.kind == RESET_SEGMENT)
            target = ((target >> 8) & 0x7F0000) | (target & 0xFFFF);
        target &= mask;
        // All zeros or ones is an unprogrammed vector.
        if (target == 0 || target == (mask & (UINT32_MAX >> (32 - size * 8))) ||
                role(target) == R_DATA)
            continue;
        // Print as a pointer what a pointer directive can write.
        const auto skip = _dis.config().endian() == ENDIAN_BIG ? size - _flow.pointerSize : 0;
        const auto site = addr + skip / _unit;
        if (skip >= 0 && inside(site + pointerUnits() - 1) && readPointer(site) == target)
            _pointers[site] = 0;
        addEntry(target);
        return true;
    }
    return false;
}

void DisTracer::addLabel(uint32_t addr, const char *name) {
    _labels[addr] = name;
}

void DisTracer::addData(uint32_t addr, uint32_t len) {
    for (auto a = addr; a < addr + len; a++)
        setRole(a, R_DATA);
}

void DisTracer::addPointer(uint32_t site, bool code, uint32_t count) {
    addPointer(site, code, count, 0);
}

void DisTracer::addPointer(uint32_t site, bool code, uint32_t count, int32_t offset) {
    const auto units = pointerUnits();
    for (uint32_t i = 0; i < count; i++) {
        const auto s = site + i * units;
        if (!inside(s) || !inside(s + units - 1))
            continue;
        const auto target = codePointer(s, code ? offset : 0);
        _refs.insert(target);
        if (code)
            _entries.push_back(target);
    }
}

/** Mark the pointer at |site| and return its target, |offset| past the value. */
uint32_t DisTracer::codePointer(uint32_t site, int32_t offset) {
    _pointers[site] = offset;
    return readPointer(site) + offset;
}

namespace {

bool parseNumber(const std::string &word, uint32_t &val) {
    char *end;
    val = strtoul(word.c_str(), &end, 0);
    return !word.empty() && *end == 0;
}

bool parseSigned(const std::string &word, int32_t &val) {
    char *end;
    val = strtol(word.c_str(), &end, 0);
    return !word.empty() && *end == 0;
}

}  // namespace

bool DisTracer::readHints(TextReader &hints, TextPrinter &errorout) {
    for (auto scan = hints.readLine(); scan; scan = hints.readLine()) {
        std::string line(scan->str(), scan->size());
        const auto comment = line.find_first_of(";#");
        if (comment != std::string::npos)
            line.erase(comment);
        std::istringstream in(line);
        std::vector<std::string> words;
        std::string word;
        while (in >> word)
            words.push_back(word);
        if (words.empty())
            continue;
        const auto &key = words[0];
        const auto n = words.size();
        uint32_t addr, val = 1;
        int32_t offset = 0;
        auto ok = n >= 2 && parseNumber(words[1], addr);
        if (ok && key == "entry" && n <= 3) {
            addEntry(addr, n == 3 ? words[2].c_str() : nullptr);
        } else if (ok && key == "label" && n == 3) {
            addLabel(addr, words[2].c_str());
        } else if (ok && key == "data" && n == 3 && parseNumber(words[2], val)) {
            addData(addr, val);
        } else if (ok && (key == "codeptr" || key == "ptr") &&
                   (n == 2 || (n >= 3 && parseNumber(words[2], val))) &&
                   (n <= 3 || (n == 4 && key == "codeptr" && parseSigned(words[3], offset)))) {
            addPointer(addr, key == "codeptr", val, offset);
        } else if (ok && key == "noreturn" && n == 2) {
            addNoReturn(addr);
        } else if (ok && key == "inline" && (n == 3 || n == 4) && parseNumber(words[2], val) &&
                   (n == 3 || words[3] == "ptr" || words[3] == "codeptr")) {
            addInline(addr, val,
                    n == 3              ? INLINE_DATA
                    : words[3] == "ptr" ? INLINE_POINTER
                                        : INLINE_CODE);
        } else {
            errorout.format("%s:%d: invalid hint: %s\n", hints.name().c_str(), hints.lineno(),
                    std::string(scan->str(), scan->size()).c_str());
            return false;
        }
    }
    return true;
}

void DisTracer::push(uint32_t addr, uint16_t state) {
    _refs.insert(addr);
    _work.emplace_back(addr, state);
}

void DisTracer::error(uint32_t addr, const char *msg) {
    // Every path that reaches the same fault would report it again.
    if (!_errorAddrs.insert(addr).second)
        return;
    _errorout->format("trace: 0x%04X: %s\n", addr, msg);
    _errors++;
}

Error DisTracer::decode(uint32_t addr, Insn &insn) {
    const auto b = blockOf(addr);
    const auto offset = addr * _unit - b->base;
    BinReader::ByteReader reader(addr * _unit, b->size - offset, b->data + offset);
    char operands[256];
    _addrs.clear();
    _insnAddr = addr;
    _dis.decode(reader, insn, operands, sizeof(operands), &_listener);
    if (insn.isOK() && insn.hasContinue())
        _dis.decode(reader, insn, operands, sizeof(operands), &_listener);
    return insn.getError();
}

/** The offset of the opcode of |insn| past its prefixes. */
uint8_t DisTracer::opcodeAt(const Insn &insn) const {
    const auto width = static_cast<uint8_t>((_dis.config().opCodeWidth() + 7) / 8);
    auto pos = 0;
    while (pos + width <= insn.length()) {
        const auto unit = unitAt(insn.bytes() + pos, width);
        auto prefix = _flow.prefixes;
        while (prefix < _flow.prefixesEnd && *prefix != unit)
            prefix++;
        if (prefix == _flow.prefixesEnd)
            break;
        pos += width;
    }
    return pos;
}

/** The real mode address of a 16-bit far pointer; a 32-bit one has a selector. */
bool DisTracer::farTarget(const Insn &insn, uint32_t &target) const {
    const auto pointer = insn.bytes() + opcodeAt(insn) + 1;
    if (pointer + 4 != insn.bytes() + insn.length())
        return false;
    target = ((unitAt(pointer + 2, 2) << 4) + unitAt(pointer, 2)) & addressMask();
    return true;
}

const FlowRow *DisTracer::search(const Insn &insn) const {
    const auto width = static_cast<uint8_t>((_dis.config().opCodeWidth() + 7) / 8);
    const auto bytes = insn.bytes();
    const auto length = insn.length();
    const auto pos = opcodeAt(insn);
    for (auto row = _flow.rows; row < _flow.end; row++) {
        if (pos + row->len * width > length)
            continue;
        auto match = true;
        for (auto i = 0; match && i < row->len; i++)
            match = (unitAt(bytes + pos + i * width, width) & ~row->vary[i]) == row->opc[i];
        if (match)
            return row;
    }
    return nullptr;
}

int DisTracer::trace(TextPrinter &errorout) {
    _errorout = &errorout;
    if (_entries.empty() && !addReset() && !_blocks.empty())
        addEntry(_blocks.front().base / _unit);
    // Hinted entries claim their paths before any target found on the way.
    for (const auto entry : _entries)
        step(entry, 0);
    while (!_work.empty()) {
        const auto work = _work.back();
        _work.pop_back();
        step(work.first, work.second);
    }
    // A skip opcode printed as data names no operand.
    for (const auto &refs : _operandRefs) {
        if (role(refs.first) == R_START)
            _refs.insert(refs.second.begin(), refs.second.end());
    }
    for (const auto ref : _refs) {
        if (!inside(ref))
            continue;
        const auto at = anchor(ref);
        if (_labels.find(at) == _labels.end()) {
            // Labels follow the listing radix, octal or hexadecimal.
            const auto octal = _dis.listRadix() == RADIX_8;
            const auto bits = static_cast<int>(_dis.config().addressWidth());
            char buf[16];
            snprintf(buf, sizeof(buf), octal ? "%0*o" : "%0*X",
                    octal ? (bits + 2) / 3 : (bits + 3) / 4, at);
            _labels[at] = _prefix + buf;
        }
    }
    return _errors;
}

/** Follow one path from |addr| until it ends or joins a traced one. */
void DisTracer::step(uint32_t addr, uint16_t state) {
    auto delay = -1;  // delay slots left before the path ends
    applyState(state);
    while (delay != 0 && inside(addr) && role(addr) != R_START) {
        if (role(addr) == R_SKIP)
            return;
        if (role(addr) != R_NONE && !(role(addr) == R_BODY && skipTo(addr))) {
            error(addr,
                    role(addr) == R_DATA ? "path runs into data" : "path runs into an instruction");
            return;
        }
        Insn insn(addr);
        if (decode(addr, insn) != OK) {
            error(addr, insn.errorText_P());
            return;
        }
        const uint32_t units = insn.length() / _unit;
        for (uint32_t i = 1; i < units; i++) {
            if (!inside(addr + i) || role(addr + i) != R_NONE) {
                if (inside(addr + i) && skipOver(addr, insn, addr + i, state))
                    return;
                char msg[40];
                snprintf(msg, sizeof(msg), "instruction overlaps at 0x%04X", addr + i);
                error(addr, msg);
                return;
            }
        }
        setRole(addr, R_START);
        for (uint32_t i = 1; i < units; i++)
            setRole(addr + i, R_BODY);
        if (!_addrs.empty())
            _operandRefs[addr] = _addrs;
        if (state)
            _insnStates[addr] = state;
        state = nextState(insn, state);
        applyState(state);
        auto next = addr + units;
        if (delay > 0) {
            delay--;
            addr = next;
            continue;
        }
        const auto row = search(insn);
        const auto flow = row ? row->flow : F_NEXT;
        auto known = false;
        uint32_t target = 0;
        if (row) {
            switch (row->target) {
            case T_ADDR:
                known = !_addrs.empty();
                if (known)
                    target = _addrs.back() + row->base;
                break;
            case T_OPCODE: {
                const auto width = static_cast<uint8_t>((_dis.config().opCodeWidth() + 7) / 8);
                known = true;
                target = (unitAt(insn.bytes(), width) & row->vary[0]) * row->arg + row->base;
                break;
            }
            case T_VECTOR:
            case T_OPVECTOR:
            case T_POINTER: {
                const auto width = static_cast<uint8_t>((_dis.config().opCodeWidth() + 7) / 8);
                uint32_t site = _addrs.empty() ? 0 : _addrs.back();
                if (row->target == T_VECTOR) {
                    site = row->base;
                } else if (row->target == T_OPVECTOR) {
                    site = (unitAt(insn.bytes(), width) & row->vary[0]) * row->arg + row->base;
                }
                known = (row->target != T_POINTER || !_addrs.empty()) && inside(site);
                if (known)
                    target = codePointer(site, _flow.codeOffset);
                break;
            }
            case T_OPERAND:
                known = true;
                target = codePointer(addr + row->base, 0);
                break;
            case T_FAR:
                known = farTarget(insn, target);
                break;
            case T_SKIP:
                known = true;
                target = next + row->base;
                if (row->base == 0 && inside(next)) {
                    Insn skipped(next);
                    if (decode(next, skipped) == OK)
                        target = next + skipped.length() / _unit;
                }
                break;
            default:
                break;
            }
        }
        if (known && inside(target))
            push(target, state);
        auto ends = flow == F_JUMP || flow == F_RETURN || flow == F_HALT;
        if (flow == F_CALL && (_noReturn.count(addr) || (known && _noReturn.count(target))))
            ends = true;
        const auto in = flow == F_CALL && known ? _inlines.find(target) : _inlines.end();
        if (in != _inlines.end()) {
            if (in->second.second != INLINE_DATA && inside(next)) {
                const auto pointer = codePointer(next, 0);
                _refs.insert(pointer);
                if (in->second.second == INLINE_CODE && inside(pointer))
                    push(pointer, state);
            }
            next += in->second.first;
        }
        if (ends) {
            if (row->delay == 0)
                return;
            delay = row->delay;
        }
        addr = next;
    }
}

bool DisTracer::hasFlow(const Insn &insn) const {
    const auto row = search(insn);
    return row && row->flow != F_NEXT;
}

/**
 * A path reached |addr| inside an instruction without flow, which skips the
 * instructions from |addr| when they end where it does: an opcode in front of
 * them, like "FCB $8C" (CMPX #) on the 6809. The opcode becomes data.
 */
bool DisTracer::skipTo(uint32_t addr) {
    const auto at = anchor(addr);
    Insn insn(at);
    if (decode(at, insn) != OK || hasFlow(insn))
        return false;
    const auto end = at + insn.length() / _unit;
    auto next = addr;
    while (next < end) {
        Insn skipped(next);
        if (decode(next, skipped) != OK)
            return false;
        next += skipped.length() / _unit;
    }
    if (next != end)
        return false;
    for (auto a = at; a < addr; a++)
        setRole(a, R_SKIP);
    for (auto a = addr; a < end; a++)
        setRole(a, R_NONE);
    _insnStates.erase(at);
    return true;
}

/**
 * |insn| at |addr| without flow overlaps traced instructions from |at|, which
 * end where it does; it skips them, and its opcode becomes data.
 */
bool DisTracer::skipOver(uint32_t addr, const Insn &insn, uint32_t at, uint16_t state) {
    const auto end = addr + insn.length() / _unit;
    if (hasFlow(insn) || role(at) != R_START || role(end) == R_BODY)
        return false;
    for (auto a = at; a < end; a++) {
        if (role(a) != R_START && role(a) != R_BODY)
            return false;
    }
    for (auto a = addr; a < at; a++)
        setRole(a, R_SKIP);
    _work.emplace_back(end, state);  // falls through without a label
    return true;
}

bool DisTracer::isInsn(uint32_t addr) const {
    return role(addr) == R_START;
}

/** Print the data or the pointer at |addr|; returns its units. */
uint32_t DisTracer::setData(DisFormatter &formatter, uint32_t addr, bool upperHex) {
    const auto &disassembler = _dis;
    const auto &flow = _flow;
    const uint32_t unit = disassembler.config().addressUnit();
    const auto pointer = isPointer(addr);
    const uint32_t size = pointer ? flow.pointerSize : unit;
    // Without a directive, each value is a line of its own.
    const auto bare = *(pointer ? flow.pointer : flow.data) == 0;
    auto units = pointer ? pointerUnits() : dataUnits(addr, bare ? 1 : 8 / unit);
    if (units == 0)
        units = 1;
    // A directive may wrap its operand, as "DC A(%s)" does.
    const std::string directive{pointer ? flow.pointer : flow.data};
    const auto space = directive.find(' ');
    const auto wrap = space == std::string::npos ? std::string("%s") : directive.substr(space + 1);
    const auto hole = wrap.find("%s");
    formatter.setDirective(addr, directive.substr(0, space).c_str());
    auto &insn = formatter.insn();
    auto &operands = formatter.operands();
    const auto bytes = units * unit;
    const auto big = disassembler.config().endian() == ENDIAN_BIG;
    for (uint32_t i = 0; i < bytes; i++)
        insn.emitByte(byteAt(addr, i));
    for (uint32_t i = 0; i < bytes; i += size) {
        uint32_t val = 0;
        for (uint32_t j = 0; j < size; j++)
            val = (val << 8) | insn.bytes()[i + (big ? j : size - 1 - j)];
        if (i)
            operands.comma();
        operands.rtext(wrap.substr(0, hole).c_str());
        const auto symbol = pointer ? pointerSymbol(addr) : nullptr;
        if (symbol) {
            operands.rtext(symbol);
        } else {
            StrCaseBuffer out{operands, upperHex};
            const auto bits = static_cast<int8_t>(size * 8);
            if (disassembler.listRadix() == RADIX_8) {
                disassembler.formatter().formatOct(out, val, bits).over(operands);
            } else {
                disassembler.formatter().formatHex(out, val, bits).over(operands);
            }
        }
        operands.rtext(wrap.substr(hole + 2).c_str());
    }
    if (bare) {
        insn.nameBuffer().text(operands.str());
        operands.reset();
    }
    return units;
}

bool DisTracer::isPointer(uint32_t addr) const {
    if (_pointers.count(addr) == 0 || addr * _unit % _flow.pointerAlign)
        return false;
    const auto units = pointerUnits();
    for (uint32_t i = 0; i < units; i++) {
        const auto r = role(addr + i);
        if (!inside(addr + i) || r == R_START || r == R_BODY)
            return false;
        if (i && _labels.find(addr + i) != _labels.end())
            return false;
    }
    return true;
}

uint32_t DisTracer::dataUnits(uint32_t addr, uint32_t max) const {
    const auto block = blockOf(addr);
    uint32_t n = 0;
    while (n < max && blockOf(addr + n) == block) {
        const auto a = addr + n;
        if (role(a) == R_START || role(a) == R_BODY)
            break;
        if (n && (_labels.find(a) != _labels.end() || isPointer(a)))
            break;
        n++;
    }
    return n;
}

const char *DisTracer::labelAt(uint32_t addr, char &end) const {
    const auto it = _labels.find(addr);
    end = _flow.labelEnd;
    return it == _labels.end() ? nullptr : it->second.c_str();
}

uint32_t DisTracer::readPointer(uint32_t addr) const {
    uint8_t bytes[4];
    const auto size = _flow.pointerSize;
    for (auto i = 0; i < size; i++)
        bytes[i] = byteAt(addr, i);
    return unitAt(bytes, size);
}

uint32_t DisTracer::anchor(uint32_t addr) const {
    while (role(addr) == R_BODY)
        addr--;
    return addr;
}

/** The label of |val|, or a label plus an offset into an instruction. */
const char *DisTracer::symbolOf(uint32_t val) {
    if (!inside(val))
        return nullptr;
    const auto at = anchor(val);
    const auto it = _labels.find(at);
    if (it == _labels.end())
        return nullptr;
    _symbol = it->second;
    if (at != val)
        _symbol += "+" + std::to_string(val - at);
    return _symbol.c_str();
}

/** The symbol of the pointer at |site|, less the offset to its target. */
const char *DisTracer::pointerSymbol(uint32_t site) {
    const auto offset = _pointers[site];
    if (symbolOf(readPointer(site) + offset) == nullptr)
        return nullptr;
    if (offset)
        _symbol += (offset > 0 ? "-" : "+") + std::to_string(offset > 0 ? offset : -offset);
    return _symbol.c_str();
}

const char *DisTracer::address(uint32_t val, uint8_t space) {
    if (space != SPACE_PROGRAM)
        return nullptr;
    if (!_printing) {
        _addrs.push_back(val);
        return nullptr;
    }
    return _insnLen ? symbolOf(val) : nullptr;
}

/** A plain number is symbolic only where a pointer in this instruction holds it. */
const char *DisTracer::number(uint32_t val) {
    if (!_printing || _insnLen == 0)
        return nullptr;
    const auto units = pointerUnits();
    const auto end = _insnAddr + _insnLen;
    for (auto it = _pointers.upper_bound(_insnAddr);
            it != _pointers.end() && it->first + units <= end; ++it) {
        if (readPointer(it->first) == val)
            return pointerSymbol(it->first);
    }
    return nullptr;
}

const char *DisTracer::Listener::lookupValue(const Value &val) const {
    return val.isSigned() ? nullptr : _tracer->number(val.getUnsigned());
}

const char *DisTracer::Listener::lookupAddress(const Value &val, uint8_t space) const {
    return val.isSigned() ? nullptr : _tracer->address(val.getUnsigned(), space);
}

}  // namespace tracer
}  // namespace libasm

// Local Variables:
// mode: c++
// c-basic-offset: 4
// tab-width: 4
// End:
// vim: set ft=cpp et ts=4 sw=4:
