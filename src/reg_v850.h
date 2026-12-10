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

#ifndef __LIBASM_REG_V850_H__
#define __LIBASM_REG_V850_H__

#include <stdint.h>

#include "config_v850.h"
#include "str_buffer.h"
#include "str_scanner.h"

namespace libasm {

struct ValueParser;

namespace v850 {
namespace reg {

// r3 is the stack pointer (Figure 2-1).
static constexpr uint8_t REG_SP = 3;

// r30 is the element pointer SLD and SST address through.
static constexpr uint8_t REG_EP = 30;

// A register number no operand can hold.
static constexpr uint8_t NO_REG = 32;

// Reads r0 to r31 and the names Figure 2-1 gives r0, r3, r4, r5, r30 and r31.
// Returns NO_REG when |scan| does not start with a register name.
uint8_t parseRegName(StrScanner &scan, const ValueParser &parser);

StrBuffer &outRegName(StrBuffer &out, uint8_t regno);

// The name of system register |regid| on |cpuType|, or nullptr when the
// number is reserved there (Table 1-1 and Table 2-1).
const char *sysRegName_P(CpuType cpuType, uint8_t regid);

// Reads a system register name of |cpuType|, returning NO_REG when |scan|
// names none.
uint8_t parseSysRegName(StrScanner &scan, const ValueParser &parser, CpuType cpuType);

// ECR can be read with STSR but not written with LDSR (Table 2-1).
static constexpr uint8_t SREG_ECR = 4;

// The registers a list12 field names, as a mask with bit n standing for rn,
// and back.  |code| holds the field in bit 0 and bits 31-21.
uint32_t decodeRegList(uint32_t code);
uint32_t encodeRegList(uint32_t regs);

// The registers a list12 field can name, r20 to r31.
static constexpr uint32_t REG_LIST_MASK = UINT32_C(0xFFF00000);

// The condition code |cc| (Table 5-9).
StrBuffer &outCcName(StrBuffer &out, uint8_t cc);

// A condition name no condition code has.
static constexpr uint8_t NO_CC = 16;

// Reads a condition name of Table 5-9, returning NO_CC when |scan| names none.
uint8_t parseCcName(StrScanner &scan, const ValueParser &parser);

}  // namespace reg
}  // namespace v850
}  // namespace libasm

#endif  // __LIBASM_REG_V850_H__

// Local Variables:
// mode: c++
// c-basic-offset: 4
// tab-width: 4
// End:
// vim: set ft=cpp et ts=4 sw=4:
