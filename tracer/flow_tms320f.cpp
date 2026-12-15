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
namespace tms320f {

// clang-format off
// Bit 25 selects a PC-relative target (1) or a register (0); condition
// code 0 is U (unconditional). Delayed branches run 3 instructions first.
constexpr FlowRow FLOW_TMS320C3X[] = {
    FLOW1(0x60000000, 0x00FFFFFF, F_JUMP,   T_ADDR),     // BR
    FLOWD(0x61000000, 0x00FFFFFF, F_JUMP,   T_ADDR, 3),  // BRD
    FLOW1(0x62000000, 0x00FFFFFF, F_CALL,   T_ADDR),     // CALL
    FLOW1(0x66000000, 0x0000FFFF, F_CALL,   T_NONE),     // SWI
    FLOW1(0x6A000000, 0x0000FFFF, F_JUMP,   T_ADDR),     // BU rel
    FLOW1(0x68000000, 0x0000FFFF, F_JUMP,   T_NONE),     // BU Rn
    FLOWD(0x6A200000, 0x0000FFFF, F_JUMP,   T_ADDR, 3),  // BUD rel
    FLOWD(0x68200000, 0x0000FFFF, F_JUMP,   T_NONE, 3),  // BUD Rn
    FLOWD(0x6A200000, 0x001FFFFF, F_BRANCH, T_ADDR, 3),  // BcondD rel
    FLOWD(0x68200000, 0x001FFFFF, F_BRANCH, T_NONE, 3),  // BcondD Rn
    FLOW1(0x6A000000, 0x001FFFFF, F_BRANCH, T_ADDR),     // Bcond rel
    FLOW1(0x68000000, 0x001FFFFF, F_BRANCH, T_NONE),     // Bcond Rn
    FLOWD(0x6E200000, 0x01DFFFFF, F_BRANCH, T_ADDR, 3),  // DBcondD rel
    FLOWD(0x6C200000, 0x01DFFFFF, F_BRANCH, T_NONE, 3),  // DBcondD Rn
    FLOW1(0x6E000000, 0x01DFFFFF, F_BRANCH, T_ADDR),     // DBcond rel
    FLOW1(0x6C000000, 0x01DFFFFF, F_BRANCH, T_NONE),     // DBcond Rn
    FLOW1(0x72000000, 0x001FFFFF, F_CALL,   T_ADDR),     // CALLcond rel
    FLOW1(0x70000000, 0x001FFFFF, F_CALL,   T_NONE),     // CALLcond Rn
    FLOW1(0x74000000, 0x001FFFFF, F_CALL,   T_NONE),     // TRAPcond
    FLOW1(0x78000000, 0x0000FFFF, F_RETURN, T_NONE),     // RETIU
    FLOW1(0x78000000, 0x001FFFFF, F_RETCC,  T_NONE),     // RETIcond
    FLOW1(0x78800000, 0x0000FFFF, F_RETURN, T_NONE),     // RETSU
    FLOW1(0x78800000, 0x001FFFFF, F_RETCC,  T_NONE),     // RETScond
};

constexpr FlowTable TABLES[] = {
    {"320C30", FLOW_ROWS(FLOW_TMS320C3X), FLOW_NO_PREFIX, ".word", ".word", 4,
            {RESET_VIA(0x000000, 4)}},
    {"320C31", FLOW_ROWS(FLOW_TMS320C3X), FLOW_NO_PREFIX, ".word", ".word", 4,
            {RESET_VIA(0x000000, 4)}},
    {"320C32", FLOW_ROWS(FLOW_TMS320C3X), FLOW_NO_PREFIX, ".word", ".word", 4,
            {RESET_VIA(0x000000, 4)}},
};
// clang-format on

const FlowTable *searchFlow(const char *cpu) {
    return searchFlowTable(TABLES, TABLES + sizeof(TABLES) / sizeof(TABLES[0]), cpu);
}

}  // namespace tms320f
}  // namespace tracer
}  // namespace libasm

// Local Variables:
// mode: c++
// c-basic-offset: 4
// tab-width: 4
// End:
// vim: set ft=cpp et ts=4 sw=4:
