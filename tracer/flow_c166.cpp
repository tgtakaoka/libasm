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
namespace c166 {

// clang-format off
// A condition code of 0 is cc_UC. JMPS/CALLS print their offset as a program
// address only in segment 0. TRAP takes its vector (number * 4) from the
// second byte, which T_OPCODE cannot read. SRST restarts at 0. PWRDN does
// nothing unless NMI is low, so it falls through.
constexpr FlowRow FLOW_C166[] = {
    FLOW1(0x0D, 0x00, F_JUMP,   T_ADDR),              // JMPR cc_UC
    FLOW1(0x0D, 0xF0, F_BRANCH, T_ADDR),              // JMPR cc
    FLOW2(0xEA, 0x00, 0x00, 0x07, F_JUMP, T_ADDR),    // JMPA cc_UC
    FLOW1(0xEA, 0x00, F_BRANCH, T_ADDR),              // JMPA cc
    FLOW2(0x9C, 0x00, 0x00, 0x0F, F_JUMP, T_NONE),    // JMPI cc_UC
    FLOW1(0x9C, 0x00, F_BRANCH, T_NONE),              // JMPI cc
    FLOW1(0xFA, 0x00, F_JUMP,   T_ADDR),              // JMPS
    FLOW1(0x8A, 0x30, F_BRANCH, T_ADDR),              // JB/JNB/JBC/JNBS
    FLOW1(0xBB, 0x00, F_CALL,   T_ADDR),              // CALLR
    FLOW1(0xCA, 0x00, F_CALL,   T_ADDR),              // CALLA
    FLOW1(0xAB, 0x00, F_CALL,   T_NONE),              // CALLI
    FLOW1(0xDA, 0x00, F_CALL,   T_ADDR),              // CALLS
    FLOW1(0xE2, 0x00, F_CALL,   T_ADDR),              // PCALL
    FLOW1(0x9B, 0x00, F_CALL,   T_NONE),              // TRAP
    FLOW1(0x8C, 0x00, F_CALL,   T_NONE),              // SBRK
    FLOW1(0xCB, 0x00, F_RETURN, T_NONE),              // RET
    FLOW1(0xDB, 0x00, F_RETURN, T_NONE),              // RETS
    FLOW1(0xEB, 0x00, F_RETURN, T_NONE),              // RETP
    FLOW1(0xFB, 0x00, F_RETURN, T_NONE),              // RETI
    FLOWOP(0xB7, 0x00, F_JUMP,  0, 0),                // SRST
};

// The XC16X starts in its internal program memory or in external memory.
constexpr FlowTable TABLES[] = {
    {"80C166", FLOW_ROWS(FLOW_C166), FLOW_NO_PREFIX, "DB", "DW", 2, {RESET_AT(0x0000)}, 2},
    {"80C167", FLOW_ROWS(FLOW_C166), FLOW_NO_PREFIX, "DB", "DW", 2, {RESET_AT(0x0000)}, 2},
    {"XC16X",  FLOW_ROWS(FLOW_C166), FLOW_NO_PREFIX, "DB", "DW", 2,
            {RESET_AT(0xC00000), RESET_AT(0x0000)}, 2},
};
// clang-format on

const FlowTable *searchFlow(const char *cpu) {
    return searchFlowTable(TABLES, TABLES + sizeof(TABLES) / sizeof(TABLES[0]), cpu);
}

}  // namespace c166
}  // namespace tracer
}  // namespace libasm

// Local Variables:
// mode: c++
// c-basic-offset: 4
// tab-width: 4
// End:
// vim: set ft=cpp et ts=4 sw=4:
