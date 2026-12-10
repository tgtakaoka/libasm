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
#include "text_v850.h"

using namespace libasm::text::v850;

namespace libasm {
namespace v850 {

#define E0(_code, _name) {_code, Entry::Flags::create(), _name}
#define E1(_code, _name, _o1) {_code, Entry::Flags::create(_o1), _name}
#define E2(_code, _name, _o1, _o2) {_code, Entry::Flags::create(_o1, _o2), _name}
#define E3(_code, _name, _o1, _o2, _o3) {_code, Entry::Flags::create(_o1, _o2, _o3), _name}

// clang-format off
// Operands are listed in the order the manual writes them.  Where Appendix C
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

constexpr uint8_t INDEX_V850[] = {0};

// clang-format on

using EntryPage = entry::TableBase<Entry>;

constexpr EntryPage V850_PAGES[] = {
        {ARRAY_RANGE(TABLE_V850), ARRAY_RANGE(INDEX_V850)},
};

using Cpu = entry::CpuBase<CpuType, EntryPage>;

constexpr Cpu CPU_TABLE[] = {
        {V850, TEXT_CPU_V850, ARRAY_RANGE(V850_PAGES)},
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
