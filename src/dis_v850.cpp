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
#include "dis_v850.h"

#include "reg_v850.h"
#include "table_v850.h"
#include "text_v850.h"

namespace libasm {
namespace v850 {

using namespace reg;
using namespace text::v850;

const ValueFormatter::Plugins &DisV850::defaultPlugins() {
    return ValueFormatter::Plugins::cstyle();
}

namespace {
constexpr char OPT_BOOL_SP_ALIAS[] = "sp-alias";
constexpr char OPT_DESC_SP_ALIAS[] = "use SP for the stack pointer";
}  // namespace

DisV850::DisV850(const ValueFormatter::Plugins &plugins)
    : Disassembler(plugins, &_opt_spAlias),
      Config(TABLE),
      _opt_spAlias(this, &DisV850::setSpAlias, OPT_BOOL_SP_ALIAS, OPT_DESC_SP_ALIAS,
              &_opt_canonicalImm),
      _opt_canonicalImm(this, &DisV850::setCanonicalImm, OPT_BOOL_CANONICAL_IMM, nullptr) {
    reset();
}

void DisV850::reset() {
    Disassembler::reset();
    setSpAlias(false);
    setCanonicalImm(false);
}

Error DisV850::setSpAlias(bool enable) {
    _spAlias = enable;
    return OK;
}

// r3 is the stack pointer (Figure 2-1), which PREPARE and DISPOSE use.
StrBuffer &DisV850::outReg(StrBuffer &out, uint8_t regno) const {
    if (_spAlias && regno == REG_SP)
        return out.text_P(TEXT_REG_SP);
    return outRegName(out, regno);
}

Error DisV850::setCanonicalImm(bool enable) {
    _canonicalImm = enable;
    return OK;
}

namespace {

uint8_t reg1Of(Code code) {
    return code & 0x1F;
}

uint8_t reg2Of(Code code) {
    return (code >> 11) & 0x1F;
}

uint16_t upperOf(Code code) {
    return static_cast<uint16_t>(code >> 16);
}

}  // namespace

// A branch writes the address it reaches, which is the displacement added to
// the address of the branch itself; the program counter drops any carry out of
// its top bit.
Error DisV850::decodeRelative(DisInsn &insn, StrBuffer &out, int32_t delta, uint8_t bits) const {
    const auto base = insn.address();
    const auto pcMask = (UINT32_C(1) << pcWidth()) - 1;
    const auto target = (base + delta) & pcMask;
    outRelAddr(out, target, base, bits);
    return OK;
}

// Each run of consecutive registers is written as a range.
StrBuffer &DisV850::outRegList(StrBuffer &out, uint32_t regs) const {
    out.letter('{');
    auto first = true;
    for (uint8_t regno = 20; regno < 32; regno++) {
        if ((regs & (UINT32_C(1) << regno)) == 0)
            continue;
        auto last = regno;
        while (last < 31 && (regs & (UINT32_C(1) << (last + 1))))
            last++;
        if (!first)
            out.comma();
        outRegName(out, regno);
        if (last != regno)
            outRegName(out.letter('-'), last);
        first = false;
        regno = last;
    }
    return out.letter('}');
}

// Bits 20 and 19 say what follows in the halfwords after the instruction: a
// 16-bit immediate sign-extended, one shifted left by 16, or a 32-bit one.
Error DisV850::decodePrepareImm(DisInsn &insn, StrBuffer &out) const {
    const auto ff = (insn.opCode() >> 19) & 3;
    const auto low = insn.readUint16();
    uint32_t value = low;
    if (ff == 3)
        value |= static_cast<uint32_t>(insn.readUint16()) << 16;
    if (insn.getError())
        return insn.setError(out, insn);
    if (ff == 1) {
        outHex(out, low, -16);
        return OK;
    }
    if (ff == 2)
        value <<= 16;
    // An immediate which a shorter form holds assembles back to that form.
    if (_canonicalImm && (!ConfigBase::overflowDelta(signExtend(value, 32), 16) ||
                                 (ff == 3 && (value & 0xFFFF) == 0))) {
        return insn.setError(out, ILLEGAL_OPERAND_MODE);
    }
    outHex(out, value, 32);
    return OK;
}

Error DisV850::decodeOperand(DisInsn &insn, StrBuffer &out, AddrMode mode) const {
    const auto code = insn.opCode();
    switch (mode) {
    case M_NONE:
        break;
    case M_R1:
    case M_R1NZ:
        outReg(out, reg1Of(code));
        break;
    case M_R2:
    case M_R2NZ:
        outReg(out, reg2Of(code));
        break;
    case M_IR1:
        outReg(out.letter('['), reg1Of(code)).letter(']');
        break;
    case M_SR1:
    case M_SR2: {
        // A reserved number leaves the result undefined, and LDSR may not
        // write the read-only ECR (Table 2-1).
        const auto regid = mode == M_SR1 ? reg1Of(code) : reg2Of(code);
        const auto name_P = sysRegName_P(cpuType(), regid);
        if (name_P == nullptr || (mode == M_SR2 && regid == SREG_ECR)) {
            insn.setError(out, ILLEGAL_REGISTER);
            outDec(out, regid, 5);
            return insn.getError();
        }
        out.text_P(name_P);
        break;
    }
    case M_IMM5:
    case M_IMM5F:
        outDec(out, code & 0x1F, -5);
        break;
    case M_UIMM5:
        outDec(out, code & 0x1F, 5);
        break;
    case M_IMM16:
        outHex(out, upperOf(code), -16);
        break;
    case M_UIMM16:
        outHex(out, upperOf(code), 16);
        break;
    case M_BIT3:
        outDec(out, (code >> 11) & 7, 3);
        break;
    case M_CC4:
        outCcName(out, code & 0xF);
        break;
    case M_D16:
    case M_D16H: {
        auto disp = upperOf(code);
        if (mode == M_D16H)
            disp &= ~1;
        outHex(out, disp, -16);
        outReg(out.letter('['), reg1Of(code)).letter(']');
        break;
    }
    case M_EP7:
    case M_EP8H:
    case M_EP8W: {
        auto disp = code & 0x7F;
        if (mode == M_EP8H)
            disp <<= 1;
        if (mode == M_EP8W)
            disp = (disp & ~1) << 1;
        outHex(out, disp, 8);
        out.letter('[').text_P(TEXT_REG_EP).letter(']');
        break;
    }
    case M_REL9: {
        const auto disp = (((code >> 11) & 0x1F) << 4) | (((code >> 4) & 7) << 1);
        return decodeRelative(insn, out, signExtend(disp, 9), 9);
    }
    case M_REL22: {
        const auto disp = ((code & 0x3F) << 16) | (upperOf(code) & ~1);
        return decodeRelative(insn, out, signExtend(disp, 22), 22);
    }
    case M_R3:
        outReg(out, (code >> 27) & 0x1F);
        break;
    case M_IR1X:
        outReg(out.letter('['), (code >> 16) & 0x1F).letter(']');
        break;
    case M_IMM32: {
        const auto value = upperOf(code) | (static_cast<uint32_t>(insn.readUint16()) << 16);
        if (insn.getError())
            return insn.setError(out, insn);
        // An immediate which fits imm5 assembles back to MOV imm5, reg2.
        if (_canonicalImm && !ConfigBase::overflowDelta(signExtend(value, 32), 5))
            return insn.setError(out, ILLEGAL_OPERAND_MODE);
        outHex(out, value, 32);
        break;
    }
    case M_IMM6:
        outDec(out, code & 0x3F, 6);
        break;
    case M_IMM9:
    case M_UIMM9: {
        const auto value = (code & 0x1F) | (((code >> 18) & 0xF) << 5);
        outDec(out, value, mode == M_IMM9 ? -9 : 9);
        break;
    }
    case M_CCX:
        outCcName(out, (code >> 17) & 0xF);
        break;
    case M_D16BU: {
        const auto disp = (upperOf(code) & ~1) | ((code >> 5) & 1);
        outHex(out, disp, -16);
        outReg(out.letter('['), reg1Of(code)).letter(']');
        break;
    }
    case M_EP4:
    case M_EP5H: {
        auto disp = code & 0xF;
        if (mode == M_EP5H)
            disp <<= 1;
        outHex(out, disp, 5);
        out.letter('[').text_P(TEXT_REG_EP).letter(']');
        break;
    }
    case M_LIST:
        outRegList(out, decodeRegList(code));
        break;
    case M_PIMM5:
        outDec(out, (code >> 1) & 0x1F, 5);
        break;
    case M_SP:
        out.text_P(TEXT_REG_SP);
        break;
    case M_PIMM:
        return decodePrepareImm(insn, out);
    case M_GREG:
    case M_SREG:
    case M_CC:
    case M_IREG:
    case M_DISP:
    case M_VALUE:
        // Reported by the assembler's parser only; no table entry names them.
        break;
    }
    return OK;
}

Error DisV850::decodeImpl(DisMemory &memory, Insn &_insn, StrBuffer &out) const {
    DisInsn insn(_insn, memory, out);
    const auto first = insn.readUint16();
    // A short read is a truncated instruction rather than an illegal one.
    // Report it before the table search, which starts by clearing the error.
    if (insn.getError() == NO_MEMORY)
        return _insn.setError(insn);
    Code code = first;
    if (isLongCode(first)) {
        code |= static_cast<Code>(insn.readUint16()) << 16;
        if (insn.getError() == NO_MEMORY)
            return _insn.setError(insn);
    }
    insn.setOpCode(code);
    if (searchOpCode(cpuType(), insn, out))
        return _insn.setError(insn);

    for (uint_fast8_t pos = 0; pos < MAX_OPERANDS; pos++) {
        const auto mode = insn.mode(pos);
        if (mode == M_NONE)
            break;
        if (pos)
            out.comma();
        if (decodeOperand(insn, out, mode))
            break;
    }
    return _insn.setError(insn);
}

}  // namespace v850
}  // namespace libasm

// Local Variables:
// mode: c++
// c-basic-offset: 4
// tab-width: 4
// End:
// vim: set ft=cpp et ts=4 sw=4:
