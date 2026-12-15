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
namespace tlcs900 {

// clang-format off
constexpr FlowRow FLOW_TLCS900[] = {
    FLOW1(0x1A, 0x00, F_JUMP,   T_ADDR),             // JP (nn)
    FLOW1(0x1B, 0x00, F_JUMP,   T_ADDR),             // JP (nnn)
    FLOW1(0x1C, 0x00, F_CALL,   T_ADDR),             // CALL (nn)
    FLOW1(0x1D, 0x00, F_CALL,   T_ADDR),             // CALL (nnn)
    FLOW1(0x1E, 0x00, F_CALL,   T_ADDR),             // CALR $+3+d
    FLOW1(0x68, 0x00, F_JUMP,   T_ADDR),             // JR T,$+2+d
    FLOW1(0x60, 0x00, F_NEXT,   T_NONE),             // JR F,$+2+d: never
    FLOW1(0x60, 0x0F, F_BRANCH, T_ADDR),             // JR cc,$+2+d
    FLOW1(0x78, 0x00, F_JUMP,   T_ADDR),             // JRL T,$+3+d
    FLOW1(0x70, 0x00, F_NEXT,   T_NONE),             // JRL F,$+3+d: never
    FLOW1(0x70, 0x0F, F_BRANCH, T_ADDR),             // JRL cc,$+3+d
    FLOW1(0x0E, 0x00, F_RETURN, T_NONE),             // RET
    FLOW1(0x0F, 0x00, F_RETURN, T_NONE),             // RETD nn
    FLOW1(0x07, 0x00, F_RETURN, T_NONE),             // RETI
    FLOW1(0xF8, 0x07, F_CALL,   T_NONE),             // SWI n
    FLOW1(0x05, 0x00, F_HALT,   T_NONE),             // HALT
    FLOW2(0xB0, 0x00, 0xF8, 0x00, F_RETURN, T_NONE), // RET T
    FLOW2(0xB0, 0x00, 0xF0, 0x0F, F_RETCC,  T_NONE), // RET cc
    FLOW2(0xC8, 0x17, 0x1C, 0x00, F_BRANCH, T_ADDR), // DJNZ r,$+3+d
    FLOW3(0xC7, 0x10, 0x00, 0xFF, 0x1C, 0x00, F_BRANCH, T_ADDR), // DJNZ r,$+4+d
    // JP/CALL cc,mem: memory prefix, operand bytes, opcode
    FLOW2(0xB0, 0x07, 0xD8, 0x00, F_JUMP,   T_NONE), // JP T,(r)
    FLOW2(0xB0, 0x07, 0xD0, 0x0F, F_BRANCH, T_NONE), // JP cc,(r)
    FLOW2(0xB0, 0x07, 0xE0, 0x0F, F_CALL,   T_NONE), // CALL cc,(r)
    FLOW3(0xB8, 0x07, 0x00, 0xFF, 0xD8, 0x00, F_JUMP,   T_NONE), // JP T,(r+d)
    FLOW3(0xB8, 0x07, 0x00, 0xFF, 0xD0, 0x0F, F_BRANCH, T_NONE), // JP cc,(r+d)
    FLOW3(0xB8, 0x07, 0x00, 0xFF, 0xE0, 0x0F, F_CALL,   T_NONE), // CALL cc,(r+d)
    FLOW3(0xF0, 0x00, 0x00, 0xFF, 0xD8, 0x00, F_JUMP,   T_ADDR), // JP T,(n)
    FLOW3(0xF0, 0x00, 0x00, 0xFF, 0xD0, 0x00, F_NEXT,   T_NONE), // JP F,(n): never
    FLOW3(0xF0, 0x00, 0x00, 0xFF, 0xD0, 0x0F, F_BRANCH, T_ADDR), // JP cc,(n)
    FLOW3(0xF0, 0x00, 0x00, 0xFF, 0xE0, 0x00, F_NEXT,   T_NONE), // CALL F,(n): never
    FLOW3(0xF0, 0x00, 0x00, 0xFF, 0xE0, 0x0F, F_CALL,   T_ADDR), // CALL cc,(n)
    FLOW3(0xF4, 0x01, 0x00, 0xFF, 0xD8, 0x00, F_JUMP,   T_NONE), // JP T,(-r)/(r+)
    FLOW3(0xF4, 0x01, 0x00, 0xFF, 0xD0, 0x0F, F_BRANCH, T_NONE), // JP cc,(-r)/(r+)
    FLOW3(0xF4, 0x01, 0x00, 0xFF, 0xE0, 0x0F, F_CALL,   T_NONE), // CALL cc,(-r)/(r+)
    FLOW4(0xF1, 0x00, 0x00, 0xFF, 0x00, 0xFF, 0xD8, 0x00, F_JUMP,   T_ADDR), // JP T,(nn)
    FLOW4(0xF1, 0x00, 0x00, 0xFF, 0x00, 0xFF, 0xD0, 0x00, F_NEXT,   T_NONE), // JP F,(nn): never
    FLOW4(0xF1, 0x00, 0x00, 0xFF, 0x00, 0xFF, 0xD0, 0x0F, F_BRANCH, T_ADDR), // JP cc,(nn)
    FLOW4(0xF1, 0x00, 0x00, 0xFF, 0x00, 0xFF, 0xE0, 0x00, F_NEXT,   T_NONE), // CALL F,(nn): never
    FLOW4(0xF1, 0x00, 0x00, 0xFF, 0x00, 0xFF, 0xE0, 0x0F, F_CALL,   T_ADDR), // CALL cc,(nn)
    FLOW5(0xF2, 0x00, 0x00, 0xFF, 0x00, 0xFF, 0x00, 0xFF, 0xD8, 0x00, F_JUMP,   T_ADDR), // JP T,(nnn)
    FLOW5(0xF2, 0x00, 0x00, 0xFF, 0x00, 0xFF, 0x00, 0xFF, 0xD0, 0x00, F_NEXT,   T_NONE), // JP F,(nnn): never
    FLOW5(0xF2, 0x00, 0x00, 0xFF, 0x00, 0xFF, 0x00, 0xFF, 0xD0, 0x0F, F_BRANCH, T_ADDR), // JP cc,(nnn)
    FLOW5(0xF2, 0x00, 0x00, 0xFF, 0x00, 0xFF, 0x00, 0xFF, 0xE0, 0x00, F_NEXT,   T_NONE), // CALL F,(nnn): never
    FLOW5(0xF2, 0x00, 0x00, 0xFF, 0x00, 0xFF, 0x00, 0xFF, 0xE0, 0x0F, F_CALL,   T_ADDR), // CALL cc,(nnn)
    FLOW3(0xF3, 0x00, 0x00, 0xFC, 0xD8, 0x00, F_JUMP,   T_NONE), // JP T,(r32)
    FLOW3(0xF3, 0x00, 0x00, 0xFC, 0xD0, 0x0F, F_BRANCH, T_NONE), // JP cc,(r32)
    FLOW3(0xF3, 0x00, 0x00, 0xFC, 0xE0, 0x0F, F_CALL,   T_NONE), // CALL cc,(r32)
    FLOW5(0xF3, 0x00, 0x01, 0xFC, 0x00, 0xFF, 0x00, 0xFF, 0xD8, 0x00, F_JUMP,   T_NONE), // JP T,(r32+d16)
    FLOW5(0xF3, 0x00, 0x01, 0xFC, 0x00, 0xFF, 0x00, 0xFF, 0xD0, 0x0F, F_BRANCH, T_NONE), // JP cc,(r32+d16)
    FLOW5(0xF3, 0x00, 0x01, 0xFC, 0x00, 0xFF, 0x00, 0xFF, 0xE0, 0x0F, F_CALL,   T_NONE), // CALL cc,(r32+d16)
    FLOW5(0xF3, 0x00, 0x03, 0x00, 0x00, 0xFF, 0x00, 0xFF, 0xD8, 0x00, F_JUMP,   T_NONE), // JP T,(r32+r8)
    FLOW5(0xF3, 0x00, 0x03, 0x00, 0x00, 0xFF, 0x00, 0xFF, 0xD0, 0x0F, F_BRANCH, T_NONE), // JP cc,(r32+r8)
    FLOW5(0xF3, 0x00, 0x03, 0x00, 0x00, 0xFF, 0x00, 0xFF, 0xE0, 0x0F, F_CALL,   T_NONE), // CALL cc,(r32+r8)
};

// MAX on the TLCS900 and MIN on the TLCS900L switch the register mode.
constexpr FlowState STATE_TLCS900[] = {
    {1, {0x04}, {0}, 0, 0, "maximum-mode", "on",  "off", "maxmode"},  // MAX
};
constexpr FlowState STATE_TLCS900L[] = {
    {1, {0x04}, {0}, 0, 0, "maximum-mode", "off", "on",  "maxmode"},   // MIN
};

constexpr FlowTable TABLES[] = {
    {"TLCS900",   FLOW_ROWS(FLOW_TLCS900), FLOW_NO_PREFIX, "DB", "DW", 2,
            {RESET_AT(0x8000)}, 1, ':',
            FLOW_ROWS(STATE_TLCS900)},
    {"TLCS900L",  FLOW_ROWS(FLOW_TLCS900), FLOW_NO_PREFIX, "DB", "DL", 4,
            {RESET_VIA(0xFFFF00, 3)}, 1, ':',
            FLOW_ROWS(STATE_TLCS900L)},
    {"TLCS900H",  FLOW_ROWS(FLOW_TLCS900), FLOW_NO_PREFIX, "DB", "DL", 4, {RESET_VIA(0xFFFF00, 3)}},
    {"TLCS900H2", FLOW_ROWS(FLOW_TLCS900), FLOW_NO_PREFIX, "DB", "DL", 4, {RESET_VIA(0xFFFF00, 3)}},
};
// clang-format on

const FlowTable *searchFlow(const char *cpu) {
    return searchFlowTable(TABLES, TABLES + sizeof(TABLES) / sizeof(TABLES[0]), cpu);
}

}  // namespace tlcs900
}  // namespace tracer
}  // namespace libasm

// Local Variables:
// mode: c++
// c-basic-offset: 4
// tab-width: 4
// End:
// vim: set ft=cpp et ts=4 sw=4:
