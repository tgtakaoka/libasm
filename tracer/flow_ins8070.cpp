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
namespace ins8070 {

// clang-format off
// CALL n takes its target from the vector at 0020H+2n, which holds the target
// minus one, as the PC increments before each fetch. A branch
// through P2/P3 goes to an unknown pointer. SSM skips the next two bytes when
// it finds a match. XCH EA,PC both calls and returns like SC/MP XPPC; it is
// taken as a call.
constexpr FlowRow FLOW_INS8070[] = {
    FLOW1(0x24, 0x00, F_JUMP,   T_ADDR),  // JMP addr
    FLOW1(0x20, 0x00, F_CALL,   T_ADDR),  // JSR addr
    FLOWOPVEC(0x10, 0x0F, F_CALL, 2, 0x20),  // CALL n: vector at 0x20+2n
    FLOW1(0x5C, 0x00, F_RETURN, T_NONE),  // RET
    FLOW1(0x44, 0x00, F_JUMP,   T_NONE),  // LD PC,EA
    FLOW1(0x4C, 0x00, F_CALL,   T_NONE),  // XCH EA,PC
    FLOW1(0x74, 0x00, F_JUMP,   T_ADDR),  // BRA disp,PC
    FLOW1(0x76, 0x01, F_JUMP,   T_NONE),  // BRA disp,Pn
    FLOW1(0x64, 0x00, F_BRANCH, T_ADDR),  // BP disp,PC
    FLOW1(0x66, 0x01, F_BRANCH, T_NONE),  // BP disp,Pn
    FLOW1(0x6C, 0x00, F_BRANCH, T_ADDR),  // BZ disp,PC
    FLOW1(0x6E, 0x01, F_BRANCH, T_NONE),  // BZ disp,Pn
    FLOW1(0x7C, 0x00, F_BRANCH, T_ADDR),  // BNZ disp,PC
    FLOW1(0x7E, 0x01, F_BRANCH, T_NONE),  // BNZ disp,Pn
    FLOW1(0x2D, 0x00, F_BRANCH, T_ADDR),  // BND
    FLOWSKIP(0x2E, 0x01, F_BRANCH, 2),    // SSM
};

constexpr FlowTable TABLES[] = {
    {"8070", FLOW_ROWS(FLOW_INS8070), FLOW_NO_PREFIX, ".BYTE", ".DBYTE", 2,
            {RESET_AT(0x0001)}, 1, ':', nullptr, nullptr, 1},
};
// clang-format on

const FlowTable *searchFlow(const char *cpu) {
    return searchFlowTable(TABLES, TABLES + sizeof(TABLES) / sizeof(TABLES[0]), cpu);
}

}  // namespace ins8070
}  // namespace tracer
}  // namespace libasm

// Local Variables:
// mode: c++
// c-basic-offset: 4
// tab-width: 4
// End:
// vim: set ft=cpp et ts=4 sw=4:
