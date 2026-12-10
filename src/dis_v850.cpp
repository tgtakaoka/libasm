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
      _opt_spAlias(this, &DisV850::setSpAlias, OPT_BOOL_SP_ALIAS, OPT_DESC_SP_ALIAS) {
    reset();
}

void DisV850::reset() {
    Disassembler::reset();
    setSpAlias(false);
}

Error DisV850::setSpAlias(bool enable) {
    _spAlias = enable;
    return OK;
}

// r3 is the stack pointer (Figure 2-1).
StrBuffer &DisV850::outReg(StrBuffer &out, uint8_t regno) const {
    if (_spAlias && regno == REG_SP)
        return out.text_P(TEXT_REG_SP);
    return outRegName(out, regno);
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
        const auto name_P = sysRegName_P(regid);
        if (name_P == nullptr || (mode == M_SR2 && regid == SREG_ECR)) {
            insn.setError(out, ILLEGAL_REGISTER);
            outDec(out, regid, 5);
            return insn.getError();
        }
        out.text_P(name_P);
        break;
    }
    case M_IMM5:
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
