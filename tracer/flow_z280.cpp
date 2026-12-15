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
namespace z280 {

// clang-format off
constexpr FlowRow FLOW_Z280[] = {
    FLOW1(0xC3, 0x00, F_JUMP,   T_ADDR),             // JP nn
    FLOW1(0xC2, 0x38, F_BRANCH, T_ADDR),             // JP cc,nn
    FLOW1(0xCD, 0x00, F_CALL,   T_ADDR),             // CALL nn
    FLOW1(0xC4, 0x38, F_CALL,   T_ADDR),             // CALL cc,nn
    FLOW1(0x18, 0x00, F_JUMP,   T_ADDR),             // JR e
    FLOW1(0x20, 0x18, F_BRANCH, T_ADDR),             // JR cc,e
    FLOW1(0x10, 0x00, F_BRANCH, T_ADDR),             // DJNZ e
    FLOWOP(0xC7, 0x38, F_CALL,  1, 0),               // RST n
    FLOW1(0xC9, 0x00, F_RETURN, T_NONE),             // RET
    FLOW1(0xC0, 0x38, F_RETCC,  T_NONE),             // RET cc
    FLOW1(0xE9, 0x00, F_JUMP,   T_NONE),             // JP (HL)
    FLOW1(0x76, 0x00, F_HALT,   T_NONE),             // HALT
    FLOW2(0xDD, 0x20, 0xE9, 0x00, F_JUMP,   T_NONE), // JP (IX), JP (IY)
    FLOW2(0xED, 0x00, 0x45, 0x00, F_RETURN, T_NONE), // RETN
    FLOW2(0xED, 0x00, 0x4D, 0x00, F_RETURN, T_NONE), // RETI
    FLOW2(0xED, 0x00, 0x55, 0x00, F_RETURN, T_NONE), // RETIL
    FLOW2(0xED, 0x00, 0x71, 0x00, F_CALL,   T_NONE), // SC nn
    FLOW2(0xDD, 0x00, 0x20, 0x00, F_BRANCH, T_ADDR), // JAR e
    FLOW2(0xDD, 0x00, 0x28, 0x00, F_BRANCH, T_ADDR), // JAF e
    FLOW2(0xDD, 0x00, 0xC2, 0x38, F_BRANCH, T_NONE), // JP cc,(HL)
    FLOW2(0xDD, 0x00, 0xCD, 0x00, F_CALL,   T_NONE), // CALL (HL)
    FLOW2(0xDD, 0x00, 0xC4, 0x38, F_CALL,   T_NONE), // CALL cc,(HL)
    FLOW2(0xFD, 0x00, 0xC3, 0x00, F_JUMP,   T_ADDR), // JP <rel16>
    FLOW2(0xFD, 0x00, 0xC2, 0x38, F_BRANCH, T_ADDR), // JP cc,<rel16>
    FLOW2(0xFD, 0x00, 0xCD, 0x00, F_CALL,   T_ADDR), // CALL <rel16>
    FLOW2(0xFD, 0x00, 0xC4, 0x38, F_CALL,   T_ADDR), // CALL cc,<rel16>
};

constexpr FlowTable TABLES[] = {
    {"Z280", FLOW_ROWS(FLOW_Z280), FLOW_NO_PREFIX, "DB", "DW", 2, {RESET_AT(0x000000)}},
};
// clang-format on

const FlowTable *searchFlow(const char *cpu) {
    return searchFlowTable(TABLES, TABLES + sizeof(TABLES) / sizeof(TABLES[0]), cpu);
}

}  // namespace z280
}  // namespace tracer
}  // namespace libasm

// Local Variables:
// mode: c++
// c-basic-offset: 4
// tab-width: 4
// End:
// vim: set ft=cpp et ts=4 sw=4:
