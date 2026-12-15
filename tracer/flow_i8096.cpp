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
namespace i8096 {

// clang-format off
// The FE prefix only selects signed MUL/DIV, so no flow row needs it. SKIP
// is a two-byte no-op. RST restarts at 2080H; TRAP takes its vector from 2010H.
constexpr FlowRow FLOW_I8096[] = {
    FLOW1(0xD0, 0x0F, F_BRANCH, T_ADDR),    // Jcc
    FLOW1(0x30, 0x0F, F_BRANCH, T_ADDR),    // JBC/JBS
    FLOW1(0xE0, 0x01, F_BRANCH, T_ADDR),    // DJNZ/DJNZW
    FLOW1(0x20, 0x07, F_JUMP,   T_ADDR),    // SJMP
    FLOW1(0xE7, 0x00, F_JUMP,   T_ADDR),    // LJMP
    FLOW1(0x28, 0x07, F_CALL,   T_ADDR),    // SCALL
    FLOW1(0xEF, 0x00, F_CALL,   T_ADDR),    // LCALL
    FLOW1(0xE3, 0x00, F_JUMP,   T_NONE),    // BR [Wn]
    FLOW1(0xE2, 0x00, F_JUMP,   T_NONE),    // TIJMP
    FLOW1(0xF0, 0x00, F_RETURN, T_NONE),    // RET
    FLOWVEC(0xF7, 0x00, F_CALL, 0x2010),    // TRAP
    FLOWOP(0xFF, 0x00, F_JUMP,  0, 0x2080), // RST
};

// The 1-Mbyte parts start at FF2080H and take the TRAP vector from FF2010H.
constexpr FlowRow FLOW_I80196N[] = {
    FLOW1(0xD0, 0x0F, F_BRANCH, T_ADDR),    // Jcc
    FLOW1(0x30, 0x0F, F_BRANCH, T_ADDR),    // JBC/JBS
    FLOW1(0xE0, 0x01, F_BRANCH, T_ADDR),    // DJNZ/DJNZW
    FLOW1(0x20, 0x07, F_JUMP,   T_ADDR),    // SJMP
    FLOW1(0xE7, 0x00, F_JUMP,   T_ADDR),    // LJMP
    FLOW1(0xE6, 0x00, F_JUMP,   T_ADDR),    // EJMP
    FLOW1(0x28, 0x07, F_CALL,   T_ADDR),    // SCALL
    FLOW1(0xEF, 0x00, F_CALL,   T_ADDR),    // LCALL
    FLOW1(0xF1, 0x00, F_CALL,   T_ADDR),    // ECALL
    FLOW1(0xE3, 0x00, F_JUMP,   T_NONE),    // BR [Wn]/EBR [Ln]
    FLOW1(0xE2, 0x00, F_JUMP,   T_NONE),    // TIJMP
    FLOW1(0xF0, 0x00, F_RETURN, T_NONE),    // RET
    FLOW1(0xE5, 0x00, F_RETURN, T_NONE),    // RETI
    FLOW1(0xF7, 0x00, F_CALL,   T_NONE),    // TRAP
    FLOWOP(0xFF, 0x00, F_JUMP,  0, 0xFF2080), // RST
};

// The 24-bit parts start at FF2080H; a 64-Kbyte image may have that at 2080H.
constexpr FlowTable TABLES[] = {
    {"8096",    FLOW_ROWS(FLOW_I8096),    FLOW_NO_PREFIX, "DCB", "DCW", 2, {RESET_AT(0x2080)}, 2},
    {"80196KB", FLOW_ROWS(FLOW_I8096),    FLOW_NO_PREFIX, "DCB", "DCW", 2, {RESET_AT(0x2080)}, 2},
    {"80196",   FLOW_ROWS(FLOW_I8096),    FLOW_NO_PREFIX, "DCB", "DCW", 2, {RESET_AT(0x2080)}, 2},
    {"80196N",  FLOW_ROWS(FLOW_I80196N),  FLOW_NO_PREFIX, "DCB", "DCW", 2,
            {RESET_AT(0xFF2080), RESET_AT(0x2080)}, 2},
    {"80296",   FLOW_ROWS(FLOW_I80196N),  FLOW_NO_PREFIX, "DCB", "DCW", 2,
            {RESET_AT(0xFF2080), RESET_AT(0x2080)}, 2},
};
// clang-format on

const FlowTable *searchFlow(const char *cpu) {
    return searchFlowTable(TABLES, TABLES + sizeof(TABLES) / sizeof(TABLES[0]), cpu);
}

}  // namespace i8096
}  // namespace tracer
}  // namespace libasm

// Local Variables:
// mode: c++
// c-basic-offset: 4
// tab-width: 4
// End:
// vim: set ft=cpp et ts=4 sw=4:
