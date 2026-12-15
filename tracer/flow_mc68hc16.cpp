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
namespace mc68hc16 {

// clang-format off
constexpr FlowRow FLOW_MC68HC16[] = {
    FLOW1(0x0A, 0x31, F_BRANCH, T_ADDR),              // BRCLR/BRSET n16,X/Y/Z and ext
    FLOW1(0x36, 0x00, F_CALL,   T_ADDR),              // BSR
    FLOW1(0x4B, 0x00, F_JUMP,   T_NONE),              // JMP n20,X
    FLOW1(0x5B, 0x00, F_JUMP,   T_NONE),              // JMP n20,Y
    FLOW1(0x6B, 0x00, F_JUMP,   T_NONE),              // JMP n20,Z
    FLOW1(0x7A, 0x00, F_JUMP,   T_ADDR),              // JMP ext20
    FLOW1(0x89, 0x00, F_CALL,   T_NONE),              // JSR n20,X
    FLOW1(0x99, 0x00, F_CALL,   T_NONE),              // JSR n20,Y
    FLOW1(0xA9, 0x00, F_CALL,   T_NONE),              // JSR n20,Z
    FLOW1(0xFA, 0x00, F_CALL,   T_ADDR),              // JSR ext20
    FLOW1(0x8B, 0x00, F_BRANCH, T_ADDR),              // BRSET n8,X
    FLOW1(0x9B, 0x00, F_BRANCH, T_ADDR),              // BRSET n8,Y
    FLOW1(0xAB, 0x00, F_BRANCH, T_ADDR),              // BRSET n8,Z
    FLOW1(0xCB, 0x00, F_BRANCH, T_ADDR),              // BRCLR n8,X
    FLOW1(0xDB, 0x00, F_BRANCH, T_ADDR),              // BRCLR n8,Y
    FLOW1(0xEB, 0x00, F_BRANCH, T_ADDR),              // BRCLR n8,Z
    FLOW1(0xB0, 0x00, F_JUMP,   T_ADDR),              // BRA
    FLOW1(0xB1, 0x00, F_NEXT,   T_NONE),              // BRN
    FLOW1(0xB0, 0x0F, F_BRANCH, T_ADDR),              // Bcc
    FLOW2(0x27, 0x00, 0x77, 0x00, F_RETURN, T_NONE),  // RTI
    FLOW2(0x27, 0x00, 0xF7, 0x00, F_RETURN, T_NONE),  // RTS
    FLOW2(0x27, 0x00, 0xF9, 0x00, F_CALL,   T_ADDR),  // LBSR
    FLOW2(0x37, 0x00, 0x20, 0x00, F_CALL,   T_NONE),  // SWI
    FLOW2(0x37, 0x00, 0x80, 0x00, F_JUMP,   T_ADDR),  // LBRA
    FLOW2(0x37, 0x00, 0x81, 0x00, F_NEXT,   T_NONE),  // LBRN
    FLOW2(0x37, 0x00, 0x80, 0x0F, F_BRANCH, T_ADDR),  // LBcc
    FLOW2(0x37, 0x00, 0x90, 0x01, F_BRANCH, T_ADDR),  // LBMV/LBEV
};

// The reset vector is ZK:SK:PK, then PC.
constexpr FlowTable TABLES[] = {
    {"68HC16", FLOW_ROWS(FLOW_MC68HC16), FLOW_NO_PREFIX, "FCB", "FDB", 2, {RESET_VIA(0x0000, 4)}},
};
// clang-format on

const FlowTable *searchFlow(const char *cpu) {
    return searchFlowTable(TABLES, TABLES + sizeof(TABLES) / sizeof(TABLES[0]), cpu);
}

}  // namespace mc68hc16
}  // namespace tracer
}  // namespace libasm

// Local Variables:
// mode: c++
// c-basic-offset: 4
// tab-width: 4
// End:
// vim: set ft=cpp et ts=4 sw=4:
