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
namespace ns32000 {

// clang-format off
constexpr FlowRow FLOW_NS32000[] = {
    FLOW1(0xEA, 0x00, F_JUMP,   T_ADDR),  // BR
    FLOW1(0x0A, 0xF0, F_BRANCH, T_ADDR),  // Bcond
    FLOW1(0x02, 0x00, F_CALL,   T_ADDR),  // BSR
    FLOW1(0x12, 0x00, F_RETURN, T_NONE),  // RET
    FLOW1(0x22, 0x00, F_CALL,   T_NONE),  // CXP
    FLOW1(0x32, 0x00, F_RETURN, T_NONE),  // RXP
    FLOW1(0x42, 0x00, F_RETURN, T_NONE),  // RETT
    FLOW1(0x52, 0x00, F_RETURN, T_NONE),  // RETI
    FLOW1(0xC2, 0x00, F_HALT,   T_NONE),  // DIA: branches to itself
    FLOW1(0xD2, 0x00, F_CALL,   T_NONE),  // FLAG
    FLOW1(0xE2, 0x00, F_CALL,   T_NONE),  // SVC
    FLOW1(0xF2, 0x00, F_CALL,   T_NONE),  // BPT
    FLOW2(0x7F, 0x00, 0xDA, 0x00, F_JUMP, T_ADDR),  // JUMP disp(PC)
    FLOW2(0x7F, 0x00, 0xAA, 0x00, F_JUMP, T_ADDR),  // JUMP @abs
    FLOW2(0x7F, 0x00, 0x02, 0xF8, F_JUMP, T_NONE),  // JUMP
    FLOW2(0x7F, 0x00, 0xDE, 0x00, F_CALL, T_ADDR),  // JSR disp(PC)
    FLOW2(0x7F, 0x00, 0xAE, 0x00, F_CALL, T_ADDR),  // JSR @abs
    FLOW2(0x7F, 0x00, 0x06, 0xF8, F_CALL, T_NONE),  // JSR
    FLOW2(0x7F, 0x00, 0x00, 0xF8, F_CALL, T_NONE),  // CXPD
    FLOW2(0x7C, 0x03, 0x07, 0xF8, F_JUMP, T_NONE),  // CASEi
    FLOW1(0x4C, 0x81, F_BRANCH, T_ADDR),  // ACBB/ACBW
    FLOW1(0x4F, 0x80, F_BRANCH, T_ADDR),  // ACBD
};

constexpr FlowTable TABLES[] = {
    {"32032", FLOW_ROWS(FLOW_NS32000), FLOW_NO_PREFIX, ".BYTE", ".DOUBLE", 4, {RESET_AT(0x000000)}},
};
// clang-format on

const FlowTable *searchFlow(const char *cpu) {
    return searchFlowTable(TABLES, TABLES + sizeof(TABLES) / sizeof(TABLES[0]), cpu);
}

}  // namespace ns32000
}  // namespace tracer
}  // namespace libasm

// Local Variables:
// mode: c++
// c-basic-offset: 4
// tab-width: 4
// End:
// vim: set ft=cpp et ts=4 sw=4:
