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
namespace i8080 {

// clang-format off
constexpr FlowRow FLOW_I8080[] = {
    FLOW1(0xC3, 0x00, F_JUMP,   T_ADDR),       // JMP
    FLOW1(0xC2, 0x38, F_BRANCH, T_ADDR),       // Jcc
    FLOW1(0xCD, 0x00, F_CALL,   T_ADDR),       // CALL
    FLOW1(0xC4, 0x38, F_CALL,   T_ADDR),       // Ccc
    FLOWOP(0xC7, 0x38, F_CALL,  1, 0),         // RST n
    FLOW1(0xC9, 0x00, F_RETURN, T_NONE),       // RET
    FLOW1(0xC0, 0x38, F_RETCC,  T_NONE),       // Rcc
    FLOW1(0xE9, 0x00, F_JUMP,   T_NONE),       // PCHL
    FLOW1(0x76, 0x00, F_HALT,   T_NONE),       // HLT
};

constexpr FlowRow FLOW_V30EMU[] = {
    FLOW1(0xC3, 0x00, F_JUMP,   T_ADDR),       // JMP
    FLOW1(0xC2, 0x38, F_BRANCH, T_ADDR),       // Jcc
    FLOW1(0xCD, 0x00, F_CALL,   T_ADDR),       // CALL
    FLOW1(0xC4, 0x38, F_CALL,   T_ADDR),       // Ccc
    FLOWOP(0xC7, 0x38, F_CALL,  1, 0),         // RST n
    FLOW1(0xC9, 0x00, F_RETURN, T_NONE),       // RET
    FLOW1(0xC0, 0x38, F_RETCC,  T_NONE),       // Rcc
    FLOW1(0xE9, 0x00, F_JUMP,   T_NONE),       // PCHL
    FLOW1(0x76, 0x00, F_HALT,   T_NONE),       // HLT
    FLOW2(0xED, 0x00, 0xFD, 0x00, F_RETURN, T_NONE),  // RETEM
    FLOW2(0xED, 0x00, 0xED, 0x00, F_CALL,   T_NONE),  // CALLN n
};

constexpr FlowTable TABLES[] = {
    {"8080",   FLOW_ROWS(FLOW_I8080),  FLOW_NO_PREFIX, "DB", "DW", 2, {RESET_AT(0x0000)}},
    {"8085",   FLOW_ROWS(FLOW_I8080),  FLOW_NO_PREFIX, "DB", "DW", 2, {RESET_AT(0x0000)}},
    {"V30EMU", FLOW_ROWS(FLOW_V30EMU), FLOW_NO_PREFIX, "DB", "DW", 2, {}},
};
// clang-format on

const FlowTable *searchFlow(const char *cpu) {
    return searchFlowTable(TABLES, TABLES + sizeof(TABLES) / sizeof(TABLES[0]), cpu);
}

}  // namespace i8080
}  // namespace tracer
}  // namespace libasm

// Local Variables:
// mode: c++
// c-basic-offset: 4
// tab-width: 4
// End:
// vim: set ft=cpp et ts=4 sw=4:
