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
namespace superh {

// clang-format off
constexpr FlowRow FLOW_SUPERH[] = {
    FLOWD(0x000B, 0x0000, F_RETURN, T_NONE, 1),  // RTS
    FLOWD(0x002B, 0x0000, F_RETURN, T_NONE, 1),  // RTE
    FLOWD(0x0003, 0x0F00, F_CALL,   T_NONE, 1),  // BSRF Rm
    FLOWD(0x0023, 0x0F00, F_JUMP,   T_NONE, 1),  // BRAF Rm
    FLOW1(0x006B, 0x0000, F_RETURN, T_NONE),     // RTS/N
    FLOW1(0x007B, 0x0F00, F_RETURN, T_NONE),     // RTV/N Rm
    FLOWD(0x400B, 0x0F00, F_CALL,   T_NONE, 1),  // JSR @Rm
    FLOWD(0x402B, 0x0F00, F_JUMP,   T_NONE, 1),  // JMP @Rm
    FLOW1(0x404B, 0x0F00, F_CALL,   T_NONE),     // JSR/N @Rm
    FLOW1(0x8900, 0x00FF, F_BRANCH, T_ADDR),     // BT label
    FLOW1(0x8B00, 0x00FF, F_BRANCH, T_ADDR),     // BF label
    FLOWD(0x8D00, 0x00FF, F_BRANCH, T_ADDR, 1),  // BT/S label
    FLOWD(0x8F00, 0x00FF, F_BRANCH, T_ADDR, 1),  // BF/S label
    FLOWD(0xA000, 0x0FFF, F_JUMP,   T_ADDR, 1),  // BRA label
    FLOWD(0xB000, 0x0FFF, F_CALL,   T_ADDR, 1),  // BSR label
    FLOW1(0xC300, 0x00FF, F_CALL,   T_NONE),     // TRAPA #imm
};

constexpr FlowTable TABLES[] = {
    {"SH-1",   FLOW_ROWS(FLOW_SUPERH), FLOW_NO_PREFIX, ".data.b", ".data.l", 4,
            {RESET_VIA(0x00000000, 4)}, 4},
    {"SH-2",   FLOW_ROWS(FLOW_SUPERH), FLOW_NO_PREFIX, ".data.b", ".data.l", 4,
            {RESET_VIA(0x00000000, 4)}, 4},
    {"SH-DSP", FLOW_ROWS(FLOW_SUPERH), FLOW_NO_PREFIX, ".data.b", ".data.l", 4,
            {RESET_VIA(0x00000000, 4)}, 4},
    {"SH-2E",  FLOW_ROWS(FLOW_SUPERH), FLOW_NO_PREFIX, ".data.b", ".data.l", 4,
            {RESET_VIA(0x00000000, 4)}, 4},
    {"SH-2A",  FLOW_ROWS(FLOW_SUPERH), FLOW_NO_PREFIX, ".data.b", ".data.l", 4,
            {RESET_VIA(0x00000000, 4)}, 4},
};
// clang-format on

const FlowTable *searchFlow(const char *cpu) {
    return searchFlowTable(TABLES, TABLES + sizeof(TABLES) / sizeof(TABLES[0]), cpu);
}

}  // namespace superh
}  // namespace tracer
}  // namespace libasm

// Local Variables:
// mode: c++
// c-basic-offset: 4
// tab-width: 4
// End:
// vim: set ft=cpp et ts=4 sw=4:
