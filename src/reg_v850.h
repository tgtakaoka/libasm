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

#include "str_buffer.h"

namespace libasm {
namespace v850 {
namespace reg {

// r3 is the stack pointer (Figure 2-1).
static constexpr uint8_t REG_SP = 3;

StrBuffer &outRegName(StrBuffer &out, uint8_t regno);

// The name of system register |regid|, or nullptr when the number is reserved
// (Table 2-1).
const char *sysRegName_P(uint8_t regid);

// ECR can be read with STSR but not written with LDSR (Table 2-1).
static constexpr uint8_t SREG_ECR = 4;

// The condition code |cc| (Table 5-9).
StrBuffer &outCcName(StrBuffer &out, uint8_t cc);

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
