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
namespace h8300 {

// clang-format off
constexpr FlowRow FLOW_H8300[] = {
    FLOW1(0x4000, 0x00FF, F_JUMP,   T_ADDR),     // BRA d:8
    FLOW1(0x4100, 0x00FF, F_NEXT,   T_NONE),     // BRN d:8
    FLOW1(0x4000, 0x0FFF, F_BRANCH, T_ADDR),     // Bcc d:8
    FLOW1(0x5500, 0x00FF, F_CALL,   T_ADDR),     // BSR d:8
    FLOW1(0x5470, 0x0000, F_RETURN, T_NONE),     // RTS
    FLOW1(0x5670, 0x0000, F_RETURN, T_NONE),     // RTE
    FLOW1(0x5900, 0x0070, F_JUMP,   T_NONE),     // JMP @Rn
    FLOW1(0x5A00, 0x0000, F_JUMP,   T_ADDR),     // JMP @aa:16
    FLOW1(0x5B00, 0x00FF, F_JUMP,   T_POINTER),  // JMP @@aa:8
    FLOW1(0x5D00, 0x0070, F_CALL,   T_NONE),     // JSR @Rn
    FLOW1(0x5E00, 0x0000, F_CALL,   T_ADDR),     // JSR @aa:16
    FLOW1(0x5F00, 0x00FF, F_CALL,   T_POINTER),  // JSR @@aa:8
};

// @@aa:8 reads a 16-bit pointer in normal mode and a 32-bit one in advanced
// mode, which a table cannot tell apart.
constexpr FlowRow FLOW_H8300H[] = {
    FLOW1(0x4000, 0x00FF, F_JUMP,   T_ADDR),  // BRA d:8
    FLOW1(0x4100, 0x00FF, F_NEXT,   T_NONE),  // BRN d:8
    FLOW1(0x4000, 0x0FFF, F_BRANCH, T_ADDR),  // Bcc d:8
    FLOW1(0x5800, 0x0000, F_JUMP,   T_ADDR),  // BRA d:16
    FLOW1(0x5810, 0x0000, F_NEXT,   T_NONE),  // BRN d:16
    FLOW1(0x5800, 0x00F0, F_BRANCH, T_ADDR),  // Bcc d:16
    FLOW1(0x5500, 0x00FF, F_CALL,   T_ADDR),  // BSR d:8
    FLOW1(0x5C00, 0x0000, F_CALL,   T_ADDR),  // BSR d:16
    FLOW1(0x5470, 0x0000, F_RETURN, T_NONE),  // RTS
    FLOW1(0x5670, 0x0000, F_RETURN, T_NONE),  // RTE
    FLOW1(0x5700, 0x0030, F_CALL,   T_NONE),  // TRAPA #vec
    FLOW1(0x5900, 0x0070, F_JUMP,   T_NONE),  // JMP @ERn
    FLOW1(0x5A00, 0x00FF, F_JUMP,   T_ADDR),  // JMP @aa:24
    FLOW1(0x5B00, 0x00FF, F_JUMP,   T_NONE),  // JMP @@aa:8
    FLOW1(0x5D00, 0x0070, F_CALL,   T_NONE),  // JSR @ERn
    FLOW1(0x5E00, 0x00FF, F_CALL,   T_ADDR),  // JSR @aa:24
    FLOW1(0x5F00, 0x00FF, F_CALL,   T_NONE),  // JSR @@aa:8
};

constexpr FlowTable TABLES[] = {
    {"H8/300",   FLOW_ROWS(FLOW_H8300),  FLOW_NO_PREFIX, ".data.b", ".data.w", 2,
            {RESET_VIA(0x0000, 2)}, 2},
    {"H8/300H",  FLOW_ROWS(FLOW_H8300H), FLOW_NO_PREFIX, ".data.b", ".data.w", 2,
            {RESET_VIA(0x0000, 0)}, 2},
    {"H8S/2000", FLOW_ROWS(FLOW_H8300H), FLOW_NO_PREFIX, ".data.b", ".data.w", 2,
            {RESET_VIA(0x0000, 0)}, 2},
    {"H8S/2600", FLOW_ROWS(FLOW_H8300H), FLOW_NO_PREFIX, ".data.b", ".data.w", 2,
            {RESET_VIA(0x0000, 0)}, 2},
};
// clang-format on

const FlowTable *searchFlow(const char *cpu) {
    return searchFlowTable(TABLES, TABLES + sizeof(TABLES) / sizeof(TABLES[0]), cpu);
}

}  // namespace h8300
}  // namespace tracer
}  // namespace libasm

// Local Variables:
// mode: c++
// c-basic-offset: 4
// tab-width: 4
// End:
// vim: set ft=cpp et ts=4 sw=4:
