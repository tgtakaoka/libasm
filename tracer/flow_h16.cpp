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
namespace h16 {

// clang-format off
// The low two bits of a branch opcode select a byte, word or long
// displacement; the fourth value is another instruction.
constexpr FlowRow FLOW_H16[] = {
    FLOW1(0x98, 0x01, F_JUMP,   T_ADDR),  // BRA disp
    FLOW1(0x9A, 0x00, F_JUMP,   T_ADDR),  // BRA disp
    // JMP/JSR @(disp,Xm,PC) prints the table base, not the target.
    FLOW3(0x9B, 0x00, 0x7D, 0x80, 0x00, 0x7F, F_JUMP, T_NONE),  // JMP @(disp,Xm,PC)
    FLOW1(0x9B, 0x00, F_JUMP,   T_ADDR),  // JMP <EA>
    FLOW1(0xA0, 0x01, F_BRANCH, T_ADDR),  // BEQ disp
    FLOW1(0xA2, 0x00, F_BRANCH, T_ADDR),  // BEQ disp
    FLOW2(0xA4, 0x01, 0x00, 0x00, F_JUMP, T_ADDR),    // BT:G disp
    FLOW2(0xA6, 0x00, 0x00, 0x00, F_JUMP, T_ADDR),    // BT:G disp
    FLOW2(0xA4, 0x01, 0x01, 0x00, F_NEXT, T_NONE),    // BF:G disp
    FLOW2(0xA6, 0x00, 0x01, 0x00, F_NEXT, T_NONE),    // BF:G disp
    FLOW2(0xA4, 0x01, 0x00, 0x0F, F_BRANCH, T_ADDR),  // Bcc:G disp
    FLOW2(0xA6, 0x00, 0x00, 0x0F, F_BRANCH, T_ADDR),  // Bcc:G disp
    FLOW1(0xA8, 0x01, F_CALL,   T_ADDR),  // BSR disp
    FLOW1(0xAA, 0x00, F_CALL,   T_ADDR),  // BSR disp
    FLOW3(0xAB, 0x00, 0x7D, 0x80, 0x00, 0x7F, F_CALL, T_NONE),  // JSR @(disp,Xm,PC)
    FLOW1(0xAB, 0x00, F_CALL,   T_ADDR),  // JSR <EA>
    FLOW1(0xB0, 0x01, F_BRANCH, T_ADDR),  // BNE disp
    FLOW1(0xB2, 0x00, F_BRANCH, T_ADDR),  // BNE disp
    FLOW1(0xB4, 0x01, F_BRANCH, T_ADDR),  // SCB/cc Rn, disp
    FLOW1(0xB6, 0x00, F_BRANCH, T_ADDR),  // SCB/cc Rn, disp
    FLOW1(0xB8, 0x01, F_RETURN, T_NONE),  // RTD #frame
    FLOW1(0xBA, 0x00, F_RETURN, T_NONE),  // RTD #frame
    FLOW1(0xBB, 0x00, F_RETURN, T_NONE),  // RTS
    FLOW1(0xF1, 0x00, F_RETURN, T_NONE),  // RTE
    FLOW1(0xF2, 0x00, F_CALL,   T_NONE),  // TRAPA #imm4
    FLOW1(0xF3, 0x00, F_CALL,   T_NONE),  // TRAP/cc
    FLOW1(0xF4, 0x00, F_RETURN, T_NONE),  // RTR
};

// The reset vector is SSP, then PC.
constexpr FlowTable TABLES[] = {
    {"H16", FLOW_ROWS(FLOW_H16), FLOW_NO_PREFIX, ".data.b", ".data.l", 4, {RESET_VIA(0x0004, 4)}},
};
// clang-format on

const FlowTable *searchFlow(const char *cpu) {
    return searchFlowTable(TABLES, TABLES + sizeof(TABLES) / sizeof(TABLES[0]), cpu);
}

}  // namespace h16
}  // namespace tracer
}  // namespace libasm

// Local Variables:
// mode: c++
// c-basic-offset: 4
// tab-width: 4
// End:
// vim: set ft=cpp et ts=4 sw=4:
