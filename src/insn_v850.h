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

#ifndef __LIBASM_INSN_V850_H__
#define __LIBASM_INSN_V850_H__

#include "config_v850.h"
#include "entry_v850.h"
#include "insn_base.h"
#include "reg_v850.h"
#include "value.h"

namespace libasm {
namespace v850 {

// The table matches the whole instruction code, which is wider than the
// halfword Config lists by.
struct CodeConfig {
    using opcode_t = Code;
};

struct EntryInsn : EntryInsnBase<CodeConfig, Entry> {
    AddrMode mode(uint_fast8_t pos) const { return flags().mode(pos); }
};

struct Operand final : ErrorAt {
    AddrMode mode;
    // The register of M_GREG, M_IREG and M_DISP, the system register of M_SREG
    // and the condition code of M_CC.
    uint8_t regno;
    // The registers of M_LIST, bit n standing for rn.
    uint32_t regs;
    Value val;
    Operand() : mode(M_NONE), regno(0), regs(0), val() {}
};

struct AsmInsn final : AsmInsnImpl<Config>, EntryInsn {
    AsmInsn(Insn &insn) : AsmInsnImpl(insn), _extra(0), _extraHalfwords(0) {}

    Operand operands[MAX_OPERANDS];

    // The immediate MOV imm32 and PREPARE carry after the instruction code.
    void setExtra(uint32_t extra, uint8_t halfwords) {
        _extra = extra;
        _extraHalfwords = halfwords;
    }

    void emitInsn() {
        const auto code = opCode();
        emitUint16(static_cast<uint16_t>(code), 0);
        uint8_t pos = 2;
        if (isLongCode(static_cast<uint16_t>(code))) {
            emitUint16(static_cast<uint16_t>(code >> 16), pos);
            pos += 2;
        }
        for (uint8_t i = 0; i < _extraHalfwords; i++, pos += 2)
            emitUint16(static_cast<uint16_t>(_extra >> (i * 16)), pos);
    }

private:
    uint32_t _extra;
    uint8_t _extraHalfwords;
};

struct DisInsn final : DisInsnImpl<Config>, EntryInsn {
    DisInsn(Insn &insn, DisMemory &memory, const StrBuffer &out) : DisInsnImpl(insn, memory, out) {}
};

}  // namespace v850
}  // namespace libasm

#endif  // __LIBASM_INSN_V850_H__

// Local Variables:
// mode: c++
// c-basic-offset: 4
// tab-width: 4
// End:
// vim: set ft=cpp et ts=4 sw=4:
