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
namespace h8500 {

// clang-format off
// Only special-format (no EA byte) and 0x11-prefixed instructions pass
// control; no EA byte is one of their opcodes.
constexpr FlowRow FLOW_H8500[] = {
    FLOW1(0x01, 0x00, F_BRANCH, T_ADDR),  // SCB/F Rn, d:8
    FLOW1(0x03, 0x00, F_CALL,   T_ADDR),  // PJSR @aa:24
    FLOW1(0x06, 0x01, F_BRANCH, T_ADDR),  // SCB/NE, SCB/EQ Rn, d:8
    FLOW1(0x08, 0x00, F_CALL,   T_NONE),  // TRAPA #vec
    FLOW1(0x09, 0x00, F_CALL,   T_NONE),  // TRAP/VS
    FLOW1(0x0A, 0x00, F_RETURN, T_NONE),  // RTE
    FLOW1(0x0E, 0x00, F_CALL,   T_ADDR),  // BSR d:8
    FLOW1(0x10, 0x00, F_JUMP,   T_ADDR),  // JMP @aa:16
    FLOW2(0x11, 0x00, 0xC0, 0x37, F_JUMP,   T_NONE),  // JMP/PJMP @Rn, JMP @(d,Rn)
    FLOW2(0x11, 0x00, 0xC8, 0x37, F_CALL,   T_NONE),  // JSR/PJSR @Rn, JSR @(d,Rn)
    FLOW2(0x11, 0x00, 0x14, 0x08, F_RETURN, T_NONE),  // PRTD #xx
    FLOW2(0x11, 0x00, 0x19, 0x00, F_RETURN, T_NONE),  // PRTS
    FLOW1(0x13, 0x00, F_JUMP,   T_ADDR),  // PJMP @aa:24
    FLOW1(0x14, 0x08, F_RETURN, T_NONE),  // RTD #xx
    FLOW1(0x18, 0x00, F_CALL,   T_ADDR),  // JSR @aa:16
    FLOW1(0x19, 0x00, F_RETURN, T_NONE),  // RTS
    FLOW1(0x1E, 0x00, F_CALL,   T_ADDR),  // BSR d:16
    FLOW1(0x20, 0x00, F_JUMP,   T_ADDR),  // BRA d:8
    FLOW1(0x21, 0x00, F_NEXT,   T_NONE),  // BRN d:8
    FLOW1(0x20, 0x0F, F_BRANCH, T_ADDR),  // Bcc d:8
    FLOW1(0x30, 0x00, F_JUMP,   T_ADDR),  // BRA d:16
    FLOW1(0x31, 0x00, F_NEXT,   T_NONE),  // BRN d:16
    FLOW1(0x30, 0x0F, F_BRANCH, T_ADDR),  // Bcc d:16
};

constexpr FlowTable TABLES[] = {
    {"H8/510", FLOW_ROWS(FLOW_H8500), FLOW_NO_PREFIX, ".data.b", ".data.w", 2,
            {RESET_VIA(0x0000, 0)}, 2},
    {"H8/520", FLOW_ROWS(FLOW_H8500), FLOW_NO_PREFIX, ".data.b", ".data.w", 2,
            {RESET_VIA(0x0000, 0)}, 2},
    {"H8/530", FLOW_ROWS(FLOW_H8500), FLOW_NO_PREFIX, ".data.b", ".data.w", 2,
            {RESET_VIA(0x0000, 0)}, 2},
};
// clang-format on

const FlowTable *searchFlow(const char *cpu) {
    return searchFlowTable(TABLES, TABLES + sizeof(TABLES) / sizeof(TABLES[0]), cpu);
}

}  // namespace h8500
}  // namespace tracer
}  // namespace libasm

// Local Variables:
// mode: c++
// c-basic-offset: 4
// tab-width: 4
// End:
// vim: set ft=cpp et ts=4 sw=4:
