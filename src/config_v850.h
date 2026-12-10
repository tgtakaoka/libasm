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

#ifndef __LIBASM_CONFIG_V850_H__
#define __LIBASM_CONFIG_V850_H__

#include "config_base.h"

namespace libasm {
namespace v850 {

enum CpuType : uint8_t {
    V850,
};

// An instruction is one or two 16-bit halfwords stored little endian, so the
// listing shows halfwords.
struct Config
    : ConfigImpl<CpuType, ADDRESS_32BIT, ADDRESS_BYTE, OPCODE_16BIT, ENDIAN_LITTLE, 4, 7> {
    Config(const InsnTable<CpuType> &table) : ConfigImpl(table, V850) {}

    // The program counter holds the lower 24 bits of an instruction address,
    // and a carry out of the top bit is ignored.
    uint8_t pcWidth() const { return 24; }
};

}  // namespace v850
}  // namespace libasm

#endif  // __LIBASM_CONFIG_V850_H__

// Local Variables:
// mode: c++
// c-basic-offset: 4
// tab-width: 4
// End:
// vim: set ft=cpp et ts=4 sw=4:
