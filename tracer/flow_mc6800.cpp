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
namespace mc6800 {

// clang-format off
constexpr FlowRow FLOW_MC6800[] = {
    FLOW1(0x20, 0x00, F_JUMP,   T_ADDR),  // BRA
    FLOW1(0x21, 0x00, F_NEXT,   T_NONE),  // BRN
    FLOW1(0x20, 0x0F, F_BRANCH, T_ADDR),  // Bcc
    FLOW1(0x39, 0x00, F_RETURN, T_NONE),  // RTS
    FLOW1(0x3B, 0x00, F_RETURN, T_NONE),  // RTI
    FLOW1(0x3F, 0x00, F_CALL,   T_NONE),  // SWI
    FLOW1(0x6E, 0x00, F_JUMP,   T_NONE),  // JMP n,X
    FLOW1(0x7E, 0x00, F_JUMP,   T_ADDR),  // JMP ext
    FLOW1(0x8D, 0x00, F_CALL,   T_ADDR),  // BSR
    FLOW1(0x9D, 0x00, F_CALL,   T_ADDR),  // JSR dir
    FLOW1(0xAD, 0x00, F_CALL,   T_NONE),  // JSR n,X
    FLOW1(0xBD, 0x00, F_CALL,   T_ADDR),  // JSR ext
};

constexpr FlowRow FLOW_MC68HC11[] = {
    FLOW1(0x12, 0x01, F_BRANCH, T_ADDR),              // BRSET/BRCLR dir
    FLOW1(0x1E, 0x01, F_BRANCH, T_ADDR),              // BRSET/BRCLR n,X
    FLOW1(0x20, 0x00, F_JUMP,   T_ADDR),              // BRA
    FLOW1(0x21, 0x00, F_NEXT,   T_NONE),              // BRN
    FLOW1(0x20, 0x0F, F_BRANCH, T_ADDR),              // Bcc
    FLOW1(0x39, 0x00, F_RETURN, T_NONE),              // RTS
    FLOW1(0x3B, 0x00, F_RETURN, T_NONE),              // RTI
    FLOW1(0x3F, 0x00, F_CALL,   T_NONE),              // SWI
    FLOW1(0x6E, 0x00, F_JUMP,   T_NONE),              // JMP n,X
    FLOW1(0x7E, 0x00, F_JUMP,   T_ADDR),              // JMP ext
    FLOW1(0x8D, 0x00, F_CALL,   T_ADDR),              // BSR
    FLOW1(0x9D, 0x00, F_CALL,   T_ADDR),              // JSR dir
    FLOW1(0xAD, 0x00, F_CALL,   T_NONE),              // JSR n,X
    FLOW1(0xBD, 0x00, F_CALL,   T_ADDR),              // JSR ext
    FLOW2(0x18, 0x00, 0x1E, 0x01, F_BRANCH, T_ADDR),  // BRSET/BRCLR n,Y
    FLOW2(0x18, 0x00, 0x6E, 0x00, F_JUMP,   T_NONE),  // JMP n,Y
    FLOW2(0x18, 0x00, 0xAD, 0x00, F_CALL,   T_NONE),  // JSR n,Y
};

constexpr FlowTable TABLES[] = {
    {"6800",   FLOW_ROWS(FLOW_MC6800),   FLOW_NO_PREFIX, "FCB", "FDB", 2, {RESET_VIA(0xFFFE, 2)}},
    {"MB8861", FLOW_ROWS(FLOW_MC6800),   FLOW_NO_PREFIX, "FCB", "FDB", 2, {RESET_VIA(0xFFFE, 2)}},
    {"6801",   FLOW_ROWS(FLOW_MC6800),   FLOW_NO_PREFIX, "FCB", "FDB", 2, {RESET_VIA(0xFFFE, 2)}},
    {"6301",   FLOW_ROWS(FLOW_MC6800),   FLOW_NO_PREFIX, "FCB", "FDB", 2, {RESET_VIA(0xFFFE, 2)}},
    {"6811",   FLOW_ROWS(FLOW_MC68HC11), FLOW_NO_PREFIX, "FCB", "FDB", 2, {RESET_VIA(0xFFFE, 2)}},
};
// clang-format on

const FlowTable *searchFlow(const char *cpu) {
    return searchFlowTable(TABLES, TABLES + sizeof(TABLES) / sizeof(TABLES[0]), cpu);
}

}  // namespace mc6800
}  // namespace tracer
}  // namespace libasm

// Local Variables:
// mode: c++
// c-basic-offset: 4
// tab-width: 4
// End:
// vim: set ft=cpp et ts=4 sw=4:
