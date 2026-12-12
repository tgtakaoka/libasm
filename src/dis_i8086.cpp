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

#include "dis_i8086.h"
#include "array_memory.h"
#include "reg_i8086.h"
#include "table_i8086.h"
#include "text_i8086.h"

namespace libasm {
namespace i8086 {

using namespace reg;
using namespace text::common;
using namespace text::i8086;
using namespace text::option;

namespace {
const char OPT_BOOL_SEG_INSN[] PROGMEM = "segment-insn";
const char OPT_DESC_SEG_INSN[] PROGMEM = "segment override as instruction";
const char OPT_BOOL_REP_INSN[] PROGMEM = "repeat-insn";
const char OPT_DESC_REP_INSN[] PROGMEM = "repeat prefix as instruction";
const char OPT_BOOL_LOCK_INSN[] PROGMEM = "lock-insn";
const char OPT_DESC_LOCK_INSN[] PROGMEM = "lock prefix as instruction";
const char OPT_BOOL_FAR_INSN[] PROGMEM = "far-insn";
const char OPT_DESC_FAR_INSN[] PROGMEM = "use callf/jmpf for far call/jump";
const char OPT_BOOL_PTR_SUFFIX[] PROGMEM = "ptr-suffix";
const char OPT_DESC_PTR_SUFFIX[] PROGMEM = "add ptr suffix for memory reference";
const char OPT_BOOL_WAIT_FOLLOWER[] PROGMEM = "wait-follower";
}  // namespace

const ValueFormatter::Plugins &DisI8086::defaultPlugins() {
    return ValueFormatter::Plugins::intel();
}

DisI8086::DisI8086(const ValueFormatter::Plugins &plugins)
    : Disassembler(plugins, &_opt_fpu),
      Config(TABLE),
      _opt_fpu(this, &Config::setFpuName, OPT_TEXT_FPU, OPT_DESC_FPU, &_opt_fwait),
      _opt_fwait(this, &Config::setFwaitName, OPT_TEXT_FWAIT, OPT_DESC_FWAIT, &_opt_segInsn),
      _opt_segInsn(
              this, &DisI8086::setSegmentInsn, OPT_BOOL_SEG_INSN, OPT_DESC_SEG_INSN, &_opt_repInsn),
      _opt_repInsn(
              this, &DisI8086::setRepeatInsn, OPT_BOOL_REP_INSN, OPT_DESC_REP_INSN, &_opt_lockInsn),
      _opt_lockInsn(
              this, &DisI8086::setLockInsn, OPT_BOOL_LOCK_INSN, OPT_DESC_LOCK_INSN, &_opt_farInsn),
      _opt_farInsn(
              this, &DisI8086::setFarInsn, OPT_BOOL_FAR_INSN, OPT_DESC_FAR_INSN, &_opt_ptrSuffix),
      _opt_ptrSuffix(
              this, &DisI8086::setPtrSuffix, OPT_BOOL_PTR_SUFFIX, OPT_DESC_PTR_SUFFIX, &_opt_use16),
      _opt_use16(this, &Config::setUse16, OPT_BOOL_USE16, OPT_DESC_USE16, &_opt_use32),
      _opt_use32(this, &Config::setUse32, OPT_BOOL_USE32, OPT_DESC_USE32, &_opt_waitFollower),
      _opt_waitFollower(this, &DisI8086::setWaitFollower, OPT_BOOL_WAIT_FOLLOWER, nullptr) {
    reset();
}

void DisI8086::reset() {
    Disassembler::reset();
    _fwait = FWAIT_NONE;
    setFpuType(FPU_NONE);
#if !defined(LIBASM_I8086_NOFPU)
    setFpuType(FPU_ON);
#endif
    setSegmentInsn(false);
    setRepeatInsn(false);
    setLockInsn(false);
    setFarInsn(false);
    setPtrSuffix(false);
    setWaitFollower(true);
    setModel(_cpuSpec.has32bit());
}

Error DisI8086::setSegmentInsn(bool enable) {
    _segInsn = enable;
    return OK;
}

Error DisI8086::setRepeatInsn(bool enable) {
    _repInsn = enable;
    return OK;
}

Error DisI8086::setLockInsn(bool enable) {
    _lockInsn = enable;
    return OK;
}

Error DisI8086::setGnuAs(bool enable) {
    _farMode = enable ? FMODE_L : FMODE_FAR;
    return Disassembler::setGnuAs(enable);
}

Error DisI8086::setFarInsn(bool enable) {
    _farMode = enable ? FMODE_F : (_gnuAs ? FMODE_L : FMODE_FAR);
    return OK;
}

Error DisI8086::setPtrSuffix(bool enable) {
    _ptrSuffix = enable;
    return OK;
}

Error DisI8086::setWaitFollower(bool enable) {
    _waitFollower = enable;
    return OK;
}

StrBuffer &DisI8086::outRegister(StrBuffer &out, RegName name, const char prefix) const {
    if (name != REG_UNDEF) {
        if (prefix)
            out.letter(prefix);
        outRegName(out, name);
    }
    return out;
}

RegName DisI8086::decodeRegister(DisInsn &insn, AddrMode mode, OprPos pos) const {
    uint8_t num = 0;
    switch (pos) {
    case P_OREG:
        num = insn.opCode();
        break;
    case P_OSEG:
        num = insn.opCode() >> 3;
        break;
    case P_MOD:
    case P_OMOD:
        num = insn.r_m();
        break;
    case P_REG:
        num = insn.reg();
        break;
    default:
        return REG_UNDEF;
    }
    switch (mode) {
    case M_BREG:
        return decodeByteReg(num);
    case M_WREG:
        return insn.size() == SZ_DATA && insn.useData32() ? decodeDwordReg(num)
                                                          : decodeWordReg(num);
    case M_DREG:
        // Mark DATA32 as used when the entry's operand size is data-size dependent
        // (e.g. BSWAP). DATA32 doesn't change the decoded register (M_DREG is always
        // 32-bit) but its presence is what makes the operand-size attribute well-defined.
        if (insn.size() == SZ_DATA)
            (void)insn.useData32();
        return decodeDwordReg(num);
    case M_SREG:
        return decodeSegReg(num, _cpuSpec);
    case M_CTLR:
        return decodeCtlReg(num, _cpuSpec);
    case M_DBGR:
        return decodeDbgReg(num, _cpuSpec);
    case M_TSTR:
        return decodeTstReg(num, _cpuSpec);
    default:
        return REG_UNDEF;
    }
}

static int32_t readDelta(DisInsn &insn, AddrMode mode) {
    if (mode == M_REL8)
        return static_cast<int8_t>(insn.readByte());
    // M_REL
    if (insn.useData32())
        return static_cast<int32_t>(insn.readUint32());
    return static_cast<int16_t>(insn.readUint16());
}

void DisI8086::decodeRelative(DisInsn &insn, StrBuffer &out, AddrMode mode) const {
    const auto delta = readDelta(insn, mode);
    const auto base = insn.address() + insn.length();
    const auto target = base + delta;
    if (addressWidth() == ADDRESS_32BIT) {
        if ((delta >= 0 && target < base) || (delta < 0 && target >= base))
            insn.setErrorIf(out, OVERFLOW_RANGE);
        const auto bits = (mode == M_REL8) ? 8 : (insn.data32() ? 32 : 16);
        outRelAddr(out, target, insn.address(), bits);
        // The 0x66 byte is an operand-size toggle on a relative branch: in
        // use16 it widens the displacement to 32-bit (data32), in use32 it
        // narrows it to 16-bit (data16). Name the prefix by effective size --
        // GAS rejects a redundant "data32" in .code32. The narrowing case must
        // be explicit in both syntaxes since a 16-bit target is also reachable
        // by the default 32-bit form, so reassembly cannot recover it from the
        // value alone; the widening case stays implicit in libasm syntax (the
        // wide target forces the prefix back on reassembly).
        if (mode == M_REL && insn.hasData32() && (_gnuAs || !insn.data32()))
            insn.addPrefix(insn.data32() ? TEXT_PRE_DATA32 : TEXT_PRE_DATA16, out);
    } else {
        insn.setErrorIf(out, checkAddr(target, insn.address(), 16));
        outRelAddr(out, target, insn.address(), mode == M_REL8 ? 8 : 16);
    }
}

void DisI8086::decodeImmediate(DisInsn &insn, StrBuffer &out, AddrMode mode) const {
    if (mode == M_WIMM && insn.size() == SZ_DATA) {
        if (insn.useData32()) {
            outHex(out, insn.readUint32(), 32);
        } else {
            outHex(out, insn.readUint16(), 16);
        }
    } else if (mode == M_WIMM && insn.size() == SZ_WORD) {
        outHex(out, insn.readUint16(), 16);
    } else if (mode == M_WIMM && insn.size() == SZ_DWORD) {
        outHex(out, insn.readUint32(), 32);
    } else if ((mode == M_WIMM && insn.size() == SZ_BYTE) || mode == M_IOA) {
        outDec(out, insn.readByte(), 8);
    } else if (mode == M_BIMM) {
        if (insn.size() == SZ_DATA)
            (void)insn.useData32();  // sign-extended to the operand size
        outDec(out, insn.readByte(), -8);
    } else if (mode == M_UI16) {
        outHex(out, insn.readUint16(), 16);
    } else if (mode == M_UI8) {
        outDec(out, insn.readByte(), 8);
    } else if (mode == M_SFR) {
        // A special function register is an address, so render it as one.
        outHex(out, insn.readByte(), 8);
    } else if (mode == M_BIT) {
        const auto bit = insn.readByte();
        if (insn.size() == SZ_BYTE) {
            if (bit >= 8)
                insn.setErrorIf(out, OVERFLOW_RANGE);
        } else if (insn.data32()) {
            if (bit >= 32)
                insn.setErrorIf(out, OVERFLOW_RANGE);
        } else if (bit >= 16) {
            insn.setErrorIf(out, OVERFLOW_RANGE);
        }
        outDec(out, bit, 8);
    } else if (mode == M_FAR) {
        const uint32_t offset = insn.useData32() ? insn.readUint32() : insn.readUint16();
        const auto offsetError = insn.getError();
        const auto segment = insn.readUint16();
        outHex(out, segment, 16).letter(':');
        if (offsetError)
            insn.setErrorIf(out, offsetError);
        outAbsAddr(out, offset, insn.data32() ? 32 : 16);
    }
}

namespace {

RegName getBaseReg(uint8_t mod, uint8_t r_m) {
    if (r_m <= 1 || r_m == 7)
        return REG_BX;
    if (r_m <= 3)
        return REG_BP;
    if (r_m == 6 && mod != 0)
        return REG_BP;
    return REG_UNDEF;
}

RegName getIndexReg(uint8_t r_m) {
    if (r_m >= 6)
        return REG_UNDEF;
    return r_m % 2 == 0 ? REG_SI : REG_DI;
}

}  // namespace

StrBuffer &DisI8086::outMemPrefix(DisInsn &insn, StrBuffer &out, RegName seg) const {
    if (insn.dst() == M_FARM)
        outPrefixName(out, PRE_FAR).letter(' ');
    if (insn.needSize()) {
        auto size = insn.size();
        if (size == SZ_DATA && insn.src() == M_BMOD)
            size = SZ_BYTE;  // MOVSX/MOVZX r16/r32, r/m8
        if (size == SZ_DATA && insn.src() == M_WMOD16)
            size = SZ_WORD;  // MOVSX/MOVZX r16/r32, r/m16
        if (size == SZ_DATA)
            size = _cpuSpec.has32bit() && insn.useData32() ? SZ_DWORD : SZ_WORD;
        const auto ptr = decodePrefixName(size);
        if (ptr != PRE_UNDEF) {
            outPrefixName(out, ptr).letter(' ');
            if (_ptrSuffix || _gnuAs)
                outPrefixName(out, PRE_PTR).letter(' ');
        }
    }
    if (seg != REG_UNDEF)
        outRegister(out, seg).letter(':');
    return out;
}

StrBuffer &DisI8086::outMemReg(
        DisInsn &insn, StrBuffer &out, RegName seg, uint_fast8_t mod, uint_fast8_t r_m) const {
    outMemPrefix(insn, out, seg);
    const auto base = getBaseReg(mod, r_m);
    const auto index = getIndexReg(r_m);
    out.letter('[');
    char sep = 0;
    outRegister(out, base);
    if (base != REG_UNDEF)
        sep = '+';
    outRegister(out, index, sep);
    if (index != REG_UNDEF)
        sep = '+';
    if (mod == 1) {
        const auto disp8 = static_cast<int8_t>(insn.readByte());
        if (disp8 >= 0)
            out.letter(sep);
        outDec(out, disp8, -8);
    } else if (mod == 2) {
        // In 32-bit mode the 80386 treats a base/index displacement as a
        // signed integer (PRM 2.5.3), so it is rendered signed and small
        // values reassemble to the minimal disp8, matching GAS/nasm. In
        // 16-bit mode the raw unsigned word is kept (8086/286 PRM define
        // mod=10 as "disp-high:disp-low").
        const auto disp = insn.readUint16();
        if (model32()) {
            if ((disp & 0x8000) == 0)
                out.letter(sep);
            outHex(out, disp, -16);
        } else {
            if (sep)
                out.letter(sep);
            outAbsAddr(out, disp, 16);
        }
    } else if (mod == 0 && r_m == 6) {
        // Direct [disp16] is an absolute offset, not a displacement: unsigned.
        if (sep)
            out.letter(sep);
        outAbsAddr(out, insn.readUint16(), 16);
    }
    return out.letter(']');
}

StrBuffer &DisI8086::outDisplacement(DisInsn &insn, StrBuffer &out, uint_fast8_t mod) const {
    if (mod == 1) {
        const auto disp8 = static_cast<int8_t>(insn.readByte());
        if (disp8 >= 0)
            out.letter('+');
        outDec(out, disp8, -8);
    } else if (mod == 2) {
        if (_gnuAs && !model32())
            insn.addPrefix(TEXT_PRE_ADDR32, out);
        // In 32-bit mode the 80386 defines a displacement as a signed integer
        // (PRM 2.5.3); render signed so small values reassemble to the minimal
        // disp8 form, matching GAS/nasm. 16-bit mode keeps the raw unsigned
        // doubleword (addr32 override case).
        const auto disp = insn.readUint32();
        if (model32()) {
            if ((disp & 0x80000000) == 0)
                out.letter('+');
            outHex(out, disp, -32);
        } else {
            outAbsAddr(out.letter('+'), disp, 32);
        }
    }
    return out;
}

StrBuffer &DisI8086::outScaledIndex(DisInsn &insn, StrBuffer &out, uint_fast8_t mod) const {
    const auto sib = insn.readByte();
    const auto ss = (sib >> 6);
    const auto idx = (sib >> 3) & 7;
    const auto index = (idx == 4) ? REG_UNDEF : RegName(REG_EAX + idx);
    const auto bas = (sib & 7);
    auto base = RegName(REG_EAX + bas);
    if (mod == 0 && bas == 5)
        base = REG_UNDEF;
    out.letter('[');
    outRegister(out, base);
    auto sep = (base == REG_UNDEF) ? 0 : '+';
    if (index != REG_UNDEF) {
        outRegister(out, index, sep);
        if (ss)
            out.letter('*').letter('0' + (1 << ss));
        sep = '+';
    }
    if (base == REG_UNDEF) {
        if (sep)
            out.letter(sep);
        if (_gnuAs && !model32())
            insn.addPrefix(TEXT_PRE_ADDR32, out);
        outAbsAddr(out, insn.readUint32(), 32);
    } else {
        outDisplacement(insn, out, mod);
    }
    return out.letter(']');
}

StrBuffer &DisI8086::out32bitAddr(DisInsn &insn, StrBuffer &out, uint_fast8_t mod) const {
    outMemPrefix(insn, out, overrideSeg(_cpuSpec, insn.segment()));

    const auto r_m = insn.r_m();
    if (r_m == 4)
        return outScaledIndex(insn, out, mod);

    const auto base = RegName(REG_EAX + r_m);
    out.letter('[');
    if (mod == 0 && r_m == 5) {
        if (_gnuAs && !model32())
            insn.addPrefix(TEXT_PRE_ADDR32, out);
        outAbsAddr(out, insn.readUint32(), 32);
    } else {
        outRegister(out, base);
    }
    return outDisplacement(insn, out, mod).letter(']');
}

void DisI8086::decodeMemReg(DisInsn &insn, StrBuffer &out, AddrMode mode, OprPos pos) const {
    if (pos == P_NONE) {  // XLAT [BX] or [EBX]
        outRegName(out.letter('['), insn.useAddr32() ? REG_EBX : REG_BX).letter(']');
        return;
    }
    const auto mod = insn.mod();
    if (mod == 3) {
        if (mode >= M_BMEM && mode <= M_MEM)
            insn.setErrorIf(out, ILLEGAL_OPERAND);
        if (mode == M_WMOD16) {  // Ew register form: always 16-bit
            outRegister(out, decodeWordReg(insn.r_m()));
            return;
        }
        auto regMode = (mode == M_BMOD ? M_BREG : M_WREG);
        if (mode == M_DREG)
            regMode = mode;
        decodeOperand(insn, out, regMode, pos);
        return;
    }
    if (insn.useAddr32()) {
        out32bitAddr(insn, out, mod);
        return;
    }
    outMemReg(insn, out, overrideSeg(_cpuSpec, insn.segment()), mod, insn.r_m());
}

void DisI8086::decodeOperand(DisInsn &insn, StrBuffer &out, AddrMode mode, OprPos pos) const {
    RegName name;
    switch (mode) {
    case M_AL:
        outRegister(out, REG_AL);
        break;
    case M_CL:
        outRegister(out, REG_CL);
        break;
    case M_AX:
        name = insn.size() == SZ_DATA && insn.useData32() ? REG_EAX : REG_AX;
        outRegister(out, name);
        break;
    case M_DX:
        outRegister(out, REG_DX);
        break;
    case M_CS:
    case M_BREG:
    case M_WREG:
    case M_DREG:
    case M_SREG:
    case M_CTLR:
    case M_DBGR:
    case M_TSTR:
        name = decodeRegister(insn, mode, pos);
        if (mode == M_CS && pos == P_NONE) {  // POP CS
            name = REG_CS;
            insn.setErrorIf(out, REGISTER_NOT_ALLOWED);
        } else if (mode == M_DREG && pos == P_MOD) {
            if (insn.mod() != 3)
                insn.setErrorIf(out, ILLEGAL_OPERAND_MODE);
        } else if (name == REG_UNDEF) {
            insn.setErrorIf(out, ILLEGAL_REGISTER);
        }
        outRegister(out, name);
        break;
    case M_FS:
        outRegister(out, REG_FS);
        break;
    case M_GS:
        outRegister(out, REG_GS);
        break;
    case M_BMEM:
    case M_WMEM:
    case M_DMEM:
    case M_FARM:
    case M_FMEM:
    case M_MEM:
        if (insn.leaInsn() && insn.segment())
            insn.setErrorIf(out, OPCODE_HAS_NO_EFFECT);
        // Fall-through
    case M_BMOD:
    case M_WMOD:
    case M_WMOD16:
        decodeMemReg(insn, out, mode, pos);
        break;
    case M_VAL1:
        outHex(out, 1, 3);
        break;
    case M_VAL3:
        outHex(out, 3, 3);
        break;
    case M_WIMM:
    case M_UI16:
    case M_UI8:
    case M_SFR:
    case M_BIMM:
    case M_FAR:
    case M_IOA:
    case M_BIT:
        decodeImmediate(insn, out, mode);
        break;
    case M_SEG:  // M_SEG, M_OFF; off16/off32,seg16
        insn.farOffset = insn.useData32() ? insn.readUint32() : insn.readUint16();
        break;
    case M_OFF:
        outHex(out, insn.readUint16(), 16).comma();
        outAbsAddr(out, insn.farOffset, insn.data32() ? 32 : 16);
        break;
    case M_BDIR:
    case M_WDIR:
        // moffs direct address: 32-bit offset when the effective address size
        // is 32-bit (use32, or use16 with an addr32 override), 16-bit otherwise.
        if (insn.useAddr32()) {
            outMemPrefix(insn, out, overrideSeg(_cpuSpec, insn.segment()));
            out.letter('[');
            if (_gnuAs && !model32())
                insn.addPrefix(TEXT_PRE_ADDR32, out);
            outAbsAddr(out, insn.readUint32(), 32);
            out.letter(']');
        } else {
            outMemReg(insn, out, overrideSeg(_cpuSpec, insn.segment()), 0, 6);
        }
        break;
    case M_REL:
    case M_REL8:
        decodeRelative(insn, out, mode);
        break;
    case M_ST0:
        outRegName(out, REG_ST);
        break;
    case M_STI:
        outRegName(out, REG_ST).letter('(').int16(insn.opCode() & 7).letter(')');
        break;
    default:
        break;
    }
}

namespace {

bool memoryOperand(AddrMode mode, uint_fast8_t mod) {
    if (mode == M_BMOD || mode == M_WMOD || mode == M_WMOD16)
        return mod != 3;
    return mode >= M_BMEM && mode <= M_WDIR;
}

bool validSegOverride(const DisInsn &insn) {
    if (insn.segment() == 0)
        return true;
    if (insn.stringInsn())
        return true;
    const auto mod = insn.mod();
    return memoryOperand(insn.dst(), mod) || memoryOperand(insn.src(), mod);
}

}  // namespace

void DisI8086::decodeStringInsn(DisInsn &insn, StrBuffer &out) const {
    const auto opc = insn.opCode() & ~1;
    constexpr auto MOVS = 0xA4;   // ES:[DI], xS:[SI]
    constexpr auto CMPS = 0xA6;   // xS:[SI], ES:[DI]
    constexpr auto STOS = 0xAA;   // ES:[DI]
    constexpr auto LODS = 0xAC;   // xS:[SI]
    constexpr auto SCAS = 0xAE;   // ES:[DI]
    constexpr auto INS = 0x6C;    // ES:[DI], DX
    constexpr auto OUTS = 0x6E;   // DX. xS:[SI]
    constexpr auto ADD4S = 0x20;  // ES:[DI], xS:[SI]
    constexpr auto SUB4S = 0x22;  // ES:[DI], xS:[SI]
    constexpr auto CMP4S = 0x26;  // ES:[DI], xS:[SI]

    const auto seg = insn.segment();
    if (!_gnuAs) {
        if (seg == 0)
            return;
        insn.setErrorIf(out, ILLEGAL_SEGMENT);
    }

    switch (opc) {
    case MOVS:
    case ADD4S:
    case SUB4S:
    case CMP4S:
        // ES:[DI], xS:[SI]
        outMemReg(insn, out, REG_ES, 0, 5).comma();
        outMemReg(insn, out, overrideSeg(_cpuSpec, seg, REG_DS), 0, 4);
        break;
    case OUTS:
        outRegName(out, REG_DX).comma();
        // Fall-through
    case LODS:
        outMemReg(insn, out, overrideSeg(_cpuSpec, seg, REG_DS), 0, 4);
        break;
    case CMPS:
        // xS:[SI], ES:[DI]
        outMemReg(insn, out, overrideSeg(_cpuSpec, seg, REG_DS), 0, 4).comma();
        outMemReg(insn, out, REG_ES, 0, 5);
        break;
    case STOS:
    case SCAS:
    case INS:
        // ES:[DI]
        if (overrideSeg(_cpuSpec, seg) != REG_UNDEF)
            insn.setErrorIf(out, ILLEGAL_SEGMENT);
        outMemReg(insn, out, overrideSeg(_cpuSpec, seg, REG_ES), 0, 5);
        break;
    }
    if (opc == INS)
        outRegName(out.comma(), REG_DX);
}

Error DisI8086::searchCodes(
        DisInsn &insn, StrBuffer &out, const CpuSpec &spec, bool waiting) const {
    insn.setModel(model32());
    uint16_t opc = insn.readByte();
    const auto lead = opc;
    if (waiting)
        opc = insn.readByte();
    if (insn.getError())
        return insn.getError();

    opc = insn.readPrefixCodes(
            opc, spec, _segInsn && !_gnuAs, _repInsn && !_gnuAs, _lockInsn && !_gnuAs);
    if (insn.getError())
        return insn.getError();

    auto prefix = opc;
    if (waiting) {
        if (!DisInsn::escapeInsn(opc))
            return insn.setError(out, UNKNOWN_INSTRUCTION);
        prefix |= (lead << 8);
    }

    // An 8087 escape the WAIT convention has no form for reads as it is.
    const auto plain = noWaitSpec(spec);
    const auto &search = (isPrefix(spec, prefix) || !isPrefix(plain, prefix)) ? spec : plain;
    if (&search == &plain)
        insn.setNoWaitForm();
    if (isPrefix(search, prefix)) {
        insn.setPrefix(prefix);
        opc = insn.readByte();
        if (insn.getError())
            return insn.getError();
        if (prefix < 0x100) {
            prefix = (prefix << 8) | opc;
            if (isPrefix(search, prefix)) {
                insn.setPrefix(prefix);
                opc = insn.readByte();
                if (insn.getError())
                    return insn.getError();
            }
        }
    }

    insn.setOpCode(opc);
    searchOpCode(search, insn, out);
    return insn.getError();
}

StrBuffer &DisI8086::prependLockPrefix(DisInsn &insn, StrBuffer &out) const {
    // Save main instruction name
    char name[Insn::MAX_NAME + 1];
    strncpy(name, insn.name(), Insn::MAX_NAME);
    name[Insn::MAX_NAME] = 0;

    auto save{out};
    insn.nameBuffer().reset().over(out).text_P(TEXT_LOCK).letter(' ');

    if (!insn.lockCapable() || insn.mod() == 3)
        insn.setErrorIf(out.mark(), ILLEGAL_COMBINATION);

    out.text(name).over(insn.nameBuffer());
    return save.over(out);
}

StrBuffer &DisI8086::prependRepeatInsn(DisInsn &insn, StrBuffer &out) const {
    // Save main instruction name
    char name[Insn::MAX_NAME + 1];
    strncpy(name, insn.name(), Insn::MAX_NAME);
    name[Insn::MAX_NAME] = 0;

    DisInsn rep{insn};
    rep.setPrefix(0);
    rep.setOpCode(insn.repeat());
    searchOpCode(_cpuSpec, rep, out);
    // Save repeat instruction name
    char rep_name[Insn::MAX_NAME + 1];
    strncpy(rep_name, rep.name(), Insn::MAX_NAME);
    rep_name[Insn::MAX_NAME] = 0;

    auto save{out};
    insn.nameBuffer().reset().over(out).text(rep_name).letter(' ');

    if (!insn.repeatAllowed())
        insn.setErrorIf(out.mark(), ILLEGAL_COMBINATION);

    out.text(name).over(insn.nameBuffer());
    return save.over(out);
}

namespace {

bool imulHasSameDstSrc(const DisInsn &insn) {
    return (insn.opCode() & ~2) == 0x69 &&  // IMUL
           insn.mod() == 3 &&               // regsiter
           insn.r_m() == insn.reg();        // dst==src
}

}  // namespace

Config::opcode_t DisInsn::readPrefixCodes(
        Config::opcode_t opc, const CpuSpec &cpuSpec, bool segInsn, bool repInsn, bool lockInsn) {
    while (true) {
        if (!lockInsn && opc == DisInsn::LOCK_PREFIX) {
            if (_lock) {
                setErrorIf(OPCODE_HAS_NO_EFFECT);
                break;
            }
            _lock = opc;
        } else if (!segInsn && isSegmentPrefix(cpuSpec, opc)) {
            if (_segment) {
                setErrorIf(PREFIX_HAS_NO_EFFECT);
                break;
            }
            _segment = opc;
        } else if (!repInsn && isRepeatPrefix(cpuSpec, opc)) {
            if (_repeat) {
                setErrorIf(PREFIX_HAS_NO_EFFECT);
                break;
            }
            _repeat = opc;
        } else if (opc == DATA32) {
            if (!cpuSpec.has32bit())
                break;
            if (_hasData32) {
                setErrorIf(PREFIX_HAS_NO_EFFECT);
                break;
            }
            _hasData32 = _hasUnusedData32 = true;
        } else if (opc == ADDR32) {
            if (!cpuSpec.has32bit())
                break;
            if (_hasAddr32) {
                setErrorIf(PREFIX_HAS_NO_EFFECT);
                break;
            }
            _hasAddr32 = _hasUnusedAddr32 = true;
        } else {
            break;
        }
        opc = readByte();
    }
    return opc;
}

void DisInsn::readModReg() {
    const OprPos dst = dstPos();
    const OprPos src = srcPos();
    if (dst == P_MOD || dst == P_REG || src == P_MOD || src == P_REG)
        _modReg = readByte();
    else if (dst == P_OMOD || src == P_OMOD)
        _modReg = opCode();
}

static constexpr auto CALLF = 0x9A;  // CALL far
static constexpr auto JMPF = 0xEA;   // JMPF far

bool DisInsn::needData32() const {
    const auto opc = opCode();
    return data32() && prefix() == 0 && (opc == CALLF || opc == JMPF);
}

// Only the operand-size prefix shows the data size of an immediate-only
// operand (PUSH imm), since it can't be recovered from the value.
bool DisInsn::needDataPrefix() const {
    return hasData32() && size() == SZ_DATA && (dst() == M_WIMM || dst() == M_BIMM) &&
           src() == M_NONE;
}

void DisInsn::addPrefix(const /*PROGMEM*/ char *prefix_P, StrBuffer &out) {
    char buffer[Insn::MAX_NAME + 1];
    strncpy(buffer, name(), Insn::MAX_NAME);
    buffer[Insn::MAX_NAME] = 0;
    auto save{out};
    nameBuffer().reset().over(out).text_P(prefix_P).letter(' ').text(buffer).over(nameBuffer());
    save.over(out);
}

Error DisI8086::decodeInsn(
        DisInsn &insn, Insn &_insn, StrBuffer &out, const CpuSpec &spec, bool waiting) const {
    insn.setFarMode(_farMode);
    if (searchCodes(insn, out, spec, waiting))
        return _insn.setError(insn);

    insn.readModReg();
    if (_insn.setErrorIf(insn))
        return _insn.getError();
    if (!validSegOverride(insn))
        return _insn.setErrorIf(insn, ILLEGAL_SEGMENT);

    if (_gnuAs && insn.farInsn() && _farMode == FMODE_F) {
        char name[Insn::MAX_NAME + 1];
        strncpy(name, insn.name(), Insn::MAX_NAME);
        name[Insn::MAX_NAME] = 0;
        name[insn.nameBuffer().len() - 1] = 0;             // omit 'F' suffix
        insn.nameBuffer().reset().letter('L').text(name);  // add 'L' prefix
    }
    if (insn.lock())
        prependLockPrefix(insn, out);
    if (insn.repeat())
        prependRepeatInsn(insn, out);
    if (insn.stringInsn()) {
        decodeStringInsn(insn, out);
    } else {
        decodeOperand(insn, out, insn.dst(), insn.dstPos());
        if (_gnuAs && insn.needData32() && !model32())
            insn.addPrefix(TEXT_PRE_DATA32, out);
        if (insn.needDataPrefix())
            insn.addPrefix(insn.data32() ? TEXT_PRE_DATA32 : TEXT_PRE_DATA16, out);
        if (insn.src() != M_NONE && !imulHasSameDstSrc(insn)) {
            if (insn.src() != M_OFF)
                out.comma();
            decodeOperand(insn, out, insn.src(), insn.srcPos());
        }
        if (insn.ext() != M_NONE)
            decodeOperand(insn, out.comma(), insn.ext(), insn.extPos());
        if (_cpuSpec.has32bit()) {
            const auto opc = insn.opCode();
            if (insn.loopInsn(opc) && insn.prefix() == 0) {
                const bool show = !_gnuAs && (_model32 || insn.hasAddr32());
                const bool use_ecx = insn.useAddr32();
                if (show)
                    outRegister(out.comma(), use_ecx ? REG_ECX : REG_CX);
            }
        }
    }
    if (insn.hasUnusedData32() || insn.hasUnusedAddr32() || insn.noWaitForm())
        insn.setErrorIf(out.str(), PREFIX_HAS_NO_EFFECT);
    return _insn.setError(insn);
}

// The instruction a WAIT has already read, on its own line after the WAIT.
Error DisI8086::decodeFollower(Insn &_insn, StrBuffer &out) const {
    _insn.setContinueMark_P(nullptr);
    const auto offset = _insn.continueOffset();
    const ArrayMemory memory(
            _insn.address() + offset, _insn.bytes() + offset, _insn.length() - offset);
    auto reader = memory.iterator();
    Insn work(memory.origin());
    DisInsn follower(work, reader, out);
    decodeInsn(follower, work, out, _cpuSpec);
    return _insn.adoptName(work, work);
}

// WAIT (or NOP) merges with a following 8087 instruction that has a form led
// by it, otherwise it stands alone and the following instruction continues it.
// The merge is tried only at the start of a decode, so WAIT WAIT FNINIT stays
// as is.
Error DisI8086::decodeWait(DisMemory &memory, Insn &_insn, StrBuffer &out) const {
    char buffer[80];
    StrBuffer discard{buffer, sizeof(buffer)};
    Insn work(_insn.address() + 1);
    DisInsn follower(work, memory, discard);
    // Read the following instruction as it is without WAIT conventions.
    const auto error = decodeInsn(follower, work, discard, noWaitSpec(_cpuSpec));
    for (uint8_t i = 0; i < work.length(); i++)
        _insn.emitByte(work.bytes()[i]);
    if (error == NO_MEMORY && work.length() == 0)
        return _insn.getError();  // WAIT at the end of memory

    const ArrayMemory waiting(_insn.address(), _insn.bytes(), _insn.length());
    auto probe = waiting.iterator();
    Insn trial(waiting.origin());
    DisInsn control(trial, probe, discard);
    const auto merge = searchCodes(control, discard, _cpuSpec, true);
    // Without followers, the opcode alone rejects a WAIT it can't merge with.
    if (!_waitFollower && merge == UNKNOWN_INSTRUCTION)
        return _insn.setError(UNKNOWN_INSTRUCTION);
    if (error == NO_MEMORY || error == UNKNOWN_INSTRUCTION)
        return _insn.setError(error);
    if (merge == OK) {
        auto reader = waiting.iterator();
        Insn merged(waiting.origin());
        DisInsn insn(merged, reader, out);
        decodeInsn(insn, merged, out, _cpuSpec, true);
        return _insn.adoptName(merged, merged);
    }

    _insn.setContinueOffset(1);
    _insn.setContinueMark_P(text::common::TEXT_null);
    return _insn.getError();
}

Error DisI8086::decodeImpl(DisMemory &memory, Insn &_insn, StrBuffer &out) const {
    if (_insn.hasContinue())
        return decodeFollower(_insn, out);
    DisInsn insn(_insn, memory, out);
    decodeInsn(insn, _insn, out, _cpuSpec);
    if (_insn.isOK() && _insn.length() == 1 && isWaitLead(_cpuSpec, _insn.bytes()[0]))
        return decodeWait(memory, _insn, out);
    return _insn.getError();
}

}  // namespace i8086
}  // namespace libasm

// Local Variables:
// mode: c++
// c-basic-offset: 4
// tab-width: 4
// End:
// vim: set ft=cpp et ts=4 sw=4:
