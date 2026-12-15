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
namespace z380 {

// clang-format off
constexpr FlowRow FLOW_Z380[] = {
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
    FLOW2(0xDD, 0x20, 0x18, 0x00, F_JUMP,   T_ADDR), // JR <rel16>, JR <rel24>
    FLOW2(0xDD, 0x20, 0x20, 0x18, F_BRANCH, T_ADDR), // JR cc,<rel16>, JR cc,<rel24>
    FLOW2(0xDD, 0x20, 0x10, 0x00, F_BRANCH, T_ADDR), // DJNZ <rel16>, DJNZ <rel24>
    FLOW2(0xDD, 0x20, 0xCD, 0x00, F_CALL,   T_ADDR), // CALR <rel16>, CALR <rel24>
    FLOW2(0xDD, 0x20, 0xC4, 0x38, F_CALL,   T_ADDR), // CALR cc,<rel16>, CALR cc,<rel24>
    FLOW2(0xED, 0x00, 0xCD, 0x00, F_CALL,   T_ADDR), // CALR e
    FLOW2(0xED, 0x00, 0xC4, 0x38, F_CALL,   T_ADDR), // CALR cc,e
    FLOW2(0xED, 0x00, 0x45, 0x00, F_RETURN, T_NONE), // RETN
    FLOW2(0xED, 0x00, 0x4D, 0x00, F_RETURN, T_NONE), // RETI
    FLOW2(0xED, 0x00, 0x55, 0x00, F_RETURN, T_NONE), // RETB
    FLOW3(0xDD, 0x20, 0xC0, 0x03, 0xC3, 0x00, F_JUMP,   T_ADDR), // DDIR; JP nn
    FLOW3(0xDD, 0x20, 0xC0, 0x03, 0xC2, 0x38, F_BRANCH, T_ADDR), // DDIR; JP cc,nn
    FLOW3(0xDD, 0x20, 0xC0, 0x03, 0xCD, 0x00, F_CALL,   T_ADDR), // DDIR; CALL nn
    FLOW3(0xDD, 0x20, 0xC0, 0x03, 0xC4, 0x38, F_CALL,   T_ADDR), // DDIR; CALL cc,nn
};

// SETC/RESC LW and SETC XM set the long word and extended modes.
constexpr FlowState STATE_Z380[] = {
    {2, {0xED, 0xF7}, {0, 0}, 0, 0, "lwordmode", "on",  "off", "lwordmode"},  // SETC LW
    {2, {0xED, 0xFF}, {0, 0}, 0, 0, "lwordmode", "off", "off", "lwordmode"},  // RESC LW
    {2, {0xFD, 0xF7}, {0, 0}, 0, 0, "extmode",   "on",  "off", "extmode"},  // SETC XM
};

constexpr FlowTable TABLES[] = {
    {"Z380", FLOW_ROWS(FLOW_Z380), FLOW_NO_PREFIX, "DB", "DW", 2,
            {RESET_AT(0x00000000)}, 1, ':', FLOW_ROWS(STATE_Z380)},
};
// clang-format on

const FlowTable *searchFlow(const char *cpu) {
    return searchFlowTable(TABLES, TABLES + sizeof(TABLES) / sizeof(TABLES[0]), cpu);
}

}  // namespace z380
}  // namespace tracer
}  // namespace libasm

// Local Variables:
// mode: c++
// c-basic-offset: 4
// tab-width: 4
// End:
// vim: set ft=cpp et ts=4 sw=4:
