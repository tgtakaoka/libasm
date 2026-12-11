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
#include "asm_v850.h"

#include "reg_v850.h"
#include "table_v850.h"
#include "text_v850.h"

#include "parsers.h"

namespace libasm {
namespace v850 {

using namespace pseudo;
using namespace reg;
using namespace text::common;
using namespace text::v850;

namespace {

// The data directives of GNU as.
constexpr char TEXT_dHWORD[] = ".hword";
constexpr char TEXT_dSHORT[] = ".short";
constexpr char TEXT_dSPACE[] = ".space";

// An unaligned access masks the low address bits, so half-word and word data
// align to their size.
// clang-format off
constexpr Pseudo PSEUDOS[] = {
    { TEXT_dASCII, &Assembler::defineDataConstant, Assembler::DATA_BYTE                        },
    { TEXT_dBYTE,  &Assembler::defineDataConstant, Assembler::DATA_BYTE                        },
    { TEXT_dHWORD, &Assembler::defineDataConstant, Assembler::DATA_WORD|Assembler::DATA_ALIGN2 },
    { TEXT_dLONG,  &Assembler::defineDataConstant, Assembler::DATA_LONG|Assembler::DATA_ALIGN4 },
    { TEXT_dSHORT, &Assembler::defineDataConstant, Assembler::DATA_WORD|Assembler::DATA_ALIGN2 },
    { TEXT_dSPACE, &Assembler::allocateSpaces,     Assembler::DATA_BYTE                        },
    { TEXT_dWORD,  &Assembler::defineDataConstant, Assembler::DATA_LONG|Assembler::DATA_ALIGN4 },
};
// clang-format on

constexpr Pseudos PSEUDO_TABLE{ARRAY_RANGE(PSEUDOS)};

}  // namespace

const ValueParser::Plugins &AsmV850::defaultPlugins() {
    static const struct final : ValueParser::Plugins {
        const CommentParser &comment() const override { return SharpCommentParser::singleton(); }
        const SymbolParser &symbol() const override { return V850SymbolParser::singleton(); }
        const LetterParser &letter() const override { return CStyleLetterParser::singleton(); }
    } PLUGINS{};
    return PLUGINS;
}

AsmV850::AsmV850(const ValueParser::Plugins &plugins)
    : Assembler(plugins, PSEUDO_TABLE), Config(TABLE) {
    reset();
}

// A list12 operand names registers of r20 to r31, singly or as a range.
Error AsmV850::parseRegList(StrScanner &scan, Operand &op) const {
    auto p = scan;
    if (p.skipSpaces().expect('}')) {
        scan = p;
        return OK;
    }
    while (true) {
        const auto at = p.skipSpaces();
        const auto first = parseRegName(p, parser());
        if (first == NO_REG)
            return op.setError(at, UNKNOWN_OPERAND);
        auto last = first;
        if (p.skipSpaces().expect('-')) {
            const auto lastAt = p.skipSpaces();
            last = parseRegName(p, parser());
            if (last == NO_REG)
                return op.setError(lastAt, UNKNOWN_OPERAND);
            if (last < first)
                return op.setError(at, ILLEGAL_REGISTER);
        }
        const auto regs = ((UINT32_C(2) << last) - 1) & ~((UINT32_C(1) << first) - 1);
        if (regs & ~REG_LIST_MASK)
            return op.setError(at, REGISTER_NOT_ALLOWED);
        if (op.regs & regs)
            return op.setError(at, DUPLICATE_REGISTER);
        op.regs |= regs;
        if (p.skipSpaces().expect('}'))
            break;
        if (!p.expect(','))
            return op.setError(p, MISSING_CLOSING_DELIMITER);
    }
    scan = p;
    return OK;
}

Error AsmV850::parseOperand(StrScanner &scan, Operand &op) const {
    auto p = scan.skipSpaces();
    op.setAt(p);
    if (endOfLine(p))
        return OK;

    if (p.expect('{')) {
        if (parseRegList(p, op))
            return op.getError();
        op.mode = M_LIST;
        scan = p;
        return OK;
    }

    if (p.expect('[')) {
        const auto at = p.skipSpaces();
        op.regno = parseRegName(p, parser());
        if (op.regno == NO_REG)
            return op.setError(at, UNKNOWN_OPERAND);
        if (!p.skipSpaces().expect(']'))
            return op.setError(p, MISSING_CLOSING_BRACKET);
        op.mode = M_IREG;
        scan = p;
        return OK;
    }

    // A register name, a system register name or a condition name stands for
    // itself only when the operand ends with it.
    auto r = p;
    const auto regno = parseRegName(r, parser());
    if (regno != NO_REG && (endOfLine(r.skipSpaces()) || *r == ',')) {
        op.mode = M_GREG;
        op.regno = regno;
        scan = r;
        return OK;
    }
    r = p;
    const auto regid = parseSysRegName(r, parser(), cpuType());
    if (regid != NO_REG && (endOfLine(r.skipSpaces()) || *r == ',')) {
        op.mode = M_SREG;
        op.regno = regid;
        scan = r;
        return OK;
    }
    r = p;
    const auto cc = parseCcName(r, parser());
    if (cc != NO_CC && (endOfLine(r.skipSpaces()) || *r == ',')) {
        op.mode = M_CC;
        op.regno = cc;
        scan = r;
        return OK;
    }

    op.val = parseInteger(p, op, '[');
    if (op.hasError())
        return op.getError();
    if (p.skipSpaces().expect('[')) {
        const auto at = p.skipSpaces();
        op.regno = parseRegName(p, parser());
        if (op.regno == NO_REG)
            return op.setError(at, UNKNOWN_OPERAND);
        if (!p.skipSpaces().expect(']'))
            return op.setError(p, MISSING_CLOSING_BRACKET);
        op.mode = M_DISP;
    } else {
        op.mode = M_VALUE;
    }
    scan = p;
    return OK;
}

void AsmV850::encodeRegister(AsmInsn &insn, const Operand &op, AddrMode mode) const {
    // Appendix C gives a field holding r0 to another instruction, or to none.
    if ((mode == M_R1NZ || mode == M_R2NZ || mode == M_IR1X) && op.regno == 0)
        insn.setErrorIf(op, REGISTER_NOT_ALLOWED);
    const auto pos = (mode == M_R2 || mode == M_R2NZ) ? 11
                     : mode == M_R3                   ? 27
                     : mode == M_IR1X                 ? 16
                                                      : 0;
    insn.embed(static_cast<Code>(op.regno) << pos);
}

// A system register is named, or given as its number (Table 2-1).
void AsmV850::encodeSysReg(AsmInsn &insn, const Operand &op, AddrMode mode) const {
    uint8_t regid;
    if (op.mode == M_SREG) {
        regid = op.regno;
    } else {
        if (op.val.overflow(31))
            insn.setErrorIf(op, OVERFLOW_RANGE);
        regid = op.val.getUnsigned() & 0x1F;
        if (sysRegName_P(cpuType(), regid) == nullptr)
            insn.setErrorIf(op, ILLEGAL_REGISTER);
    }
    // LDSR may not write the read-only ECR.
    if (mode == M_SR2 && regid == SREG_ECR)
        insn.setErrorIf(op, REGISTER_NOT_ALLOWED);
    const auto pos = mode == M_SR2 ? 11 : 0;
    insn.embed(static_cast<Code>(regid) << pos);
}

void AsmV850::encodeImmediate(AsmInsn &insn, const Operand &op, AddrMode mode) const {
    const auto &val = op.val;
    const auto u = val.getUnsigned();
    switch (mode) {
    case M_IMM5:
    case M_IMM5F:
        if (val.overflow(15, -16))
            insn.setErrorIf(op, OVERFLOW_RANGE);
        insn.embed(u & 0x1F);
        break;
    case M_IMM6:
        if (val.overflow(63))
            insn.setErrorIf(op, OVERFLOW_RANGE);
        insn.embed(u & 0x3F);
        break;
    case M_IMM9:
    case M_UIMM9:
        if (mode == M_IMM9 ? val.overflow(255, -256) : val.overflow(511))
            insn.setErrorIf(op, OVERFLOW_RANGE);
        insn.embed(u & 0x1F);
        insn.embed(static_cast<Code>((u >> 5) & 0xF) << 18);
        break;
    case M_PIMM5:
        if (val.overflow(31))
            insn.setErrorIf(op, OVERFLOW_RANGE);
        insn.embed((u & 0x1F) << 1);
        break;
    case M_IMM32:
        if (val.overflowUint32())
            insn.setErrorIf(op, OVERFLOW_RANGE);
        insn.embed(static_cast<Code>(u & 0xFFFF) << 16);
        insn.setExtra(u >> 16, 1);
        break;
    case M_UIMM5:
        if (val.overflow(31))
            insn.setErrorIf(op, OVERFLOW_RANGE);
        insn.embed(u & 0x1F);
        break;
    case M_IMM16:
        if (val.overflowInt16())
            insn.setErrorIf(op, OVERFLOW_RANGE);
        insn.embed(static_cast<Code>(u & 0xFFFF) << 16);
        break;
    case M_UIMM16:
        if (val.overflowUint16())
            insn.setErrorIf(op, OVERFLOW_RANGE);
        insn.embed(static_cast<Code>(u & 0xFFFF) << 16);
        break;
    case M_BIT3:
        if (val.overflow(7))
            insn.setErrorIf(op, OVERFLOW_RANGE);
        insn.embed(static_cast<Code>(u & 7) << 11);
        break;
    default:
        break;
    }
}

// The displacement field leaves out the low bits a halfword or word access
// does not use, so a displacement which has them set has no encoding.
void AsmV850::encodeDisplacement(AsmInsn &insn, const Operand &op, AddrMode mode) const {
    const auto &val = op.val;
    const auto disp = val.getUnsigned();
    switch (mode) {
    case M_D16:
    case M_D16H:
        if (val.overflowInt16())
            insn.setErrorIf(op, OVERFLOW_RANGE);
        if (mode == M_D16H && (disp & 1))
            insn.setErrorIf(op, OPERAND_NOT_ALIGNED);
        insn.embed(op.regno);
        insn.embed(static_cast<Code>(disp & (mode == M_D16H ? 0xFFFE : 0xFFFF)) << 16);
        break;
    case M_EP7:
        if (val.overflow(0x7F))
            insn.setErrorIf(op, OVERFLOW_RANGE);
        insn.embed(disp & 0x7F);
        break;
    case M_EP8H:
        if (val.overflow(0xFF))
            insn.setErrorIf(op, OVERFLOW_RANGE);
        if (disp & 1)
            insn.setErrorIf(op, OPERAND_NOT_ALIGNED);
        insn.embed((disp >> 1) & 0x7F);
        break;
    case M_EP8W:
        if (val.overflow(0xFF))
            insn.setErrorIf(op, OVERFLOW_RANGE);
        if (disp & 3)
            insn.setErrorIf(op, OPERAND_NOT_ALIGNED);
        insn.embed((disp >> 1) & 0x7E);
        break;
    case M_D16BU:
        if (val.overflowInt16())
            insn.setErrorIf(op, OVERFLOW_RANGE);
        insn.embed(op.regno);
        insn.embed((disp & 1) << 5);
        insn.embed(static_cast<Code>(disp & 0xFFFE) << 16);
        break;
    case M_EP4:
        if (val.overflow(0xF))
            insn.setErrorIf(op, OVERFLOW_RANGE);
        insn.embed(disp & 0xF);
        break;
    case M_EP5H:
        if (val.overflow(0x1F))
            insn.setErrorIf(op, OVERFLOW_RANGE);
        if (disp & 1)
            insn.setErrorIf(op, OPERAND_NOT_ALIGNED);
        insn.embed((disp >> 1) & 0xF);
        break;
    default:
        break;
    }
}

// A branch names the address it reaches, and the displacement is measured from
// the branch itself.  The program counter drops a carry out of its top bit, so
// the distance is taken within its width.
void AsmV850::encodeRelative(AsmInsn &insn, const Operand &op, AddrMode mode) const {
    const auto base = insn.address();
    const auto target = op.getError() ? base : op.val.getUnsigned();
    const auto pcMask = (UINT32_C(1) << pcWidth()) - 1;
    if (target > pcMask)
        insn.setErrorIf(op, OVERFLOW_RANGE);
    if (target & 1)
        insn.setErrorIf(op, OPERAND_NOT_ALIGNED);
    const auto delta = signExtend((target - base) & pcMask, pcWidth());
    const auto disp = static_cast<Code>(delta);
    if (mode == M_REL9) {
        if (overflowDelta(delta, 9))
            insn.setErrorIf(op, OPERAND_TOO_FAR);
        insn.embed(((disp >> 4) & 0x1F) << 11);
        insn.embed(((disp >> 1) & 7) << 4);
    } else {
        if (overflowDelta(delta, 22))
            insn.setErrorIf(op, OPERAND_TOO_FAR);
        insn.embed((disp >> 16) & 0x3F);
        insn.embed((disp & 0xFFFE) << 16);
    }
}

// Bits 20 and 19 select what follows the instruction: a 16-bit immediate
// sign-extended, one shifted left by 16, or a 32-bit one.  The shortest which
// holds the value is taken, and an undefined symbol takes the shortest; a later
// pass settles it.
void AsmV850::encodePrepareImm(AsmInsn &insn, const Operand &op) const {
    const auto &val = op.val;
    if (val.overflowUint32())
        insn.setErrorIf(op, OVERFLOW_RANGE);
    const auto u = val.getUnsigned();
    if (val.isUndefined() || !overflowDelta(signExtend(u, 32), 16)) {
        insn.embed(UINT32_C(1) << 19);
        insn.setExtra(u & 0xFFFF, 1);
    } else if ((u & 0xFFFF) == 0) {
        insn.embed(UINT32_C(2) << 19);
        insn.setExtra(u >> 16, 1);
    } else {
        insn.embed(UINT32_C(3) << 19);
        insn.setExtra(u, 2);
    }
}

void AsmV850::encodeOperand(AsmInsn &insn, const Operand &op, AddrMode mode) const {
    switch (mode) {
    case M_R1:
    case M_R2:
    case M_R1NZ:
    case M_R2NZ:
    case M_IR1:
    case M_R3:
    case M_IR1X:
        encodeRegister(insn, op, mode);
        break;
    case M_SR1:
    case M_SR2:
        encodeSysReg(insn, op, mode);
        break;
    case M_IMM5:
    case M_UIMM5:
    case M_IMM16:
    case M_UIMM16:
    case M_BIT3:
    case M_IMM5F:
    case M_IMM6:
    case M_IMM9:
    case M_UIMM9:
    case M_PIMM5:
    case M_IMM32:
        encodeImmediate(insn, op, mode);
        break;
    case M_CC4:
        insn.embed(op.regno);
        break;
    case M_CCX:
        insn.embed(static_cast<Code>(op.regno) << 17);
        break;
    case M_LIST:
        insn.embed(encodeRegList(op.regs));
        break;
    case M_PIMM:
        encodePrepareImm(insn, op);
        break;
    case M_D16:
    case M_D16H:
    case M_EP7:
    case M_EP8H:
    case M_EP8W:
    case M_D16BU:
    case M_EP4:
    case M_EP5H:
        encodeDisplacement(insn, op, mode);
        break;
    case M_REL9:
    case M_REL22:
        encodeRelative(insn, op, mode);
        break;
    default:
        break;
    }
}

Error AsmV850::encodeImpl(StrScanner &scan, Insn &_insn) const {
    AsmInsn insn(_insn);
    for (uint_fast8_t pos = 0; pos < MAX_OPERANDS; pos++) {
        auto &op = insn.operands[pos];
        if (parseOperand(scan, op) && op.hasError())
            return _insn.setError(op);
        if (op.mode == M_NONE)
            break;
        if (!scan.skipSpaces().expect(','))
            break;
    }
    scan.skipSpaces();

    if (searchName(cpuType(), insn))
        return _insn.setError(insn.operands[0], insn);

    for (uint_fast8_t pos = 0; pos < MAX_OPERANDS; pos++) {
        const auto &op = insn.operands[pos];
        encodeOperand(insn, op, insn.mode(pos));
        // Carry over an error the operand tolerated while parsing, such as a
        // reference which stayed undefined.
        insn.setErrorIf(op);
    }
    insn.emitInsn();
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
