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
namespace tms370 {

// clang-format off
constexpr FlowRow FLOW_TMS370[] = {
    FLOW1(0xF9, 0x00, F_RETURN, T_NONE),  // RTS
    FLOW1(0xFA, 0x00, F_RETURN, T_NONE),  // RTI
    FLOW1(0x00, 0x00, F_JUMP,   T_ADDR),  // JMP
    FLOW1(0x00, 0x0F, F_BRANCH, T_ADDR),  // Jcc
    FLOW1(0x16, 0x01, F_BRANCH, T_ADDR),  // BTJO, BTJZ Rn,A
    FLOW1(0x26, 0x11, F_BRANCH, T_ADDR),  // BTJO, BTJZ #n,A / Rn,B
    FLOW1(0x46, 0x31, F_BRANCH, T_ADDR),  // BTJO, BTJZ Rn,Rn / #n,B / B,A / #n,Rn
    FLOW1(0x86, 0x11, F_BRANCH, T_ADDR),  // BTJO, BTJZ A,Pn / B,Pn
    FLOW1(0xA6, 0x01, F_BRANCH, T_ADDR),  // BTJO, BTJZ #n,Pn
    FLOW1(0x89, 0x00, F_JUMP,   T_ADDR),  // JMPL rel16
    FLOW1(0x99, 0x00, F_JUMP,   T_NONE),  // JMPL @Rn
    FLOW1(0xA9, 0x00, F_JUMP,   T_NONE),  // JMPL rel16(B)
    FLOW1(0x8C, 0x00, F_JUMP,   T_ADDR),  // BR addr
    FLOW1(0x9C, 0x00, F_JUMP,   T_NONE),  // BR @Rn
    FLOW1(0xAC, 0x00, F_JUMP,   T_NONE),  // BR addr(B)
    FLOW1(0x8E, 0x00, F_CALL,   T_ADDR),  // CALL addr
    FLOW1(0x9E, 0x00, F_CALL,   T_NONE),  // CALL @Rn
    FLOW1(0xAE, 0x00, F_CALL,   T_NONE),  // CALL addr(B)
    FLOW1(0x8F, 0x00, F_CALL,   T_ADDR),  // CALLR rel16
    FLOW1(0x9F, 0x00, F_CALL,   T_NONE),  // CALLR @Rn
    FLOW1(0xAF, 0x00, F_CALL,   T_NONE),  // CALLR rel16(B)
    FLOW2(0xF4, 0x00, 0xE9, 0x00, F_JUMP, T_NONE),  // JMPL n(Rn)
    FLOW2(0xF4, 0x00, 0xEC, 0x00, F_JUMP, T_NONE),  // BR n(Rn)
    FLOW2(0xF4, 0x00, 0xEE, 0x00, F_CALL, T_NONE),  // CALL n(Rn)
    FLOW2(0xF4, 0x00, 0xEF, 0x00, F_CALL, T_NONE),  // CALLR n(Rn)
    FLOW1(0xBA, 0x00, F_BRANCH, T_ADDR),  // DJNZ A
    FLOW1(0xCA, 0x00, F_BRANCH, T_ADDR),  // DJNZ B
    FLOW1(0xDA, 0x00, F_BRANCH, T_ADDR),  // DJNZ Rn
    FLOWVEC(0xE0, 0x00, F_CALL, 0x7FC0),  // TRAP 15
    FLOWVEC(0xE1, 0x00, F_CALL, 0x7FC2),  // TRAP 14
    FLOWVEC(0xE2, 0x00, F_CALL, 0x7FC4),  // TRAP 13
    FLOWVEC(0xE3, 0x00, F_CALL, 0x7FC6),  // TRAP 12
    FLOWVEC(0xE4, 0x00, F_CALL, 0x7FC8),  // TRAP 11
    FLOWVEC(0xE5, 0x00, F_CALL, 0x7FCA),  // TRAP 10
    FLOWVEC(0xE6, 0x00, F_CALL, 0x7FCC),  // TRAP 9
    FLOWVEC(0xE7, 0x00, F_CALL, 0x7FCE),  // TRAP 8
    FLOWVEC(0xE8, 0x00, F_CALL, 0x7FD0),  // TRAP 7
    FLOWVEC(0xE9, 0x00, F_CALL, 0x7FD2),  // TRAP 6
    FLOWVEC(0xEA, 0x00, F_CALL, 0x7FD4),  // TRAP 5
    FLOWVEC(0xEB, 0x00, F_CALL, 0x7FD6),  // TRAP 4
    FLOWVEC(0xEC, 0x00, F_CALL, 0x7FD8),  // TRAP 3
    FLOWVEC(0xED, 0x00, F_CALL, 0x7FDA),  // TRAP 2
    FLOWVEC(0xEE, 0x00, F_CALL, 0x7FDC),  // TRAP 1
    FLOWVEC(0xEF, 0x00, F_CALL, 0x7FDE),  // TRAP 0
};

constexpr FlowTable TABLES[] = {
    {"TMS370", FLOW_ROWS(FLOW_TMS370), FLOW_NO_PREFIX, ".byte", ".word", 2, {RESET_VIA(0x7FFE, 2)}},
};
// clang-format on

const FlowTable *searchFlow(const char *cpu) {
    return searchFlowTable(TABLES, TABLES + sizeof(TABLES) / sizeof(TABLES[0]), cpu);
}

}  // namespace tms370
}  // namespace tracer
}  // namespace libasm

// Local Variables:
// mode: c++
// c-basic-offset: 4
// tab-width: 4
// End:
// vim: set ft=cpp et ts=4 sw=4:
