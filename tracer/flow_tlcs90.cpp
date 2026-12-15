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
namespace tlcs90 {

// clang-format off
constexpr FlowRow FLOW_TLCS90[] = {
    FLOW1(0x1A, 0x00, F_JUMP,   T_ADDR),             // JP nn
    FLOW1(0x1B, 0x00, F_JUMP,   T_ADDR),             // JRL $+3+d
    FLOW1(0x1C, 0x00, F_CALL,   T_ADDR),             // CALL nn
    FLOW1(0x1D, 0x00, F_CALL,   T_ADDR),             // CALR $+3+d
    FLOW1(0xC8, 0x00, F_JUMP,   T_ADDR),             // JR $+2+d
    FLOW1(0xC0, 0x00, F_NEXT,   T_NONE),             // JR F,$+2+d: never
    FLOW1(0xC0, 0x0F, F_BRANCH, T_ADDR),             // JR cc,$+2+d
    FLOW1(0x18, 0x00, F_BRANCH, T_ADDR),             // DJNZ $+2+d
    FLOW1(0x19, 0x00, F_BRANCH, T_ADDR),             // DJNZ BC,$+2+d
    FLOW1(0x1E, 0x00, F_RETURN, T_NONE),             // RET
    FLOW1(0x1F, 0x00, F_RETURN, T_NONE),             // RETI
    FLOWOP(0xFF, 0x00, F_CALL,  0, 0x0010),          // SWI
    FLOW1(0x01, 0x00, F_HALT,   T_NONE),             // HALT
    FLOW2(0xFE, 0x00, 0xD8, 0x00, F_RETURN, T_NONE), // RET
    FLOW2(0xFE, 0x00, 0xD0, 0x0F, F_RETCC,  T_NONE), // RET cc
    // JP/CALL rr: E8+rr except EB and EF
    FLOW2(0xE8, 0x06, 0xC8, 0x00, F_JUMP,   T_NONE), // JP BC/HL/IX/SP
    FLOW2(0xE9, 0x04, 0xC8, 0x00, F_JUMP,   T_NONE), // JP DE/IY
    FLOW2(0xE8, 0x06, 0xC0, 0x0F, F_BRANCH, T_NONE), // JP cc,BC/HL/IX/SP
    FLOW2(0xE9, 0x04, 0xC0, 0x0F, F_BRANCH, T_NONE), // JP cc,DE/IY
    FLOW2(0xE8, 0x06, 0xD0, 0x0F, F_CALL,   T_NONE), // CALL [cc,]BC/HL/IX/SP
    FLOW2(0xE9, 0x04, 0xD0, 0x0F, F_CALL,   T_NONE), // CALL [cc,]DE/IY
    // JP/CALL HL+A
    FLOW2(0xF7, 0x00, 0xC8, 0x00, F_JUMP,   T_NONE), // JP HL+A
    FLOW2(0xF7, 0x00, 0xC0, 0x0F, F_BRANCH, T_NONE), // JP cc,HL+A
    FLOW2(0xF7, 0x00, 0xD0, 0x0F, F_CALL,   T_NONE), // CALL [cc,]HL+A
    // JP/CALL ix+d: F4+ix except F7
    FLOW3(0xF4, 0x01, 0x00, 0xFF, 0xC8, 0x00, F_JUMP,   T_NONE), // JP IX/IY+d
    FLOW3(0xF6, 0x00, 0x00, 0xFF, 0xC8, 0x00, F_JUMP,   T_NONE), // JP SP+d
    FLOW3(0xF4, 0x01, 0x00, 0xFF, 0xC0, 0x0F, F_BRANCH, T_NONE), // JP cc,IX/IY+d
    FLOW3(0xF6, 0x00, 0x00, 0xFF, 0xC0, 0x0F, F_BRANCH, T_NONE), // JP cc,SP+d
    FLOW3(0xF4, 0x01, 0x00, 0xFF, 0xD0, 0x0F, F_CALL,   T_NONE), // CALL [cc,]IX/IY+d
    FLOW3(0xF6, 0x00, 0x00, 0xFF, 0xD0, 0x0F, F_CALL,   T_NONE), // CALL [cc,]SP+d
    // JP/CALL [cc,]nn: EB nn opcode
    FLOW4(0xEB, 0x00, 0x00, 0xFF, 0x00, 0xFF, 0xC8, 0x00, F_JUMP,   T_ADDR), // JP nn
    FLOW4(0xEB, 0x00, 0x00, 0xFF, 0x00, 0xFF, 0xC0, 0x00, F_NEXT,   T_NONE), // JP F,nn: never
    FLOW4(0xEB, 0x00, 0x00, 0xFF, 0x00, 0xFF, 0xC0, 0x0F, F_BRANCH, T_ADDR), // JP cc,nn
    FLOW4(0xEB, 0x00, 0x00, 0xFF, 0x00, 0xFF, 0xD0, 0x00, F_NEXT,   T_NONE), // CALL F,nn: never
    FLOW4(0xEB, 0x00, 0x00, 0xFF, 0x00, 0xFF, 0xD0, 0x0F, F_CALL,   T_ADDR), // CALL [cc,]nn
};

constexpr FlowTable TABLES[] = {
    {"TLCS90", FLOW_ROWS(FLOW_TLCS90), FLOW_NO_PREFIX, "DB", "DW", 2, {RESET_AT(0x0000)}},
};
// clang-format on

const FlowTable *searchFlow(const char *cpu) {
    return searchFlowTable(TABLES, TABLES + sizeof(TABLES) / sizeof(TABLES[0]), cpu);
}

}  // namespace tlcs90
}  // namespace tracer
}  // namespace libasm

// Local Variables:
// mode: c++
// c-basic-offset: 4
// tab-width: 4
// End:
// vim: set ft=cpp et ts=4 sw=4:
