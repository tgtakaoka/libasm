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
namespace i8051 {

// clang-format off
constexpr FlowRow FLOW_I8051[] = {
    FLOW1(0x01, 0xE0, F_JUMP,   T_ADDR),  // AJMP
    FLOW1(0x11, 0xE0, F_CALL,   T_ADDR),  // ACALL
    FLOW1(0x02, 0x00, F_JUMP,   T_ADDR),  // LJMP
    FLOW1(0x12, 0x00, F_CALL,   T_ADDR),  // LCALL
    FLOW1(0x80, 0x00, F_JUMP,   T_ADDR),  // SJMP
    FLOW1(0x73, 0x00, F_JUMP,   T_NONE),  // JMP @A+DPTR
    FLOW1(0x22, 0x00, F_RETURN, T_NONE),  // RET
    FLOW1(0x32, 0x00, F_RETURN, T_NONE),  // RETI
    FLOW1(0x10, 0x00, F_BRANCH, T_ADDR),  // JBC
    FLOW1(0x20, 0x00, F_BRANCH, T_ADDR),  // JB
    FLOW1(0x30, 0x00, F_BRANCH, T_ADDR),  // JNB
    FLOW1(0x40, 0x00, F_BRANCH, T_ADDR),  // JC
    FLOW1(0x50, 0x00, F_BRANCH, T_ADDR),  // JNC
    FLOW1(0x60, 0x00, F_BRANCH, T_ADDR),  // JZ
    FLOW1(0x70, 0x00, F_BRANCH, T_ADDR),  // JNZ
    FLOW1(0xB4, 0x03, F_BRANCH, T_ADDR),  // CJNE A/@Ri
    FLOW1(0xB8, 0x07, F_BRANCH, T_ADDR),  // CJNE Rn
    FLOW1(0xD5, 0x00, F_BRANCH, T_ADDR),  // DJNZ direct
    FLOW1(0xD8, 0x07, F_BRANCH, T_ADDR),  // DJNZ Rn
};

constexpr FlowTable TABLES[] = {
    {"8051", FLOW_ROWS(FLOW_I8051), FLOW_NO_PREFIX, "DB", "DW", 2, {RESET_AT(0x0000)}},
};
// clang-format on

const FlowTable *searchFlow(const char *cpu) {
    return searchFlowTable(TABLES, TABLES + sizeof(TABLES) / sizeof(TABLES[0]), cpu);
}

}  // namespace i8051
}  // namespace tracer
}  // namespace libasm

// Local Variables:
// mode: c++
// c-basic-offset: 4
// tab-width: 4
// End:
// vim: set ft=cpp et ts=4 sw=4:
