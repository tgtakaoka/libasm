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
namespace tms7000 {

// clang-format off
constexpr FlowRow FLOW_TMS7000[] = {
    FLOW1(0x0A, 0x00, F_RETURN, T_NONE),  // RETS
    FLOW1(0x0B, 0x00, F_RETURN, T_NONE),  // RETI
    FLOW1(0x16, 0x01, F_BRANCH, T_ADDR),  // BTJO, BTJZ Rn,A
    FLOW1(0x26, 0x11, F_BRANCH, T_ADDR),  // BTJO, BTJZ %n,A / Rn,B
    FLOW1(0x46, 0x31, F_BRANCH, T_ADDR),  // BTJO, BTJZ Rn,Rn / %n,B / B,A / %n,Rn
    FLOW1(0x86, 0x11, F_BRANCH, T_ADDR),  // BTJOP, BTJZP A,Pn / B,Pn
    FLOW1(0xA6, 0x01, F_BRANCH, T_ADDR),  // BTJOP, BTJZP %n,Pn
    FLOW1(0x8C, 0x00, F_JUMP,   T_ADDR),  // BR @addr
    FLOW1(0x9C, 0x00, F_JUMP,   T_NONE),  // BR *Rn
    FLOW1(0xAC, 0x00, F_JUMP,   T_NONE),  // BR @addr(B)
    FLOW1(0x8E, 0x00, F_CALL,   T_ADDR),  // CALL @addr
    FLOW1(0x9E, 0x00, F_CALL,   T_NONE),  // CALL *Rn
    FLOW1(0xAE, 0x00, F_CALL,   T_NONE),  // CALL @addr(B)
    FLOW1(0xBA, 0x00, F_BRANCH, T_ADDR),  // DJNZ A
    FLOW1(0xCA, 0x00, F_BRANCH, T_ADDR),  // DJNZ B
    FLOW1(0xDA, 0x00, F_BRANCH, T_ADDR),  // DJNZ Rn
    FLOW1(0xE0, 0x00, F_JUMP,   T_ADDR),  // JMP
    FLOW1(0xE0, 0x07, F_BRANCH, T_ADDR),  // Jcc
    FLOWVEC(0xE8, 0x00, F_CALL, 0xFFD0),  // TRAP 23
    FLOWVEC(0xE9, 0x00, F_CALL, 0xFFD2),  // TRAP 22
    FLOWVEC(0xEA, 0x00, F_CALL, 0xFFD4),  // TRAP 21
    FLOWVEC(0xEB, 0x00, F_CALL, 0xFFD6),  // TRAP 20
    FLOWVEC(0xEC, 0x00, F_CALL, 0xFFD8),  // TRAP 19
    FLOWVEC(0xED, 0x00, F_CALL, 0xFFDA),  // TRAP 18
    FLOWVEC(0xEE, 0x00, F_CALL, 0xFFDC),  // TRAP 17
    FLOWVEC(0xEF, 0x00, F_CALL, 0xFFDE),  // TRAP 16
    FLOWVEC(0xF0, 0x00, F_CALL, 0xFFE0),  // TRAP 15
    FLOWVEC(0xF1, 0x00, F_CALL, 0xFFE2),  // TRAP 14
    FLOWVEC(0xF2, 0x00, F_CALL, 0xFFE4),  // TRAP 13
    FLOWVEC(0xF3, 0x00, F_CALL, 0xFFE6),  // TRAP 12
    FLOWVEC(0xF4, 0x00, F_CALL, 0xFFE8),  // TRAP 11
    FLOWVEC(0xF5, 0x00, F_CALL, 0xFFEA),  // TRAP 10
    FLOWVEC(0xF6, 0x00, F_CALL, 0xFFEC),  // TRAP 9
    FLOWVEC(0xF7, 0x00, F_CALL, 0xFFEE),  // TRAP 8
    FLOWVEC(0xF8, 0x00, F_CALL, 0xFFF0),  // TRAP 7
    FLOWVEC(0xF9, 0x00, F_CALL, 0xFFF2),  // TRAP 6
    FLOWVEC(0xFA, 0x00, F_CALL, 0xFFF4),  // TRAP 5
    FLOWVEC(0xFB, 0x00, F_CALL, 0xFFF6),  // TRAP 4
    FLOWVEC(0xFC, 0x00, F_CALL, 0xFFF8),  // TRAP 3
    FLOWVEC(0xFD, 0x00, F_CALL, 0xFFFA),  // TRAP 2
    FLOWVEC(0xFE, 0x00, F_CALL, 0xFFFC),  // TRAP 1
    FLOWVEC(0xFF, 0x00, F_CALL, 0xFFFE),  // TRAP 0
};

constexpr FlowTable TABLES[] = {
    {"TMS7000", FLOW_ROWS(FLOW_TMS7000), FLOW_NO_PREFIX, "BYTE", "DATA", 2, {RESET_VIA(0xFFFE, 2)}},
};
// clang-format on

const FlowTable *searchFlow(const char *cpu) {
    return searchFlowTable(TABLES, TABLES + sizeof(TABLES) / sizeof(TABLES[0]), cpu);
}

}  // namespace tms7000
}  // namespace tracer
}  // namespace libasm

// Local Variables:
// mode: c++
// c-basic-offset: 4
// tab-width: 4
// End:
// vim: set ft=cpp et ts=4 sw=4:
