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
namespace tms320 {

// clang-format off
constexpr FlowRow FLOW_TMS32010[] = {
    FLOW1(0xF900, 0x0000, F_JUMP,   T_ADDR),  // B
    FLOW1(0xF800, 0x0000, F_CALL,   T_ADDR),  // CALL
    FLOW1(0xF400, 0x0300, F_BRANCH, T_ADDR),  // BANZ, BV, BIOZ
    FLOW1(0xFA00, 0x0100, F_BRANCH, T_ADDR),  // BLZ, BLEZ
    FLOW1(0xFC00, 0x0300, F_BRANCH, T_ADDR),  // BGZ, BGEZ, BNZ, BZ
    FLOW1(0x7F8C, 0x0000, F_CALL,   T_NONE),  // CALA
    FLOW1(0x7F8D, 0x0000, F_RETURN, T_NONE),  // RET
};

constexpr FlowRow FLOW_TMS32020[] = {
    FLOW1(0xFF80, 0x007F, F_JUMP,   T_ADDR),  // B
    FLOW1(0xFE80, 0x007F, F_CALL,   T_ADDR),  // CALL
    FLOW1(0xF080, 0x077F, F_BRANCH, T_ADDR),  // BV, BGZ, BLEZ, BLZ, BGEZ, BNZ, BZ, BNV
    FLOW1(0xF880, 0x037F, F_BRANCH, T_ADDR),  // BBZ, BBNZ, BIOZ, BANZ
    FLOW1(0x5E80, 0x017F, F_BRANCH, T_ADDR),  // BC, BNC
    FLOWOP(0xCE1E, 0x0000, F_CALL, 0, 0x1E),  // TRAP
    FLOW1(0xCE24, 0x0000, F_CALL,   T_NONE),  // CALA
    FLOW1(0xCE25, 0x0000, F_JUMP,   T_NONE),  // BACC
    FLOW1(0xCE26, 0x0000, F_RETURN, T_NONE),  // RET
};

constexpr FlowRow FLOW_TMS320C20X[] = {
    FLOW1(0x7980, 0x007F, F_JUMP,   T_ADDR),     // B
    FLOW1(0x7A80, 0x007F, F_CALL,   T_ADDR),     // CALL
    FLOW1(0x7B80, 0x007F, F_BRANCH, T_ADDR),     // BANZ
    FLOW1(0xBE20, 0x0000, F_JUMP,   T_NONE),     // BACC
    FLOW1(0xBE30, 0x0000, F_CALL,   T_NONE),     // CALA
    FLOWOP(0xBE51, 0x0000, F_CALL, 0, 0x22),     // TRAP
    FLOWOP(0xBE52, 0x0000, F_CALL, 0, 0x24),     // NMI
    FLOWOP(0xBE60, 0x001F, F_CALL, 2, 0),        // INTR k
    FLOW1(0xEF00, 0x0000, F_RETURN, T_NONE),     // RET
    FLOW1(0xE300, 0x0000, F_JUMP,   T_ADDR),     // BCND UNC
    FLOW1(0xE000, 0x03FF, F_BRANCH, T_ADDR),     // BCND
    FLOW1(0xE800, 0x03FF, F_CALL,   T_ADDR),     // CC
    FLOW1(0xEC00, 0x03FF, F_RETCC,  T_NONE),     // RETC
};

// A delayed transfer has two words of delay slots: one instruction is
// traced, so a second one-word slot instruction is left as data.
constexpr FlowRow FLOW_TMS320C5X[] = {
    FLOW1(0x7980, 0x007F, F_JUMP,   T_ADDR),     // B
    FLOW1(0x7A80, 0x007F, F_CALL,   T_ADDR),     // CALL
    FLOW1(0x7B80, 0x007F, F_BRANCH, T_ADDR),     // BANZ
    FLOW1(0xBE20, 0x0000, F_JUMP,   T_NONE),     // BACC
    FLOW1(0xBE30, 0x0000, F_CALL,   T_NONE),     // CALA
    FLOWOP(0xBE51, 0x0000, F_CALL, 0, 0x22),     // TRAP
    FLOWOP(0xBE52, 0x0000, F_CALL, 0, 0x24),     // NMI
    FLOWOP(0xBE60, 0x001F, F_CALL, 2, 0),        // INTR k
    FLOW1(0xEF00, 0x0000, F_RETURN, T_NONE),     // RET
    FLOW1(0xE300, 0x0000, F_JUMP,   T_ADDR),     // BCND UNC
    FLOW1(0xE000, 0x03FF, F_BRANCH, T_ADDR),     // BCND
    FLOW1(0xE800, 0x03FF, F_CALL,   T_ADDR),     // CC
    FLOW1(0xEC00, 0x03FF, F_RETCC,  T_NONE),     // RETC
    FLOWD(0x7D80, 0x007F, F_JUMP,   T_ADDR, 1),  // BD
    FLOWD(0x7E80, 0x007F, F_CALL,   T_ADDR, 1),  // CALLD
    FLOWD(0x7F80, 0x007F, F_BRANCH, T_ADDR, 1),  // BANZD
    FLOWD(0xBE21, 0x0000, F_JUMP,   T_NONE, 1),  // BACCD
    FLOWD(0xBE3D, 0x0000, F_CALL,   T_NONE, 1),  // CALAD
    FLOW1(0xBE38, 0x0000, F_RETURN, T_NONE),     // RETI
    FLOW1(0xBE3A, 0x0000, F_RETURN, T_NONE),     // RETE
    FLOWD(0xF300, 0x0000, F_JUMP,   T_ADDR, 1),  // BCNDD UNC
    FLOWD(0xF000, 0x03FF, F_BRANCH, T_ADDR, 1),  // BCNDD
    FLOWD(0xF800, 0x03FF, F_CALL,   T_ADDR, 1),  // CCD
    FLOWD(0xFF00, 0x0000, F_RETURN, T_NONE, 1),  // RETD
    FLOWD(0xFC00, 0x03FF, F_RETCC,  T_NONE, 1),  // RETCD
};

constexpr FlowTable TABLES[] = {
    {"32010",   FLOW_ROWS(FLOW_TMS32010),   FLOW_NO_PREFIX, ".word", ".word", 2,
            {RESET_AT(0x0000)}},
    {"32015",   FLOW_ROWS(FLOW_TMS32010),   FLOW_NO_PREFIX, ".word", ".word", 2,
            {RESET_AT(0x0000)}},
    {"32020",   FLOW_ROWS(FLOW_TMS32020),   FLOW_NO_PREFIX, ".word", ".word", 2,
            {RESET_AT(0x0000)}},
    {"320C25",  FLOW_ROWS(FLOW_TMS32020),   FLOW_NO_PREFIX, ".word", ".word", 2,
            {RESET_AT(0x0000)}},
    {"320C26",  FLOW_ROWS(FLOW_TMS32020),   FLOW_NO_PREFIX, ".word", ".word", 2,
            {RESET_AT(0x0000)}},
    {"320C20X", FLOW_ROWS(FLOW_TMS320C20X), FLOW_NO_PREFIX, ".word", ".word", 2,
            {RESET_AT(0x0000)}},
    {"320C5X",  FLOW_ROWS(FLOW_TMS320C5X),  FLOW_NO_PREFIX, ".word", ".word", 2,
            {RESET_AT(0x0000)}},
};
// clang-format on

const FlowTable *searchFlow(const char *cpu) {
    return searchFlowTable(TABLES, TABLES + sizeof(TABLES) / sizeof(TABLES[0]), cpu);
}

}  // namespace tms320
}  // namespace tracer
}  // namespace libasm

// Local Variables:
// mode: c++
// c-basic-offset: 4
// tab-width: 4
// End:
// vim: set ft=cpp et ts=4 sw=4:
