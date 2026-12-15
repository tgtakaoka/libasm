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
namespace i8048 {

// clang-format off
// JMP and CALL print an 11-bit address; the A11 bit comes from the memory
// bank flag (SEL MB0/MB1), which the disassembler does not track.
constexpr FlowRow FLOW_I8048[] = {
    FLOW1(0x04, 0xE0, F_JUMP,   T_ADDR),  // JMP
    FLOW1(0x14, 0xE0, F_CALL,   T_ADDR),  // CALL
    FLOW1(0xB3, 0x00, F_JUMP,   T_NONE),  // JMPP @A
    FLOW1(0x83, 0x00, F_RETURN, T_NONE),  // RET
    FLOW1(0x93, 0x00, F_RETURN, T_NONE),  // RETR
    FLOW1(0xE8, 0x07, F_BRANCH, T_ADDR),  // DJNZ Rn
    FLOW1(0x12, 0xE0, F_BRANCH, T_ADDR),  // JBb
    FLOW1(0x16, 0x00, F_BRANCH, T_ADDR),  // JTF
    FLOW1(0x26, 0x00, F_BRANCH, T_ADDR),  // JNT0
    FLOW1(0x36, 0x00, F_BRANCH, T_ADDR),  // JT0
    FLOW1(0x46, 0x00, F_BRANCH, T_ADDR),  // JNT1
    FLOW1(0x56, 0x00, F_BRANCH, T_ADDR),  // JT1
    FLOW1(0x76, 0x00, F_BRANCH, T_ADDR),  // JF1
    FLOW1(0x86, 0x00, F_BRANCH, T_ADDR),  // JNI
    FLOW1(0x96, 0x00, F_BRANCH, T_ADDR),  // JNZ
    FLOW1(0xB6, 0x00, F_BRANCH, T_ADDR),  // JF0
    FLOW1(0xC6, 0x00, F_BRANCH, T_ADDR),  // JZ
    FLOW1(0xE6, 0x00, F_BRANCH, T_ADDR),  // JNC
    FLOW1(0xF6, 0x00, F_BRANCH, T_ADDR),  // JC
};

constexpr FlowRow FLOW_MSM80C39[] = {
    FLOW1(0x04, 0xE0, F_JUMP,   T_ADDR),  // JMP
    FLOW1(0x14, 0xE0, F_CALL,   T_ADDR),  // CALL
    FLOW1(0xB3, 0x00, F_JUMP,   T_NONE),  // JMPP @A
    FLOW1(0x83, 0x00, F_RETURN, T_NONE),  // RET
    FLOW1(0x93, 0x00, F_RETURN, T_NONE),  // RETR
    FLOW1(0xE8, 0x07, F_BRANCH, T_ADDR),  // DJNZ Rn
    FLOW1(0xE0, 0x01, F_BRANCH, T_ADDR),  // DJNZ @Rn
    FLOW1(0x12, 0xE0, F_BRANCH, T_ADDR),  // JBb
    FLOW1(0x16, 0x00, F_BRANCH, T_ADDR),  // JTF
    FLOW1(0x26, 0x00, F_BRANCH, T_ADDR),  // JNT0
    FLOW1(0x36, 0x00, F_BRANCH, T_ADDR),  // JT0
    FLOW1(0x46, 0x00, F_BRANCH, T_ADDR),  // JNT1
    FLOW1(0x56, 0x00, F_BRANCH, T_ADDR),  // JT1
    FLOW1(0x76, 0x00, F_BRANCH, T_ADDR),  // JF1
    FLOW1(0x86, 0x00, F_BRANCH, T_ADDR),  // JNI
    FLOW1(0x96, 0x00, F_BRANCH, T_ADDR),  // JNZ
    FLOW1(0xB6, 0x00, F_BRANCH, T_ADDR),  // JF0
    FLOW1(0xC6, 0x00, F_BRANCH, T_ADDR),  // JZ
    FLOW1(0xE6, 0x00, F_BRANCH, T_ADDR),  // JNC
    FLOW1(0xF6, 0x00, F_BRANCH, T_ADDR),  // JC
};

constexpr FlowTable TABLES[] = {
    {"8039",     FLOW_ROWS(FLOW_I8048),    FLOW_NO_PREFIX, "DB", "DW", 2, {RESET_AT(0x000)}},
    {"8048",     FLOW_ROWS(FLOW_I8048),    FLOW_NO_PREFIX, "DB", "DW", 2, {RESET_AT(0x000)}},
    {"80C39",    FLOW_ROWS(FLOW_I8048),    FLOW_NO_PREFIX, "DB", "DW", 2, {RESET_AT(0x000)}},
    {"80C48",    FLOW_ROWS(FLOW_I8048),    FLOW_NO_PREFIX, "DB", "DW", 2, {RESET_AT(0x000)}},
    {"MSM80C39", FLOW_ROWS(FLOW_MSM80C39), FLOW_NO_PREFIX, "DB", "DW", 2, {RESET_AT(0x000)}},
    {"MSM80C48", FLOW_ROWS(FLOW_MSM80C39), FLOW_NO_PREFIX, "DB", "DW", 2, {RESET_AT(0x000)}},
};
// clang-format on

const FlowTable *searchFlow(const char *cpu) {
    return searchFlowTable(TABLES, TABLES + sizeof(TABLES) / sizeof(TABLES[0]), cpu);
}

}  // namespace i8048
}  // namespace tracer
}  // namespace libasm

// Local Variables:
// mode: c++
// c-basic-offset: 4
// tab-width: 4
// End:
// vim: set ft=cpp et ts=4 sw=4:
