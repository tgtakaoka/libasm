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

#include "table_v850.h"

#include "entry_table.h"
#include "entry_v850.h"
#include "reg_v850.h"
#include "text_v850.h"

using namespace libasm::text::v850;
using namespace libasm::v850::reg;

namespace libasm {
namespace v850 {

#define E0(_code, _name) {_code, Entry::Flags::create(), _name}
#define E1(_code, _name, _o1) {_code, Entry::Flags::create(_o1), _name}
#define E2(_code, _name, _o1, _o2) {_code, Entry::Flags::create(_o1, _o2), _name}
#define E3(_code, _name, _o1, _o2, _o3) {_code, Entry::Flags::create(_o1, _o2, _o3), _name}
#define E4(_code, _name, _o1, _o2, _o3, _o4) \
    {_code, Entry::Flags::create(_o1, _o2, _o3, _o4), _name}

// clang-format off
// Operands are listed in the order the manual writes them, and the
// disassembler takes the first entry which matches.  Where Appendix C
// gives an encoding to another instruction, or leaves it undefined, when a
// register field holds r0, the operand takes a nonzero mode; the manual also
// tells not to specify r0 as the destination of those instructions.
constexpr Entry TABLE_V850[] = {
    // Format I
    E0(0x0000, TEXT_NOP),
    E2(0x0000, TEXT_MOV,     M_R1,     M_R2),
    E2(0x0020, TEXT_NOT,     M_R1,     M_R2),
    E2(0x0040, TEXT_DIVH,    M_R1NZ,   M_R2NZ),
    E1(0x0060, TEXT_JMP,     M_IR1),
    E2(0x0080, TEXT_SATSUBR, M_R1,     M_R2NZ),
    E2(0x00A0, TEXT_SATSUB,  M_R1,     M_R2NZ),
    E2(0x00C0, TEXT_SATADD,  M_R1,     M_R2NZ),
    E2(0x00E0, TEXT_MULH,    M_R1,     M_R2NZ),
    E2(0x0100, TEXT_OR,      M_R1,     M_R2),
    E2(0x0120, TEXT_XOR,     M_R1,     M_R2),
    E2(0x0140, TEXT_AND,     M_R1,     M_R2),
    E2(0x0160, TEXT_TST,     M_R1,     M_R2),
    E2(0x0180, TEXT_SUBR,    M_R1,     M_R2),
    E2(0x01A0, TEXT_SUB,     M_R1,     M_R2),
    E2(0x01C0, TEXT_ADD,     M_R1,     M_R2),
    E2(0x01E0, TEXT_CMP,     M_R1,     M_R2),
    // Format II
    E2(0x0200, TEXT_MOV,     M_IMM5,   M_R2NZ),
    E2(0x0220, TEXT_SATADD,  M_IMM5,   M_R2NZ),
    E2(0x0240, TEXT_ADD,     M_IMM5,   M_R2),
    E2(0x0260, TEXT_CMP,     M_IMM5,   M_R2),
    E2(0x0280, TEXT_SHR,     M_UIMM5,  M_R2),
    E2(0x02A0, TEXT_SAR,     M_UIMM5,  M_R2),
    E2(0x02C0, TEXT_SHL,     M_UIMM5,  M_R2),
    E2(0x02E0, TEXT_MULH,    M_IMM5,   M_R2NZ),
    // Format IV
    E2(0x0300, TEXT_SLD_B,   M_EP7,    M_R2),
    E2(0x0380, TEXT_SST_B,   M_R2,     M_EP7),
    E2(0x0400, TEXT_SLD_H,   M_EP8H,   M_R2),
    E2(0x0480, TEXT_SST_H,   M_R2,     M_EP8H),
    E2(0x0500, TEXT_SLD_W,   M_EP8W,   M_R2),
    E2(0x0501, TEXT_SST_W,   M_R2,     M_EP8W),
    // Format III; Table 5-8 names each condition code once in its first three
    // groups, and those names are the ones written.
    E1(0x0580, TEXT_BV,      M_REL9),
    E1(0x0581, TEXT_BL,      M_REL9),
    E1(0x0582, TEXT_BE,      M_REL9),
    E1(0x0583, TEXT_BNH,     M_REL9),
    E1(0x0584, TEXT_BN,      M_REL9),
    E1(0x0585, TEXT_BR,      M_REL9),
    E1(0x0586, TEXT_BLT,     M_REL9),
    E1(0x0587, TEXT_BLE,     M_REL9),
    E1(0x0588, TEXT_BNV,     M_REL9),
    E1(0x0589, TEXT_BNL,     M_REL9),
    E1(0x058A, TEXT_BNE,     M_REL9),
    E1(0x058B, TEXT_BH,      M_REL9),
    E1(0x058C, TEXT_BP,      M_REL9),
    E1(0x058D, TEXT_BSA,     M_REL9),
    E1(0x058E, TEXT_BGE,     M_REL9),
    E1(0x058F, TEXT_BGT,     M_REL9),
    // The other names Table 5-8 gives a condition code, for the assembler.
    E1(0x0581, TEXT_BC,      M_REL9),
    E1(0x0582, TEXT_BZ,      M_REL9),
    E1(0x0589, TEXT_BNC,     M_REL9),
    E1(0x058A, TEXT_BNZ,     M_REL9),
    // Format VI
    E3(0x0600, TEXT_ADDI,    M_IMM16,  M_R1, M_R2),
    E3(0x0620, TEXT_MOVEA,   M_IMM16,  M_R1, M_R2NZ),
    E3(0x0640, TEXT_MOVHI,   M_UIMM16, M_R1, M_R2NZ),
    E3(0x0660, TEXT_SATSUBI, M_IMM16,  M_R1, M_R2NZ),
    E3(0x0680, TEXT_ORI,     M_UIMM16, M_R1, M_R2),
    E3(0x06A0, TEXT_XORI,    M_UIMM16, M_R1, M_R2),
    E3(0x06C0, TEXT_ANDI,    M_UIMM16, M_R1, M_R2),
    E3(0x06E0, TEXT_MULHI,   M_IMM16,  M_R1, M_R2NZ),
    // Format VII
    E2(0x00000700, TEXT_LD_B,  M_D16,  M_R2),
    E2(0x00000720, TEXT_LD_H,  M_D16H, M_R2),
    E2(0x00010720, TEXT_LD_W,  M_D16H, M_R2),
    E2(0x00000740, TEXT_ST_B,  M_R2,   M_D16),
    E2(0x00000760, TEXT_ST_H,  M_R2,   M_D16H),
    E2(0x00010760, TEXT_ST_W,  M_R2,   M_D16H),
    // Format V; JARL with r0 is JR.
    E1(0x00000780, TEXT_JR,    M_REL22),
    E2(0x00000780, TEXT_JARL,  M_REL22, M_R2NZ),
    // Format VIII
    E2(0x000007C0, TEXT_SET1,  M_BIT3, M_D16),
    E2(0x000047C0, TEXT_NOT1,  M_BIT3, M_D16),
    E2(0x000087C0, TEXT_CLR1,  M_BIT3, M_D16),
    E2(0x0000C7C0, TEXT_TST1,  M_BIT3, M_D16),
    // Format IX; LDSR holds reg2 in the reg1 field and regID in the reg2 one.
    E2(0x000007E0, TEXT_SETF,  M_CC4,  M_R2),
    E2(0x002007E0, TEXT_LDSR,  M_R1,   M_SR2),
    E2(0x004007E0, TEXT_STSR,  M_SR1,  M_R2),
    E2(0x008007E0, TEXT_SHR,   M_R1,   M_R2),
    E2(0x00A007E0, TEXT_SAR,   M_R1,   M_R2),
    E2(0x00C007E0, TEXT_SHL,   M_R1,   M_R2),
    // Format X
    E1(0x010007E0, TEXT_TRAP,  M_UIMM5),
    E0(0x012007E0, TEXT_HALT),
    E0(0x014007E0, TEXT_RETI),
    E0(0x016007E0, TEXT_DI),
    E0(0x016087E0, TEXT_EI),
};

constexpr uint8_t INDEX_V850[] = {
     15,  // TEXT_ADD
     19,  // TEXT_ADD
     51,  // TEXT_ADDI
     11,  // TEXT_AND
     57,  // TEXT_ANDI
     47,  // TEXT_BC
     33,  // TEXT_BE
     45,  // TEXT_BGE
     46,  // TEXT_BGT
     42,  // TEXT_BH
     32,  // TEXT_BL
     38,  // TEXT_BLE
     37,  // TEXT_BLT
     35,  // TEXT_BN
     49,  // TEXT_BNC
     41,  // TEXT_BNE
     34,  // TEXT_BNH
     40,  // TEXT_BNL
     39,  // TEXT_BNV
     50,  // TEXT_BNZ
     43,  // TEXT_BP
     36,  // TEXT_BR
     44,  // TEXT_BSA
     31,  // TEXT_BV
     48,  // TEXT_BZ
     69,  // TEXT_CLR1
     16,  // TEXT_CMP
     20,  // TEXT_CMP
     80,  // TEXT_DI
      3,  // TEXT_DIVH
     81,  // TEXT_EI
     78,  // TEXT_HALT
     66,  // TEXT_JARL
      4,  // TEXT_JMP
     65,  // TEXT_JR
     59,  // TEXT_LD
     60,  // TEXT_LD
     61,  // TEXT_LD
     72,  // TEXT_LDSR
      1,  // TEXT_MOV
     17,  // TEXT_MOV
     52,  // TEXT_MOVEA
     53,  // TEXT_MOVHI
      8,  // TEXT_MULH
     24,  // TEXT_MULH
     58,  // TEXT_MULHI
      0,  // TEXT_NOP
      2,  // TEXT_NOT
     68,  // TEXT_NOT1
      9,  // TEXT_OR
     55,  // TEXT_ORI
     79,  // TEXT_RETI
     22,  // TEXT_SAR
     75,  // TEXT_SAR
      7,  // TEXT_SATADD
     18,  // TEXT_SATADD
      6,  // TEXT_SATSUB
     54,  // TEXT_SATSUBI
      5,  // TEXT_SATSUBR
     67,  // TEXT_SET1
     71,  // TEXT_SETF
     23,  // TEXT_SHL
     76,  // TEXT_SHL
     21,  // TEXT_SHR
     74,  // TEXT_SHR
     25,  // TEXT_SLD
     27,  // TEXT_SLD
     29,  // TEXT_SLD
     26,  // TEXT_SST
     28,  // TEXT_SST
     30,  // TEXT_SST
     62,  // TEXT_ST
     63,  // TEXT_ST
     64,  // TEXT_ST
     73,  // TEXT_STSR
     14,  // TEXT_SUB
     13,  // TEXT_SUBR
     77,  // TEXT_TRAP
     12,  // TEXT_TST
     70,  // TEXT_TST1
     10,  // TEXT_XOR
     56,  // TEXT_XORI
};

// The V850E takes most of the encodings the V850 leaves undefined or gives to
// an instruction writing r0 (Appendix D), so its page is searched first.
constexpr Entry TABLE_V850E[] = {
    // Format I
    E1(0x0040, TEXT_SWITCH,  M_R1NZ),
    E1(0x0080, TEXT_ZXB,     M_R1),
    E1(0x00A0, TEXT_SXB,     M_R1),
    E1(0x00C0, TEXT_ZXH,     M_R1),
    E1(0x00E0, TEXT_SXH,     M_R1),
    // Format II
    E1(0x0200, TEXT_CALLT,   M_IMM6),
    // Format IV
    E2(0x0060, TEXT_SLD_BU,  M_EP4,    M_R2NZ),
    E2(0x0070, TEXT_SLD_HU,  M_EP5H,   M_R2NZ),
    // Format II and VI; the assembler takes MOV imm32, reg1 for an immediate
    // which does not fit imm5.
    E2(0x0200, TEXT_MOV,         M_IMM5F,  M_R2NZ),
    E2(0x00000620, TEXT_MOV,     M_IMM32,  M_R1),
    // Format VII
    E2(0x00010780, TEXT_LD_BU,   M_D16BU,  M_R2NZ),
    E2(0x000107E0, TEXT_LD_HU,   M_D16H,   M_R2NZ),
    // Format IX
    E2(0x020007E0, TEXT_SASF,    M_CC4,    M_R2),
    E2(0x00E007E0, TEXT_SET1,    M_R2,     M_IR1),
    E2(0x00E207E0, TEXT_NOT1,    M_R2,     M_IR1),
    E2(0x00E407E0, TEXT_CLR1,    M_R2,     M_IR1),
    E2(0x00E607E0, TEXT_TST1,    M_R2,     M_IR1),
    // Format X
    E0(0x014407E0, TEXT_CTRET),
    // Format XI
    E3(0x022007E0, TEXT_MUL,     M_R1,     M_R2, M_R3),
    E3(0x022207E0, TEXT_MULU,    M_R1,     M_R2, M_R3),
    E3(0x028007E0, TEXT_DIVH,    M_R1,     M_R2, M_R3),
    E3(0x028207E0, TEXT_DIVHU,   M_R1,     M_R2, M_R3),
    E3(0x02C007E0, TEXT_DIV,     M_R1,     M_R2, M_R3),
    E3(0x02C207E0, TEXT_DIVU,    M_R1,     M_R2, M_R3),
    E4(0x032007E0, TEXT_CMOV,    M_CCX,    M_R1, M_R2, M_R3),
    // Format XII
    E3(0x024007E0, TEXT_MUL,     M_IMM9,   M_R2, M_R3),
    E3(0x024207E0, TEXT_MULU,    M_UIMM9,  M_R2, M_R3),
    E4(0x030007E0, TEXT_CMOV,    M_CCX,    M_IMM5, M_R2, M_R3),
    E2(0x034007E0, TEXT_BSW,     M_R2,     M_R3),
    E2(0x034207E0, TEXT_BSH,     M_R2,     M_R3),
    E2(0x034407E0, TEXT_HSW,     M_R2,     M_R3),
    // Format XIII; the third operand of PREPARE loads ep.
    E2(0x00000640, TEXT_DISPOSE, M_PIMM5,  M_LIST),
    E3(0x00000640, TEXT_DISPOSE, M_PIMM5,  M_LIST, M_IR1X),
    E2(0x00010780, TEXT_PREPARE, M_LIST,   M_PIMM5),
    E3(0x00030780, TEXT_PREPARE, M_LIST,   M_PIMM5, M_SP),
    E3(0x00030780, TEXT_PREPARE, M_LIST,   M_PIMM5, M_PIMM),
};

constexpr uint8_t INDEX_V850E[] = {
     29,  // TEXT_BSH
     28,  // TEXT_BSW
      5,  // TEXT_CALLT
     15,  // TEXT_CLR1
     24,  // TEXT_CMOV
     27,  // TEXT_CMOV
     17,  // TEXT_CTRET
     31,  // TEXT_DISPOSE
     32,  // TEXT_DISPOSE
     22,  // TEXT_DIV
     20,  // TEXT_DIVH
     21,  // TEXT_DIVHU
     23,  // TEXT_DIVU
     30,  // TEXT_HSW
     10,  // TEXT_LD
     11,  // TEXT_LD
      8,  // TEXT_MOV
      9,  // TEXT_MOV
     18,  // TEXT_MUL
     25,  // TEXT_MUL
     19,  // TEXT_MULU
     26,  // TEXT_MULU
     14,  // TEXT_NOT1
     33,  // TEXT_PREPARE
     34,  // TEXT_PREPARE
     35,  // TEXT_PREPARE
     12,  // TEXT_SASF
     13,  // TEXT_SET1
      6,  // TEXT_SLD
      7,  // TEXT_SLD
      0,  // TEXT_SWITCH
      2,  // TEXT_SXB
      4,  // TEXT_SXH
     16,  // TEXT_TST1
      1,  // TEXT_ZXB
      3,  // TEXT_ZXH
};

// clang-format on

using EntryPage = entry::TableBase<Entry>;

constexpr EntryPage V850_PAGES[] = {
        {ARRAY_RANGE(TABLE_V850), ARRAY_RANGE(INDEX_V850)},
};

constexpr EntryPage V850E_PAGES[] = {
        {ARRAY_RANGE(TABLE_V850E), ARRAY_RANGE(INDEX_V850E)},
        {ARRAY_RANGE(TABLE_V850), ARRAY_RANGE(INDEX_V850)},
};

using Cpu = entry::CpuBase<CpuType, EntryPage>;

constexpr Cpu CPU_TABLE[] = {
        {V850, TEXT_CPU_V850, ARRAY_RANGE(V850_PAGES)},
        {V850E, TEXT_CPU_V850E, ARRAY_RANGE(V850E_PAGES)},
};

namespace {

const Cpu *cpu(CpuType cpuType) {
    return Cpu::search(cpuType, ARRAY_RANGE(CPU_TABLE));
}

// A nonzero mode turns down a field holding r0, which encodes another
// instruction or none.
bool registersAllowed(Code code, const Entry::Flags &flags) {
    for (uint_fast8_t pos = 0; pos < MAX_OPERANDS; pos++) {
        const auto mode = flags.mode(pos);
        if (mode == M_R1NZ && (code & operandMask(M_R1NZ)) == 0)
            return false;
        if (mode == M_R2NZ && (code & operandMask(M_R2NZ)) == 0)
            return false;
        if (mode == M_IR1X && (code & operandMask(M_IR1X)) == 0)
            return false;
    }
    return true;
}

// The parser reports a register, a system register, a condition, an indirect
// register, a displacement with its base register, or a bare expression; which
// field it occupies follows from the entry.
bool acceptMode(const Operand &op, AddrMode table) {
    if (op.mode == table)
        return true;
    switch (table) {
    case M_R1:
    case M_R2:
    case M_R1NZ:
    case M_R2NZ:
        return op.mode == M_GREG;
    case M_IR1:
        return op.mode == M_IREG;
    case M_SR1:
    case M_SR2:
        return op.mode == M_SREG || op.mode == M_VALUE;
    case M_IMM5:
    case M_UIMM5:
    case M_IMM16:
    case M_UIMM16:
    case M_BIT3:
    case M_REL9:
    case M_REL22:
        return op.mode == M_VALUE;
    case M_CC4:
        return op.mode == M_CC;
    case M_D16:
    case M_D16H:
        return op.mode == M_DISP;
    case M_EP7:
    case M_EP8H:
    case M_EP8W:
    case M_EP4:
    case M_EP5H:
        return op.mode == M_DISP && op.regno == REG_EP;
    case M_R3:
        return op.mode == M_GREG;
    case M_IR1X:
        return op.mode == M_IREG;
    case M_IMM5F:
        // An undefined symbol takes the shorter form; a later pass settles it.
        return op.mode == M_VALUE && (op.val.isUndefined() || !op.val.overflow(15, -16));
    case M_IMM32:
    case M_IMM6:
    case M_IMM9:
    case M_UIMM9:
    case M_PIMM5:
    case M_PIMM:
        return op.mode == M_VALUE;
    case M_CCX:
        return op.mode == M_CC;
    case M_D16BU:
        return op.mode == M_DISP;
    case M_SP:
        return op.mode == M_GREG && op.regno == REG_SP;
    default:
        return false;
    }
}

bool acceptOperands(AsmInsn &insn, const Entry *entry) {
    const auto flags = entry->readFlags();
    for (uint_fast8_t pos = 0; pos < MAX_OPERANDS; pos++) {
        if (!acceptMode(insn.operands[pos], flags.mode(pos)))
            return false;
    }
    return true;
}

bool matchOpCode(DisInsn &insn, const Entry *entry, const EntryPage *) {
    const auto flags = entry->readFlags();
    const auto code = insn.opCode();
    if ((code & ~flags.mask()) != entry->readOpCode())
        return false;
    return registersAllowed(code, flags);
}

}  // namespace

Error searchName(CpuType cpuType, AsmInsn &insn) {
    cpu(cpuType)->searchName(insn, acceptOperands);
    return insn.getError();
}

Error searchOpCode(CpuType cpuType, DisInsn &insn, StrBuffer &out) {
    cpu(cpuType)->searchOpCode(insn, out, matchOpCode);
    return insn.getError();
}

const char *TableV850::listCpu_P() const {
    return TEXT_V850_LIST;
}

const char *TableV850::cpuName_P(CpuType cpuType) const {
    return cpu(cpuType)->name_P();
}

Error TableV850::searchCpuName(StrScanner &name, CpuType &cpuType) const {
    const auto *t = Cpu::search(name, ARRAY_RANGE(CPU_TABLE));
    if (t == nullptr)
        return UNSUPPORTED_CPU;
    cpuType = t->readCpuType();
    return OK;
}

const TableV850 TABLE;

}  // namespace v850
}  // namespace libasm

// Local Variables:
// mode: c++
// c-basic-offset: 4
// tab-width: 4
// End:
// vim: set ft=cpp et ts=4 sw=4:
