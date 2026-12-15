/*
 * Copyright 2021 Tadashi G. Takaoka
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

#include "dis_mc6805.h"
#include "reg_mc6805.h"
#include "table_mc6805.h"

namespace libasm {
namespace mc6805 {

using namespace reg;

namespace {

const char OPT_INT_PCBITS[] = "pc-bits";
const char OPT_DESC_PCBITS[] = "program counter width in bit, default 13, fixed 16 on 68HC08/68HCS08";

}  // namespace

const ValueFormatter::Plugins &DisMc6805::defaultPlugins() {
    return ValueFormatter::Plugins::motorola();
}

DisMc6805::DisMc6805(const ValueFormatter::Plugins &plugins)
    : Disassembler(plugins, &_opt_pc_bits),
      Config(TABLE),
      _opt_pc_bits(this, &DisMc6805::setPcBits, OPT_INT_PCBITS, OPT_DESC_PCBITS) {
    reset();
}

AddressWidth DisMc6805::addressWidth() const {
    return is08() ? ADDRESS_16BIT : AddressWidth(_pc_bits == 0 ? 13 : _pc_bits);
}

void DisMc6805::reset() {
    Disassembler::reset();
    setPcBits(0);
}

Error DisMc6805::setPcBits(int32_t value) {
    if (value >= 0 && value <= 16) {
        _pc_bits = value;
        return OK;
    }
    return OVERFLOW_RANGE;
}

void DisMc6805::decodeDirectPage(DisInsn &insn, StrBuffer &out) const {
    const uint8_t dir = insn.readByte();
    const auto label = lookup(dir, 0, SPACE_PROGRAM);
    if (label) {
        out.letter('<').rtext(label);
    } else {
        outAbsAddr(out, dir, 8);
    }
}

void DisMc6805::decodeExtended(DisInsn &insn, StrBuffer &out) const {
    const Config::uintptr_t addr = insn.readUint16();
    const auto error = insn.setErrorIf(out, checkAddr(addr));
    const auto label = lookup(addr, 0, SPACE_PROGRAM);
    if (label) {
        out.letter('>').rtext(label);
    } else {
        if (addr < 0x100)
            out.letter('>');
        outAbsAddr(out, addr, error ? ADDRESS_16BIT : 0);
    }
}

void DisMc6805::decodeIndexed(DisInsn &insn, StrBuffer &out, AddrMode mode) const {
    if (mode == M_IX0) {
        outRegName(out.letter(','), REG_X);
    } else if (mode == M_IX0P) {
        outRegName(out, REG_X).letter('+');
    } else if (mode == M_IX1 || mode == M_IX1P || mode == M_SP1) {
        const uint8_t disp8 = insn.readByte();
        outDec(out, disp8, 8).letter(',');
        outRegName(out, mode == M_SP1 ? REG_SP : REG_X);
        if (mode == M_IX1P)
            out.letter('+');
    } else if (mode == M_IX2 || mode == M_SP2) {
        const uint16_t disp16 = insn.readUint16();
        if (disp16 < 0x100)
            out.letter('>');
        // A 16-bit SP offset is a plain number, not an address.
        const auto space = (mode == M_SP2) ? SPACE_NONE : SPACE_PROGRAM;
        outAbsAddr(out, disp16, ADDRESS_16BIT, space).letter(',');
        outRegName(out, mode == M_SP2 ? REG_SP : REG_X);
    }
}

void DisMc6805::decodeRelative(DisInsn &insn, StrBuffer &out) const {
    const auto delta = static_cast<int8_t>(insn.readByte());
    const auto base = insn.address() + insn.length();
    const auto target = base + delta;
    insn.setErrorIf(out, checkAddr(target));
    outRelAddr(out, target, insn.address(), 8);
}

void DisMc6805::decodeOperand(DisInsn &insn, StrBuffer &out, AddrMode mode) const {
    if (mode == M_GEN1 || mode == M_GEN2 || mode == M_IX10) {
        switch (insn.opCode() & 0xF0) {
        case 0xA0:
            out.letter('#');
            outHex(out, insn.readByte(), 8);
            break;
        case 0xB0:
            decodeDirectPage(insn, out);
            break;
        case 0xC0:
            decodeExtended(insn, out);
            break;
        case 0xD0:
            decodeIndexed(insn, out, M_IX2);
            break;
        case 0x60:
        case 0xE0:
            decodeIndexed(insn, out, M_IX1);
            break;
        case 0x70:
        case 0xF0:
            decodeIndexed(insn, out, M_IX0);
            break;
        }
        return;
    }
    switch (mode) {
    case M_DIR:
        decodeDirectPage(insn, out);
        break;
    case M_EXT:
        return decodeExtended(insn, out);
    case M_IX1:
    case M_IX0:
    case M_IX2:
    case M_IX0P:
    case M_IX1P:
    case M_SP1:
    case M_SP2:
        decodeIndexed(insn, out, mode);
        break;
    case M_REGX:
        outRegName(out, REG_X);  // only for DBNZ X,rel8
        break;
    case M_REL:
        decodeRelative(insn, out);
        break;
    case M_IMM:
        out.letter('#');
        outHex(out, insn.readByte(), 8);
        break;
    case M_IM16:
        out.letter('#');
        outHex(out, insn.readUint16(), 16);
        break;
    case M_SIM8:
        out.letter('#');
        outHex(out, insn.readByte(), -8);
        break;
    case M_BNO:
        outHex(out, (insn.opCode() >> 1) & 7, 3);
        break;
    default:
        break;
    }
}

Error DisMc6805::decodeImpl(DisMemory &memory, Insn &_insn, StrBuffer &out) const {
    DisInsn insn(_insn, memory, out);
    const auto opc = insn.readByte();
    insn.setOpCode(opc);
    if (isPrefix(cpuType(), opc)) {
        insn.setPrefix(opc);
        insn.setOpCode(insn.readByte());
        if (insn.getError())
            return _insn.setError(insn);
    }
    if (searchOpCode(cpuType(), insn, out))
        return _insn.setError(insn);

    decodeOperand(insn, out, insn.mode1());
    const auto mode2 = insn.mode2();
    if (mode2 != M_NONE) {
        decodeOperand(insn, out.comma(), mode2);
        const auto mode3 = insn.mode3();
        if (mode3 != M_NONE)
            decodeOperand(insn, out.comma(), mode3);
    }
    return _insn.setError(insn);
}

}  // namespace mc6805
}  // namespace libasm

// Local Variables:
// mode: c++
// c-basic-offset: 4
// tab-width: 4
// End:
// vim: set ft=cpp et ts=4 sw=4:
