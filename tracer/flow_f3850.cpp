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
namespace f3850 {

// clang-format off
constexpr FlowRow FLOW_F3850[] = {
    FLOW1(0x0C, 0x00, F_CALL,   T_NONE),  // PK
    FLOW1(0x0D, 0x00, F_JUMP,   T_NONE),  // LR P0,Q
    FLOW1(0x1C, 0x00, F_RETURN, T_NONE),  // POP
    FLOW1(0x28, 0x00, F_CALL,   T_ADDR),  // PI
    FLOW1(0x29, 0x00, F_JUMP,   T_ADDR),  // JMP
    FLOW1(0x80, 0x00, F_NEXT,   T_NONE),  // BT 0 (never)
    FLOW1(0x80, 0x07, F_BRANCH, T_ADDR),  // BT, BP, BC, BZ
    FLOW1(0x8F, 0x00, F_BRANCH, T_ADDR),  // BR7
    FLOW1(0x90, 0x00, F_JUMP,   T_ADDR),  // BR
    FLOW1(0x90, 0x0F, F_BRANCH, T_ADDR),  // BF, BM, BNC, BNZ, BNO
};

constexpr FlowTable TABLES[] = {
    {"3850", FLOW_ROWS(FLOW_F3850), FLOW_NO_PREFIX, "DC", "DA", 2, {RESET_AT(0x0000)}},
};
// clang-format on

const FlowTable *searchFlow(const char *cpu) {
    return searchFlowTable(TABLES, TABLES + sizeof(TABLES) / sizeof(TABLES[0]), cpu);
}

}  // namespace f3850
}  // namespace tracer
}  // namespace libasm

// Local Variables:
// mode: c++
// c-basic-offset: 4
// tab-width: 4
// End:
// vim: set ft=cpp et ts=4 sw=4:
