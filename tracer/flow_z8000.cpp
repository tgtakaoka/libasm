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

#include "dis_flow.h"

namespace libasm {
namespace tracer {
namespace z8000 {

// clang-format off
// Condition code 0 is never (F) and 8 is always (T). Generic addressing
// in bits 15-14 and 7-4: 01 with register 0 is direct, else indexed; 00
// is indirect.
constexpr FlowRow FLOW_Z8000[] = {
    FLOW1(0xD000, 0x0FFF, F_CALL,   T_ADDR),  // CALR
    FLOW1(0xE800, 0x00FF, F_JUMP,   T_ADDR),  // JR
    FLOW1(0xE000, 0x00FF, F_NEXT,   T_NONE),  // JR F
    FLOW1(0xE000, 0x0FFF, F_BRANCH, T_ADDR),  // JR cc
    FLOW1(0xF000, 0x0FFF, F_BRANCH, T_ADDR),  // DBJNZ, DJNZ
    FLOW1(0x7B00, 0x0000, F_RETURN, T_NONE),  // IRET
    FLOW1(0x7F00, 0x00FF, F_CALL,   T_NONE),  // SC
    FLOW1(0x9E08, 0x0000, F_RETURN, T_NONE),  // RET
    FLOW1(0x9E00, 0x0000, F_NEXT,   T_NONE),  // RET F
    FLOW1(0x9E00, 0x000F, F_RETCC,  T_NONE),  // RET cc
    FLOW1(0x5E08, 0x0000, F_JUMP,   T_ADDR),  // JP addr
    FLOW1(0x5E00, 0x0000, F_NEXT,   T_NONE),  // JP F,addr
    FLOW1(0x5E00, 0x000F, F_BRANCH, T_ADDR),  // JP cc,addr
    FLOW1(0x1E08, 0x40F0, F_JUMP,   T_NONE),  // JP @Rn, JP addr(Rn)
    FLOW1(0x1E00, 0x40F0, F_NEXT,   T_NONE),  // JP F,@Rn, JP F,addr(Rn)
    FLOW1(0x1E00, 0x40FF, F_BRANCH, T_NONE),  // JP cc,@Rn, JP cc,addr(Rn)
    FLOW1(0x5F00, 0x0000, F_CALL,   T_ADDR),  // CALL addr
    FLOW1(0x1F00, 0x40F0, F_CALL,   T_NONE),  // CALL @Rn, CALL addr(Rn)
    FLOW1(0x3900, 0x40F0, F_JUMP,   T_NONE),  // LDPS
};

// The reset vector is FCW at 0002H, then PC, which has a segment on the Z8001
// even if that runs Z8002 code in nonsegmented mode.
constexpr FlowTable TABLES[] = {
    {"Z8001", FLOW_ROWS(FLOW_Z8000), FLOW_NO_PREFIX, "byte", "long", 4,
            {{RESET_SEGMENT, 0x0004, 4}}, 2},
    {"Z8002", FLOW_ROWS(FLOW_Z8000), FLOW_NO_PREFIX, "byte", "word", 2,
            {RESET_VIA(0x0004, 2), {RESET_SEGMENT, 0x0004, 4}}, 2},
};
// clang-format on

const FlowTable *searchFlow(const char *cpu) {
    return searchFlowTable(TABLES, TABLES + sizeof(TABLES) / sizeof(TABLES[0]), cpu);
}

}  // namespace z8000
}  // namespace tracer
}  // namespace libasm

// Local Variables:
// mode: c++
// c-basic-offset: 4
// tab-width: 4
// End:
// vim: set ft=cpp et ts=4 sw=4:
