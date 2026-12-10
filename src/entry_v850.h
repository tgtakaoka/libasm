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

#ifndef __LIBASM_ENTRY_V850_H__
#define __LIBASM_ENTRY_V850_H__

#include <stdint.h>

#include "config_v850.h"
#include "entry_base.h"

namespace libasm {
namespace v850 {

// An entry holds the whole instruction code with its operand fields zeroed:
// the first halfword in bits 15-0 and, for a 32-bit format, the second
// halfword in bits 31-16.  A first halfword whose bits 10 and 9 are both set
// starts a 32-bit format (Formats V through XIII), and MOV imm32 and PREPARE
// carry their immediate in the halfwords which follow.
using Code = uint32_t;

static constexpr bool isLongCode(uint16_t first) {
    return (first & 0x0600) == 0x0600;
}

// Each addressing mode names both the operand kind and the field it occupies.
enum AddrMode : uint8_t {
    M_NONE = 0,
    M_R1 = 1,       // reg1, bits 4-0
    M_R2 = 2,       // reg2, bits 15-11
    M_R1NZ = 3,     // reg1 other than r0, bits 4-0
    M_R2NZ = 4,     // reg2 other than r0, bits 15-11
    M_IR1 = 5,      // [reg1], bits 4-0
    M_SR1 = 6,      // regID, bits 4-0
    M_SR2 = 7,      // regID, bits 15-11
    M_IMM5 = 8,     // imm5 sign-extended, bits 4-0
    M_UIMM5 = 9,    // imm5 zero-extended, bits 4-0
    M_IMM16 = 10,   // imm16 sign-extended, bits 31-16
    M_UIMM16 = 11,  // imm16 zero-extended, bits 31-16
    M_BIT3 = 12,    // bit#3, bits 13-11
    M_CC4 = 13,     // cccc, bits 3-0
    M_D16 = 14,     // disp16[reg1], bits 31-16 and 4-0
    M_D16H = 15,    // disp16[reg1] with disp16 even, bits 31-17 and 4-0
    M_EP7 = 16,     // disp7[ep], bits 6-0
    M_EP8H = 17,    // disp8[ep] with disp8 even, bits 6-0 hold disp8/2
    M_EP8W = 18,    // disp8[ep] with disp8 a multiple of 4, bits 6-1 hold disp8/4
    M_REL9 = 19,    // disp9, bits 15-11 and 6-4 hold disp9 bits 8-4 and 3-1
    M_REL22 = 20,   // disp22, bits 5-0 and 31-17 hold disp22 bits 21-16 and 15-1
    M_R3 = 21,      // reg3, bits 31-27
    M_IR1X = 22,    // [reg1] other than r0, bits 20-16
    M_IMM32 = 23,   // imm32, bits 31-16 and the halfword which follows
    M_IMM6 = 24,    // imm6 zero-extended, bits 5-0
    M_IMM9 = 25,    // imm9 sign-extended, bits 21-18 and 4-0
    M_UIMM9 = 26,   // imm9 zero-extended, bits 21-18 and 4-0
    M_CCX = 27,     // cccc, bits 20-17
    M_D16BU = 28,   // disp16[reg1], bits 31-17 and 5 hold disp16, 4-0 reg1
    M_EP4 = 29,     // disp4[ep], bits 3-0
    M_EP5H = 30,    // disp5[ep] with disp5 even, bits 3-0 hold disp5/2
    M_LIST = 31,    // list12, bits 31-21 and 0
    M_PIMM5 = 32,   // imm5 zero-extended, bits 5-1
    M_SP = 33,      // sp
    M_PIMM = 34,    // imm16 or imm32 loaded into ep, ff in bits 20-19
    M_IMM5F = 35,   // imm5 sign-extended, bits 4-0, when the value fits
    // What the assembler's parser reports; which field an operand occupies, and
    // what a bare expression means, follows from the entry it matches.  These
    // never appear in a table entry.
    M_GREG = 36,   // a general-purpose register
    M_SREG = 37,   // a system register name
    M_CC = 38,     // a condition name
    M_IREG = 39,   // [reg]
    M_DISP = 40,   // expression[reg]
    M_VALUE = 41,  // a bare expression
};

// The bits an operand of |mode| occupies.
static inline constexpr Code operandMask(AddrMode mode) {
    return mode == M_R1 || mode == M_R1NZ || mode == M_IR1 || mode == M_SR1 || mode == M_IMM5 ||
                           mode == M_UIMM5 || mode == M_IMM5F
                   ? UINT32_C(0x0000001F)
           : mode == M_R2 || mode == M_R2NZ || mode == M_SR2 ? UINT32_C(0x0000F800)
           : mode == M_IMM16 || mode == M_UIMM16             ? UINT32_C(0xFFFF0000)
           : mode == M_BIT3                                  ? UINT32_C(0x00003800)
           : mode == M_CC4                                   ? UINT32_C(0x0000000F)
           : mode == M_D16                                   ? UINT32_C(0xFFFF001F)
           : mode == M_D16H                                  ? UINT32_C(0xFFFE001F)
           : mode == M_EP7 || mode == M_EP8H                 ? UINT32_C(0x0000007F)
           : mode == M_EP8W                                  ? UINT32_C(0x0000007E)
           : mode == M_REL9                                  ? UINT32_C(0x0000F870)
           : mode == M_REL22                                 ? UINT32_C(0xFFFE003F)
           : mode == M_R3                                    ? UINT32_C(0xF8000000)
           : mode == M_IR1X                                  ? UINT32_C(0x001F0000)
           : mode == M_IMM32                                 ? UINT32_C(0xFFFF0000)
           : mode == M_IMM6                                  ? UINT32_C(0x0000003F)
           : mode == M_IMM9 || mode == M_UIMM9               ? UINT32_C(0x003C001F)
           : mode == M_CCX                                   ? UINT32_C(0x001E0000)
           : mode == M_D16BU                                 ? UINT32_C(0xFFFE003F)
           : mode == M_EP4 || mode == M_EP5H                 ? UINT32_C(0x0000000F)
           : mode == M_LIST                                  ? UINT32_C(0xFFE00001)
           : mode == M_PIMM5                                 ? UINT32_C(0x0000003E)
           : mode == M_PIMM                                  ? UINT32_C(0x00180000)
                                                             : UINT32_C(0);
}

// No instruction names more than four operands.
static constexpr uint_fast8_t MAX_OPERANDS = 4;

struct Entry final : entry::Base<Code> {
    struct Flags final {
        uint32_t _attr;

        static constexpr Flags create(AddrMode opr1 = M_NONE, AddrMode opr2 = M_NONE,
                AddrMode opr3 = M_NONE, AddrMode opr4 = M_NONE) {
            return Flags{(static_cast<uint32_t>(opr1) << mode1_gp) |
                         (static_cast<uint32_t>(opr2) << mode2_gp) |
                         (static_cast<uint32_t>(opr3) << mode3_gp) |
                         (static_cast<uint32_t>(opr4) << mode4_gp)};
        }

        AddrMode mode(uint_fast8_t pos) const {
            return AddrMode((_attr >> (pos * mode_bits)) & mode_gm);
        }

        // The bits which belong to operands; every other bit of the code must
        // equal the entry's.
        Code mask() const {
            Code m = 0;
            for (uint_fast8_t pos = 0; pos < MAX_OPERANDS; pos++)
                m |= operandMask(mode(pos));
            return m;
        }

    private:
        static constexpr int mode_bits = 6;
        static constexpr int mode1_gp = 0;
        static constexpr int mode2_gp = mode1_gp + mode_bits;
        static constexpr int mode3_gp = mode2_gp + mode_bits;
        static constexpr int mode4_gp = mode3_gp + mode_bits;
        static constexpr uint_fast8_t mode_gm = (1 << mode_bits) - 1;
    };

    constexpr Entry(Code code, Flags flags, const char *name_P)
        : Base(name_P, code), _flags_P(flags) {}

    Flags readFlags() const { return Flags{_flags_P._attr}; }

private:
    const Flags _flags_P;
};

}  // namespace v850
}  // namespace libasm

#endif  // __LIBASM_ENTRY_V850_H__

// Local Variables:
// mode: c++
// c-basic-offset: 4
// tab-width: 4
// End:
// vim: set ft=cpp et ts=4 sw=4:
