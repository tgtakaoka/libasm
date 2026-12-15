/*
 * Copyright 2020 Tadashi G. Takaoka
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

#include "dis_z8000.h"
#include "reg_z8000.h"
#include "table_z8000.h"

namespace libasm {
namespace z8000 {

using namespace reg;
using namespace text::option;

namespace {

constexpr char OPT_BOOL_SHORT_DIRECT[] = "short-direct";
constexpr char OPT_DESC_SHORT_DIRECT[] = "use |addr| for short direct notation";
constexpr char OPT_BOOL_SEGMENTED_ADDR[] = "segmented-addr";
constexpr char OPT_DESC_SEGMENTED_ADDR[] = "use <<segment>> notation";
constexpr char OPT_BOOL_EXTERN_SYMBOL[] = "extern-symbol";
constexpr char OPT_DESC_EXTERN_SYMBOL[] = "emit direct address as seg_SS_off_XXXX symbol";
constexpr char OPT_BOOL_SP_ALIAS[] = "sp-alias";
constexpr char OPT_DESC_SP_ALIAS[] = "use SP for the stack pointer";

}  // namespace

const ValueFormatter::Plugins &DisZ8000::defaultPlugins() {
    return ValueFormatter::Plugins::zilog();
}

DisZ8000::DisZ8000(const ValueFormatter::Plugins &plugins)
    : Disassembler(plugins, &_opt_fpu),
      Config(TABLE),
      _opt_fpu(this, &Config::setFpuName, OPT_TEXT_FPU, OPT_DESC_FPU, &_opt_shortDirect),
      _opt_shortDirect(this, &DisZ8000::setShortDirect, OPT_BOOL_SHORT_DIRECT,
              OPT_DESC_SHORT_DIRECT, &_opt_segmentedAddr),
      _opt_segmentedAddr(this, &DisZ8000::setSegmentedAddr, OPT_BOOL_SEGMENTED_ADDR,
              OPT_DESC_SEGMENTED_ADDR, &_opt_externSymbol),
      _opt_externSymbol(this, &DisZ8000::setExternSymbol, OPT_BOOL_EXTERN_SYMBOL,
              OPT_DESC_EXTERN_SYMBOL, &_opt_spAlias),
      _opt_spAlias(this, &DisZ8000::setSpAlias, OPT_BOOL_SP_ALIAS, OPT_DESC_SP_ALIAS) {
    reset();
}

void DisZ8000::reset() {
    Disassembler::reset();
    setFpuType(FPU_NONE);
    setShortDirect(true);
    setSegmentedAddr(true);
    setExternSymbol(false);
    setSpAlias(false);
}

Error DisZ8000::setShortDirect(bool enable) {
    _shortDirect = enable;
    return OK;
}

Error DisZ8000::setSegmentedAddr(bool enable) {
    _segmentedAddr = enable;
    return OK;
}

Error DisZ8000::setExternSymbol(bool enable) {
    _externSymbol = enable;
    return OK;
}

Error DisZ8000::setSpAlias(bool enable) {
    _spAlias = enable;
    return OK;
}

// The Z8070 is off by default, so its instructions re-assemble only when
// the source turns it on.
bool DisZ8000::currentOption(const char *&name, const char *&value) const {
    if (fpuType() != FPU_NONE) {
        name = "fpu";
        value = "on";
        return true;
    }
    return false;
}

void DisZ8000::decodeImmediate(DisInsn &insn, StrBuffer &out, AddrMode mode, OprSize size) const {
    out.letter('#');
    if (mode == M_IM8) {
        outHex(out, insn.opCode() & 0xFF, 8);
    } else if (mode == M_SCNT || mode == M_NCNT) {
        auto data = insn.readUint16();
        if (size == SZ_BYTE && (data & 0xFF00) != 0)
            insn.setErrorIf(out, ILLEGAL_OPERAND);
        const auto count =
                (size == SZ_BYTE) ? static_cast<int8_t>(data) : static_cast<int16_t>(data);
        if (count < 0) {
            searchOpCodeAlias(_cpuSpec, insn, out);
            data = -count;
        }
        if (size == SZ_BYTE && data > 8)
            insn.setErrorIf(out, ILLEGAL_OPERAND);
        if (size == SZ_WORD && data > 16)
            insn.setErrorIf(out, ILLEGAL_OPERAND);
        if (size == SZ_QUAD && data > 32)
            insn.setErrorIf(out, ILLEGAL_OPERAND);
        outDec(out, data, 6);
    } else if (size == SZ_BYTE) {
        outHex(out, insn.readUint16(), 8);
    } else if (size == SZ_WORD) {
        outHex(out, insn.readUint16(), 16);
    } else if (size == SZ_QUAD) {
        outHex(out, insn.readUint32(), 32);
    }
}

void DisZ8000::decodeFlags(DisInsn &insn, StrBuffer &out, uint8_t flags) const {
    flags &= 0xF;
    if (flags == 0)
        insn.setErrorIf(out, OPCODE_HAS_NO_EFFECT);
    outFlagNames(out, flags);
}

void DisZ8000::decodeGeneralRegister(
        DisInsn &insn, StrBuffer &out, AddrMode mode, uint8_t num) const {
    auto size = insn.size();
    if (mode == M_DBLR)
        size = OprSize(size + 1);
    if (mode == M_IR || mode == M_BA || mode == M_BX)
        size = SZ_ADDR;
    if (mode == M_WR || mode == M_WR07 || mode == M_IRIO)
        size = SZ_WORD;

    if (mode == M_IR || mode == M_IRIO)
        out.letter('@');

    if (mode == M_WR07 && num >= 8)
        insn.setErrorIf(out, REGISTER_NOT_ALLOWED);
    if ((mode == M_IR || mode == M_IRIO) && num == 0)
        insn.setErrorIf(out, REGISTER_NOT_ALLOWED);
    if (insn.isTranslateInsn()) {
        if (mode == M_IR && num < 2)
            insn.setErrorIf(out, REGISTER_NOT_ALLOWED);
        if (mode == M_WR && num == 1)
            insn.setErrorIf(out, REGISTER_NOT_ALLOWED);
    }
    if (insn.isCheckRegisterOverlap())
        checkRegisterOverlap(insn, out);

    RegName reg;
    if (!decodeRegNum(segmentedModel(), num, size, reg))
        insn.setErrorIf(out, ILLEGAL_REGISTER);
    outRegName(out, reg, _spAlias ? stackPointer(segmentedModel()) : REG_UNDEF);
}

void DisZ8000::decodeControlRegister(
        DisInsn &insn, StrBuffer &out, uint8_t ctlNum, OprSize size) const {
    const auto reg = decodeCtlReg(segmentedModel(), ctlNum);
    if (reg == REG_UNDEF)
        insn.setErrorIf(out, UNKNOWN_REGISTER);
    if (size == SZ_BYTE && reg != REG_FLAGS)
        insn.setErrorIf(out, ILLEGAL_SIZE);
    if (size == SZ_WORD && reg == REG_FLAGS)
        insn.setErrorIf(out, ILLEGAL_SIZE);
    outCtlName(out, reg);
}

void DisZ8000::decodeBaseAddressing(
        DisInsn &insn, StrBuffer &out, AddrMode mode, uint8_t num) const {
    num &= 0xf;
    if (num == 0)
        insn.setErrorIf(out, REGISTER_NOT_ALLOWED);
    decodeGeneralRegister(insn, out, mode, num);
    out.letter('(');
    if (mode == M_BA) {
        outHex(out.letter('#'), insn.readUint16(), -16);
    } else {  // M_BX
        decodeGeneralRegister(insn, out, M_WR, insn.postfix() >> 8);
    }
    out.letter(')');
}

void DisZ8000::decodeGenericAddressing(
        DisInsn &insn, StrBuffer &out, AddrMode mode, uint8_t num) const {
    num &= 0xF;
    const auto addressing = insn.opCode() >> 14;
    if (addressing == 0) {
        if (num == 0) {
            if (mode == M_GENI) {
                constexpr Config::opcode_t LDB_R_GENI = 0x2000;
                if ((insn.opCode() & ~0x000F) == LDB_R_GENI)
                    insn.setErrorIf(out, SUBOPTIMAL_INSTRUCTION);
                return decodeImmediate(insn, out, M_IM, insn.size());  // M_IM
            }
        }
        return decodeGeneralRegister(insn, out, M_IR, num);  // M_IR
    }
    if (addressing == 2) {
        if (mode == M_GENA)
            insn.setErrorIf(out, REGISTER_NOT_ALLOWED);
        return decodeGeneralRegister(insn, out, mode, num);  // M_R
    }
    if (addressing == 1) {  // M_DA/M_X
        decodeDirectAddress(insn, out, num == 0 ? M_DA : mode);
        if (num) {
            out.letter('(');
            decodeGeneralRegister(insn, out, M_WR, num);
            out.letter(')');
        }
    }
}

void DisZ8000::decodeDirectAddress(DisInsn &insn, StrBuffer &out, AddrMode mode) const {
    const auto align = mode == M_DA && isWordSize(insn.size());
    const auto val16 = insn.readUint16();
    if (segmentedModel()) {
        const auto seg = (val16 >> 8) & 0x7F;
        uint16_t disp = val16 & 0xFF;
        auto shortDirect = _shortDirect && !_gnuAs;
        if (val16 & 0x8000) {
            if (disp)
                insn.setErrorIf(out, ILLEGAL_OPERAND);
            disp = insn.readUint16();
            shortDirect = false;
        }
        const auto addr = (static_cast<Config::uintptr_t>(seg) << 16) | disp;
        insn.setErrorIf(out, checkAddr(addr, align));
        if (_externSymbol) {
            out.rtext_P("seg_");
            StrCaseBuffer lower(out, false);
            lower.hex(static_cast<uint8_t>(seg), 2);
            lower.over(out);
            out.rtext_P("_off_");
            StrCaseBuffer lower2(out, false);
            lower2.hex(static_cast<uint16_t>(disp), 4);
            lower2.over(out);
            return;
        }
        if (shortDirect)
            out.letter('|');
        if (_segmentedAddr && !_gnuAs) {
            outHex(out.rtext_P("<<"), seg, 7).rtext_P(">>");
            // The offset alone is not a linear program address.
            outAbsAddr(out, disp, ADDRESS_16BIT, SPACE_NONE);
        } else {
            outAbsAddr(out, addr);
        }
        if (shortDirect)
            out.letter('|');
    } else {
        insn.setErrorIf(out, checkAddr(val16, align));
        outAbsAddr(out, val16);
    }
}

void DisZ8000::decodeRelativeAddressing(DisInsn &insn, StrBuffer &out, AddrMode mode) const {
    int16_t delta = 0;
    if (mode == M_RA) {
        delta = static_cast<int16_t>(insn.readUint16());
    } else if (mode == M_RA12) {
        // Sign extends 12-bit number as 0x800 is a sign bit.
        const auto ra12 = signExtend(insn.opCode(), 12);
        delta = -ra12 * 2;
    } else if (mode == M_RA8) {
        // Sign extends 8-bit number as 0x80 is a sign bit
        const auto ra8 = signExtend(insn.opCode(), 8);
        delta = ra8 * 2;
    } else if (mode == M_RA7) {
        // Unsigned 7-bit as always negative offset.
        const auto ra7 = insn.opCode() & 0x7F;
        delta = -static_cast<int16_t>(ra7) * 2;
    }
    const auto base = insn.address() + insn.length();
    const auto target = base + delta;
    const auto align = insn.size() == SZ_WORD || insn.size() == SZ_QUAD;
    insn.setErrorIf(out, checkAddr(target, insn.address(), 16, align));
    outRelAddr(out, target, insn.address(), mode == M_RA ? 16 : 13);
}

namespace {

uint8_t modePos(const DisInsn &insn, OprPos pos) {
    switch (pos) {
    case OP_C0:
        return (insn.opCode() & 0xF);
    case OP_C4:
        return (insn.opCode() >> 4) & 0xF;
    case OP_C8:
        return (insn.opCode() >> 8) & 0xF;
    case OP_P0:
        return (insn.postfix() & 0xF);
    case OP_P4:
        return (insn.postfix() >> 4) & 0xF;
    case OP_P8:
        return (insn.postfix() >> 8) & 0xF;
    default:
        return 0;
    }
}

}  // namespace

void DisZ8000::decodeOperand(DisInsn &insn, StrBuffer &out, AddrMode mode, OprPos pos) const {
    auto num = modePos(insn, pos);
    switch (mode) {
    case M_NONE:
        break;
    case M_BA:
    case M_BX:
        decodeBaseAddressing(insn, out, mode, num);
        break;
    case M_CC:
        outCcName(out, decodeCcNum(num));
        break;
    case M_CTL:
        decodeControlRegister(insn, out, num, insn.size());
        break;
    case M_FLAG:
        decodeFlags(insn, out, num);
        break;
    case M_IO:
        if (_gnuAs)
            out.letter('#');
        outAbsAddr(out, insn.readUint16(), 16, (insn.opCode() & 1) ? SPACE_SPECIAL_IO : SPACE_IO);
        break;
    case M_WR:
    case M_WR07:
    case M_R:
    case M_DBLR:
    case M_IR:
    case M_IRIO:
        decodeGeneralRegister(insn, out, mode, num);
        break;
    case M_INTR:
        num &= 3;
        if (num == 3)
            insn.setError(out, OPCODE_HAS_NO_EFFECT);
        outIntrNames(out, num);
        break;
    case M_RA:
    case M_RA12:
    case M_RA8:
    case M_RA7:
        decodeRelativeAddressing(insn, out, mode);
        break;
    case M_DA:
        decodeDirectAddress(insn, out, mode);
        break;
    case M_GENA:
    case M_GEND:
    case M_GENI:
        decodeGenericAddressing(insn, out, mode, num);
        break;
    case M_BIT:
        out.letter('#');
        if (insn.size() == SZ_BYTE && num >= 8)
            insn.setErrorIf(out, ILLEGAL_BIT_NUMBER);
        outHex(out, num, 8);
        break;
    case M_CNT:
        out.letter('#');
        if (insn.isLoadMultiInsn()) {
            const auto reg = modePos(insn, OP_P8);
            const auto cnt = modePos(insn, OP_P0);
            if (reg + cnt >= 16)
                insn.setErrorIf(out, OVERFLOW_RANGE);
        }
        outHex(out, num + 1, 5);
        break;
    case M_QCNT:
        outHex(out.letter('#'), (num & 2) ? 2 : 1, 2);
        break;
    case M_IM8:
    case M_IM:
    case M_SCNT:
    case M_NCNT:
        decodeImmediate(insn, out, mode, insn.size());
        break;
    case M_X:
        decodeGenericAddressing(insn, out, mode, num);
        break;
    case M_FREG:
        if (num >= 8) {
            insn.setErrorIf(out, ILLEGAL_REGISTER);
            break;
        }
        outRegName(out, decodeFpuRegNum(num), REG_UNDEF);
        break;
    case M_FCB:
        outFlagGroup(out, num);
        break;
    case M_FCTL:
        if (num >= 8) {
            insn.setErrorIf(out, ILLEGAL_REGISTER);
            break;
        }
        outFpuCtlReg(out, num);
        break;
    case M_FCNT:  // one or two 5-word registers
        if (num != 4 && num != 9)
            insn.setErrorIf(out, ILLEGAL_OPERAND);
        outHex(out.letter('#'), (num + 1) / 5, 2);
        break;
    case M_FFLAG: {
        const auto flags = (insn.postfix() >> 8) & 0x3F;
        if (flags == 0)
            insn.setErrorIf(out, OPCODE_HAS_NO_EFFECT);
        outFpuFlagNames(out, flags);
        break;
    }
    case M_FMODE:
        outHex(out.letter('#'), num, 4);
        break;
    default:
        break;
    }
}

namespace {

OprSize registerSize(const DisInsn &insn, AddrMode mode) {
    if (mode == M_IR)
        return SZ_ADDR;
    if (mode == M_GEND && (insn.opCode() >> 14) == 2)  // M_R
        return insn.size();
    if (mode == M_R)
        return insn.size();
    return SZ_WORD;
}

}  // namespace

Error DisZ8000::checkRegisterOverlap(DisInsn &insn, StrBuffer &out) const {
    const auto pass = insn.isCheckRegisterOverlap();
    insn.setCheckRegisterOverlap(0);
    const auto dmode = insn.dst();
    const auto smode = insn.src();
    const auto dnum = modePos(insn, insn.dstPos());
    const auto snum = modePos(insn, insn.srcPos());
    const auto dsize = registerSize(insn, dmode);
    const auto ssize = registerSize(insn, smode);
    RegName dst, src;
    decodeRegNum(segmentedModel(), dnum, dsize, dst);
    decodeRegNum(segmentedModel(), snum, ssize, src);
    if (checkOverlap(dst, src))
        insn.setErrorIf(out, REGISTERS_OVERLAPPED);

    if (pass == 2 && insn.isThreeRegsInsn()) {
        const auto cnum = modePos(insn, OP_P8);
        RegName cnt;
        decodeRegNum(segmentedModel(), cnum, SZ_WORD, cnt);
        if (dst != REG_ILLEGAL && src != REG_ILLEGAL && checkOverlap(dst, src, cnt))
            insn.setErrorIf(out, REGISTERS_OVERLAPPED);
    }
    return insn.getError();
}

StrBuffer &DisZ8000::outComma(
        StrBuffer &out, const DisInsn &insn, AddrMode mode, OprPos pos) const {
    if (mode == M_CC && decodeCcNum(modePos(insn, pos)) == CC_T)
        return out;
    return out.comma();
}

Error DisZ8000::decodeImpl(DisMemory &memory, Insn &_insn, StrBuffer &out) const {
    DisInsn insn(_insn, memory, out);
    insn.setOpCode(insn.readUint16());
    if (searchOpCode(_cpuSpec, insn, out))
        return _insn.setError(insn);

    const auto dst = insn.dst();
    if (insn.hasPrecision()) {
        const auto prec = PrecName((insn.postfix() >> 12) & 3);
        if (prec != PREC_NONE) {
            outPrecName(out, prec);
            if (dst != M_NONE)
                out.letter(' ');
        }
    }
    decodeOperand(insn, out, dst, insn.dstPos());
    const auto src = insn.src();
    if (src != M_NONE) {
        outComma(out, insn, dst, insn.dstPos());
        if (insn.isPushPopInsn() || insn.isThreeRegsInsn())
            insn.setCheckRegisterOverlap(1);
        decodeOperand(insn, out, src, insn.srcPos());
        const auto ex1 = insn.ex1();
        if (ex1 != M_NONE) {
            const auto ex1Pos = (ex1 == M_WR ? OP_P8 : OP_P0);
            outComma(out, insn, ex1, ex1Pos);
            if (insn.isThreeRegsInsn())
                insn.setCheckRegisterOverlap(2);
            decodeOperand(insn, out, ex1, ex1Pos);
            const auto ex2 = insn.ex2();
            if (ex2 != M_NONE) {
                outComma(out, insn, ex2, OP_P0);
                decodeOperand(insn, out, ex2, OP_P0);
            }
        }
    }
    return _insn.setError(insn);
}

}  // namespace z8000
}  // namespace libasm

// Local Variables:
// mode: c++
// c-basic-offset: 4
// tab-width: 4
// End:
// vim: set ft=cpp et ts=4 sw=4:
