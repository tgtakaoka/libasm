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

#ifndef __LIBASM_DIS_TRACER_H__
#define __LIBASM_DIS_TRACER_H__

#include <map>
#include <set>
#include <string>
#include <vector>

#include "bin_reader.h"
#include "dis_base.h"
#include "dis_driver.h"
#include "dis_flow.h"

namespace libasm {
namespace driver {
struct TextPrinter;
struct TextReader;
}  // namespace driver

namespace tracer {

using driver::BinReader;
using driver::DisFormatter;
using driver::TextPrinter;
using driver::TextReader;

/**
 * Follows control flow from entry points through memory with a
 * disassembler and its flow table, so that only reached bytes are
 * disassembled as instructions and addresses are printed as labels.
 * Addresses are in the CPU's address units.
 */
struct DisTracer final : driver::DisPlan {
    DisTracer(Disassembler &dis, const FlowTable &flow, const BinReader &memory);

    void setLabelPrefix(const char *prefix) { _prefix = prefix; }
    bool inside(uint32_t addr) const { return blockOf(addr) != nullptr; }
    void addEntry(uint32_t addr, const char *name = nullptr);
    /** Enter where the CPU starts after a reset; returns false if that isn't in memory. */
    bool addReset();
    void addLabel(uint32_t addr, const char *name);
    void addData(uint32_t addr, uint32_t len);
    /** |count| pointers from |site|, which are entries plus |offset| when |code|. */
    void addPointer(uint32_t site, bool code, uint32_t count = 1);
    void addPointer(uint32_t site, bool code, uint32_t count, int32_t offset);
    void addNoReturn(uint32_t addr) { _noReturn.insert(addr); }
    /** What follows a call to |addr|, which returns past it. */
    enum Inline : uint8_t {
        INLINE_DATA = 0,     // |len| units of data
        INLINE_POINTER = 1,  // a pointer, then data up to |len| units
        INLINE_CODE = 2,     // a pointer to code, then data up to |len| units
    };
    void addInline(uint32_t addr, uint32_t len, Inline what = INLINE_DATA);
    /** Set a disassembler option, also as the value at entries when the flow table changes it. */
    Error setOption(const char *name, const char *value);
    /**
     * Read hints, one per line: "entry ADDR [NAME]", "label ADDR NAME",
     * "data ADDR LEN", "codeptr SITE [COUNT [OFFSET]]", "ptr SITE [COUNT]",
     * "noreturn ADDR" (a call to ADDR, or the call at ADDR, doesn't
     * return) and "inline ADDR LEN [ptr|codeptr]"; ';' or '#' starts a
     * comment. Returns false after printing an error for a bad line.
     */
    bool readHints(TextReader &hints, TextPrinter &errorout);

    /**
     * Follow every path, from the reset or else the first address when there
     * is no entry; returns the number of errors printed to |errorout|.
     */
    int trace(TextPrinter &errorout);

    // DisPlan, for printing the traced memory.
    const char *labelAt(uint32_t addr, char &end) const override;
    bool isInsn(uint32_t addr) const override;
    uint32_t setData(DisFormatter &formatter, uint32_t addr, bool upperHex) override;
    SymbolTable *beginInsn(uint32_t addr, Directives &directives) override;
    void endInsn() override { _insnLen = 0; }

    /** The flow row that |insn| matches, or nullptr. */
    const FlowRow *search(const Insn &insn) const;

private:
    /** The disassembler's numbers and addresses come through here. */
    struct Listener final : SymbolTable {
        Listener(DisTracer *tracer) : _tracer(tracer) {}
        const char *lookupValue(const Value &val) const override;
        const char *lookupAddress(const Value &val, uint8_t space) const override;
        bool hasSymbol(const StrScanner &) const override { return false; }
        const Value *lookupSymbol(const StrScanner &) const override { return nullptr; }
        const Functor *lookupFunction(const StrScanner &) const override { return nullptr; }

    private:
        DisTracer *const _tracer;
    };

    enum Role : uint8_t {
        R_NONE = 0,
        R_START = 1,  // first byte of an instruction
        R_BODY = 2,   // other bytes of an instruction
        R_DATA = 3,   // never traced
        R_SKIP = 4,   // opcode that skips the instructions in its operand
    };

    struct Block {
        uint32_t base;  // byte address
        uint32_t size;
        const uint8_t *data;
        std::vector<uint8_t> roles;
    };

    Disassembler &_dis;
    const FlowTable &_flow;
    const uint8_t _unit;
    std::vector<Block> _blocks;
    std::string _prefix;
    std::vector<uint32_t> _entries;
    std::vector<std::pair<uint32_t, uint16_t>> _work;  // address and state
    std::map<uint32_t, std::pair<uint32_t, Inline>> _inlines;
    // Path states: the values of the options state rows change, by state id.
    std::vector<const char *> _stateOptions;
    std::vector<const char *> _stateDirectives;
    std::vector<std::vector<std::string>> _states;
    std::map<uint32_t, uint16_t> _insnStates;
    int _applied;
    std::vector<std::string> _printed;  // as the assembler sets them
    std::map<uint32_t, std::string> _labels;
    std::set<uint32_t> _refs;
    std::map<uint32_t, std::vector<uint32_t>> _operandRefs;  // by instruction
    std::map<uint32_t, int32_t> _pointers;  // site and the offset to its target
    std::set<uint32_t> _noReturn;
    TextPrinter *_errorout;
    std::set<uint32_t> _errorAddrs;
    int _errors;

    // Per decode: the program addresses printed, and the instruction.
    Listener _listener;
    std::vector<uint32_t> _addrs;
    std::string _symbol;
    bool _printing;
    uint32_t _insnAddr;
    uint8_t _insnLen;

    const Block *blockOf(uint32_t addr) const;
    uint8_t role(uint32_t addr) const;
    void setRole(uint32_t addr, uint8_t role);
    uint32_t unitAt(const uint8_t *bytes, uint8_t width) const;
    Error decode(uint32_t addr, Insn &insn);
    uint8_t opcodeAt(const Insn &insn) const;
    bool farTarget(const Insn &insn, uint32_t &target) const;
    uint32_t addressMask() const;
    void error(uint32_t addr, const char *msg);
    bool isPointer(uint32_t addr) const;
    /** The number of data units at |addr|, |max| at most. */
    uint32_t dataUnits(uint32_t addr, uint32_t max) const;
    uint32_t readPointer(uint32_t addr) const;
    uint32_t pointerUnits() const { return (_flow.pointerSize + _unit - 1) / _unit; }
    /** The byte at |offset| bytes from |addr|. */
    uint8_t byteAt(uint32_t addr, uint32_t offset) const;
    const char *symbolOf(uint32_t addr);
    const char *pointerSymbol(uint32_t site);
    uint32_t codePointer(uint32_t site, int32_t offset);
    void push(uint32_t addr, uint16_t state = 0);
    void step(uint32_t addr, uint16_t state);
    void applyState(uint16_t state);
    uint16_t nextState(const Insn &insn, uint16_t state);
    uint32_t anchor(uint32_t addr) const;
    bool hasFlow(const Insn &insn) const;
    bool skipTo(uint32_t addr);
    bool skipOver(uint32_t addr, const Insn &insn, uint32_t at, uint16_t state);
    const char *number(uint32_t val);
    const char *address(uint32_t val, uint8_t space);
};

}  // namespace tracer
}  // namespace libasm

#endif

// Local Variables:
// mode: c++
// c-basic-offset: 4
// tab-width: 4
// End:
// vim: set ft=cpp et ts=4 sw=4:
