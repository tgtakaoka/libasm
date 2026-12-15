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
namespace mc68000 {

// clang-format off
constexpr FlowRow FLOW_MC68000[] = {
    FLOW1(0x6000, 0x00FF, F_JUMP,   T_ADDR),  // BRA
    FLOW1(0x6100, 0x00FF, F_CALL,   T_ADDR),  // BSR
    FLOW1(0x6000, 0x0FFF, F_BRANCH, T_ADDR),  // Bcc
    FLOW1(0x50C8, 0x0F07, F_BRANCH, T_ADDR),  // DBcc
    FLOW1(0x4EC0, 0x003F, F_JUMP,   T_ADDR),  // JMP
    FLOW1(0x4E80, 0x003F, F_CALL,   T_ADDR),  // JSR
    FLOW1(0x4E73, 0x0000, F_RETURN, T_NONE),  // RTE
    FLOW1(0x4E74, 0x0000, F_RETURN, T_NONE),  // RTD
    FLOW1(0x4E75, 0x0000, F_RETURN, T_NONE),  // RTS
    FLOW1(0x4E77, 0x0000, F_RETURN, T_NONE),  // RTR
    FLOW1(0x4E40, 0x000F, F_CALL,   T_NONE),  // TRAP #n
    FLOW1(0x4AFC, 0x0000, F_HALT,   T_NONE),  // ILLEGAL
    FLOW1(0x06C0, 0x000F, F_RETURN, T_NONE),  // RTM
    FLOW1(0x06C0, 0x003F, F_CALL,   T_ADDR),  // CALLM
    FLOW2(0xF280, 0x0000, 0x0000, 0x0000, F_NEXT, T_NONE),  // FNOP
    FLOW1(0xF28F, 0x0040, F_JUMP,   T_ADDR),  // FBT
    FLOW1(0xF29F, 0x0040, F_JUMP,   T_ADDR),  // FBST
    FLOW1(0xF280, 0x007F, F_BRANCH, T_ADDR),  // FBcc
    FLOW1(0xF248, 0x0007, F_BRANCH, T_ADDR),  // FDBcc
    FLOW1(0xF080, 0x007F, F_BRANCH, T_ADDR),  // PBcc
    FLOW1(0xF048, 0x0007, F_BRANCH, T_ADDR),  // PDBcc
};

// The reset vector is SSP, then PC.
constexpr FlowTable TABLES[] = {
    {"68000", FLOW_ROWS(FLOW_MC68000), FLOW_NO_PREFIX, "dc.b", "dc.l", 4,
            {RESET_VIA(0x000004, 4)}, 2},
    {"68010", FLOW_ROWS(FLOW_MC68000), FLOW_NO_PREFIX, "dc.b", "dc.l", 4,
            {RESET_VIA(0x000004, 4)}, 2},
    {"68020", FLOW_ROWS(FLOW_MC68000), FLOW_NO_PREFIX, "dc.b", "dc.l", 4,
            {RESET_VIA(0x000004, 4)}, 2},
    {"68030", FLOW_ROWS(FLOW_MC68000), FLOW_NO_PREFIX, "dc.b", "dc.l", 4,
            {RESET_VIA(0x000004, 4)}, 2},
    {"68040", FLOW_ROWS(FLOW_MC68000), FLOW_NO_PREFIX, "dc.b", "dc.l", 4,
            {RESET_VIA(0x000004, 4)}, 2},
};
// clang-format on

const FlowTable *searchFlow(const char *cpu) {
    return searchFlowTable(TABLES, TABLES + sizeof(TABLES) / sizeof(TABLES[0]), cpu);
}

}  // namespace mc68000
}  // namespace tracer
}  // namespace libasm

// Local Variables:
// mode: c++
// c-basic-offset: 4
// tab-width: 4
// End:
// vim: set ft=cpp et ts=4 sw=4:
