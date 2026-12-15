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
namespace am29000 {

// clang-format off
// Bit 24 of a jump or call selects an absolute target from a PC-relative one.
constexpr FlowRow FLOW_AM29000[] = {
    FLOWD(0xA0000000, 0x01FFFFFF, F_JUMP,   T_ADDR, 1),  // JMP target
    FLOWD(0xA4000000, 0x01FFFFFF, F_BRANCH, T_ADDR, 1),  // JMPF RA, target
    FLOWD(0xAC000000, 0x01FFFFFF, F_BRANCH, T_ADDR, 1),  // JMPT RA, target
    FLOWD(0xB4000000, 0x01FFFFFF, F_BRANCH, T_ADDR, 1),  // JMPFDEC RA, target
    FLOWD(0xA8000000, 0x01FFFFFF, F_CALL,   T_ADDR, 1),  // CALL RA, target
    FLOWD(0xC0000000, 0x00FFFFFF, F_JUMP,   T_NONE, 1),  // JMPI RB
    FLOWD(0xC4000000, 0x00FFFFFF, F_BRANCH, T_NONE, 1),  // JMPFI RA, RB
    FLOWD(0xCC000000, 0x00FFFFFF, F_BRANCH, T_NONE, 1),  // JMPTI RA, RB
    FLOWD(0xC8000000, 0x00FFFFFF, F_CALL,   T_NONE, 1),  // CALLI RA, RB
    FLOW1(0x88000000, 0x00FFFFFF, F_RETURN, T_NONE),     // IRET
    FLOW1(0x8C000000, 0x00FFFFFF, F_RETURN, T_NONE),     // IRETINV
    FLOW1(0x70000000, 0x03FFFFFF, F_CALL,   T_NONE),     // ASEQ/ASNEQ VN, RA, RB
    FLOW1(0x50000000, 0x0FFFFFFF, F_CALL,   T_NONE),     // AScc VN, RA, RB
    FLOW1(0xD7000000, 0x00FFFFFF, F_CALL,   T_NONE),     // EMULATE VN, RA, RB
};

constexpr FlowTable TABLES[] = {
    {"AM29030", FLOW_ROWS(FLOW_AM29000), FLOW_NO_PREFIX, ".byte", ".word", 4,
            {RESET_AT(0x00000000)}, 4},
    {"AM29040", FLOW_ROWS(FLOW_AM29000), FLOW_NO_PREFIX, ".byte", ".word", 4,
            {RESET_AT(0x00000000)}, 4},
    {"AM29050", FLOW_ROWS(FLOW_AM29000), FLOW_NO_PREFIX, ".byte", ".word", 4,
            {RESET_AT(0x00000000)}, 4},
    {"AM29200", FLOW_ROWS(FLOW_AM29000), FLOW_NO_PREFIX, ".byte", ".word", 4,
            {RESET_AT(0x00000000)}, 4},
    {"AM29240", FLOW_ROWS(FLOW_AM29000), FLOW_NO_PREFIX, ".byte", ".word", 4,
            {RESET_AT(0x00000000)}, 4},
    {"AM29245", FLOW_ROWS(FLOW_AM29000), FLOW_NO_PREFIX, ".byte", ".word", 4,
            {RESET_AT(0x00000000)}, 4},
};
// clang-format on

const FlowTable *searchFlow(const char *cpu) {
    return searchFlowTable(TABLES, TABLES + sizeof(TABLES) / sizeof(TABLES[0]), cpu);
}

}  // namespace am29000
}  // namespace tracer
}  // namespace libasm

// Local Variables:
// mode: c++
// c-basic-offset: 4
// tab-width: 4
// End:
// vim: set ft=cpp et ts=4 sw=4:
