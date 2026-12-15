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
namespace ins8060 {

// clang-format off
// A jump through P1-P3 goes to an unknown pointer. XPPC both calls and
// returns; it is taken as a call so that the path goes on after it. XPAL PC
// and XPAH PC jump to a computed address.
constexpr FlowRow FLOW_INS8060[] = {
    FLOW1(0x90, 0x00, F_JUMP,   T_ADDR),  // JMP disp(PC)
    FLOW1(0x90, 0x03, F_JUMP,   T_NONE),  // JMP disp(Pn)
    FLOW1(0x94, 0x00, F_BRANCH, T_ADDR),  // JP disp(PC)
    FLOW1(0x94, 0x03, F_BRANCH, T_NONE),  // JP disp(Pn)
    FLOW1(0x98, 0x00, F_BRANCH, T_ADDR),  // JZ disp(PC)
    FLOW1(0x98, 0x03, F_BRANCH, T_NONE),  // JZ disp(Pn)
    FLOW1(0x9C, 0x00, F_BRANCH, T_ADDR),  // JNZ disp(PC)
    FLOW1(0x9C, 0x03, F_BRANCH, T_NONE),  // JNZ disp(Pn)
    FLOW1(0x3D, 0x00, F_CALL,   T_NONE),  // XPPC P1
    FLOW1(0x3E, 0x01, F_CALL,   T_NONE),  // XPPC P2/P3
    FLOW1(0x30, 0x00, F_JUMP,   T_NONE),  // XPAL PC
    FLOW1(0x34, 0x00, F_JUMP,   T_NONE),  // XPAH PC
};

constexpr FlowTable TABLES[] = {
    {"SC/MP", FLOW_ROWS(FLOW_INS8060), FLOW_NO_PREFIX, ".BYTE", ".DBYTE", 2, {RESET_AT(0x0001)}},
};
// clang-format on

const FlowTable *searchFlow(const char *cpu) {
    return searchFlowTable(TABLES, TABLES + sizeof(TABLES) / sizeof(TABLES[0]), cpu);
}

}  // namespace ins8060
}  // namespace tracer
}  // namespace libasm

// Local Variables:
// mode: c++
// c-basic-offset: 4
// tab-width: 4
// End:
// vim: set ft=cpp et ts=4 sw=4:
