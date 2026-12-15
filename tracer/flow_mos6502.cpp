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
namespace mos6502 {

// clang-format off
constexpr FlowRow FLOW_MOS6502[] = {
    FLOWSKIP(0x00, 0x00, F_JUMP, 1),         // BRK: returns past its signature byte
    FLOW1(0x10, 0xE0, F_BRANCH, T_ADDR),     // Bcc
    FLOW1(0x20, 0x00, F_CALL,   T_ADDR),     // JSR abs
    FLOW1(0x40, 0x00, F_RETURN, T_NONE),     // RTI
    FLOW1(0x4C, 0x00, F_JUMP,   T_ADDR),     // JMP abs
    FLOW1(0x60, 0x00, F_RETURN, T_NONE),     // RTS
    FLOW1(0x6C, 0x00, F_JUMP,   T_POINTER),  // JMP (abs)
};

constexpr FlowRow FLOW_G65SC02[] = {
    FLOWSKIP(0x00, 0x00, F_JUMP, 1),         // BRK: returns past its signature byte
    FLOW1(0x10, 0xE0, F_BRANCH, T_ADDR),     // Bcc
    FLOW1(0x20, 0x00, F_CALL,   T_ADDR),     // JSR abs
    FLOW1(0x40, 0x00, F_RETURN, T_NONE),     // RTI
    FLOW1(0x4C, 0x00, F_JUMP,   T_ADDR),     // JMP abs
    FLOW1(0x60, 0x00, F_RETURN, T_NONE),     // RTS
    FLOW1(0x6C, 0x00, F_JUMP,   T_POINTER),  // JMP (abs)
    FLOW1(0x7C, 0x00, F_JUMP,   T_NONE),     // JMP (abs,X)
    FLOW1(0x80, 0x00, F_JUMP,   T_ADDR),     // BRA
};

constexpr FlowRow FLOW_R65C02[] = {
    FLOWSKIP(0x00, 0x00, F_JUMP, 1),         // BRK: returns past its signature byte
    FLOW1(0x0F, 0xF0, F_BRANCH, T_ADDR),     // BBRn/BBSn
    FLOW1(0x10, 0xE0, F_BRANCH, T_ADDR),     // Bcc
    FLOW1(0x20, 0x00, F_CALL,   T_ADDR),     // JSR abs
    FLOW1(0x40, 0x00, F_RETURN, T_NONE),     // RTI
    FLOW1(0x4C, 0x00, F_JUMP,   T_ADDR),     // JMP abs
    FLOW1(0x60, 0x00, F_RETURN, T_NONE),     // RTS
    FLOW1(0x6C, 0x00, F_JUMP,   T_POINTER),  // JMP (abs)
    FLOW1(0x7C, 0x00, F_JUMP,   T_NONE),     // JMP (abs,X)
    FLOW1(0x80, 0x00, F_JUMP,   T_ADDR),     // BRA
};

constexpr FlowRow FLOW_W65C02S[] = {
    FLOWSKIP(0x00, 0x00, F_JUMP, 1),         // BRK: returns past its signature byte
    FLOW1(0x0F, 0xF0, F_BRANCH, T_ADDR),     // BBRn/BBSn
    FLOW1(0x10, 0xE0, F_BRANCH, T_ADDR),     // Bcc
    FLOW1(0x20, 0x00, F_CALL,   T_ADDR),     // JSR abs
    FLOW1(0x40, 0x00, F_RETURN, T_NONE),     // RTI
    FLOW1(0x4C, 0x00, F_JUMP,   T_ADDR),     // JMP abs
    FLOW1(0x60, 0x00, F_RETURN, T_NONE),     // RTS
    FLOW1(0x6C, 0x00, F_JUMP,   T_POINTER),  // JMP (abs)
    FLOW1(0x7C, 0x00, F_JUMP,   T_NONE),     // JMP (abs,X)
    FLOW1(0x80, 0x00, F_JUMP,   T_ADDR),     // BRA
    FLOW1(0xDB, 0x00, F_HALT,   T_NONE),     // STP
};

// JMP [abs] reads a 3-byte pointer, wider than |pointerSize|.
constexpr FlowRow FLOW_W65C816[] = {
    FLOWSKIP(0x00, 0x00, F_JUMP, 1),         // BRK: returns past its signature byte
    FLOW1(0x02, 0x00, F_CALL,   T_NONE),     // COP
    FLOW1(0x10, 0xE0, F_BRANCH, T_ADDR),     // Bcc
    FLOW1(0x20, 0x00, F_CALL,   T_ADDR),     // JSR abs
    FLOW1(0x22, 0x00, F_CALL,   T_ADDR),     // JSL
    FLOW1(0x40, 0x00, F_RETURN, T_NONE),     // RTI
    FLOW1(0x4C, 0x00, F_JUMP,   T_ADDR),     // JMP abs
    FLOW1(0x5C, 0x00, F_JUMP,   T_ADDR),     // JML abs
    FLOW1(0x60, 0x00, F_RETURN, T_NONE),     // RTS
    FLOW1(0x6B, 0x00, F_RETURN, T_NONE),     // RTL
    FLOW1(0x6C, 0x00, F_JUMP,   T_POINTER),  // JMP (abs)
    FLOW1(0x7C, 0x00, F_JUMP,   T_NONE),     // JMP (abs,X)
    FLOW1(0x80, 0x00, F_JUMP,   T_ADDR),     // BRA
    FLOW1(0x82, 0x00, F_JUMP,   T_ADDR),     // BRL
    FLOW1(0xDB, 0x00, F_HALT,   T_NONE),     // STP
    FLOW1(0xDC, 0x00, F_JUMP,   T_NONE),     // JMP [abs]
    FLOW1(0xFC, 0x00, F_CALL,   T_NONE),     // JSR (abs,X)
};

// REP and SEP set the accumulator and index register widths.
constexpr FlowState STATE_W65C816[] = {
    {1, {0xC2}, {0}, 1, 0x20, "longa", "on",  "off", "longa"},  // REP #M
    {1, {0xC2}, {0}, 1, 0x10, "longi", "on",  "off", "longi"},  // REP #X
    {1, {0xE2}, {0}, 1, 0x20, "longa", "off", "off", "longa"},  // SEP #M
    {1, {0xE2}, {0}, 1, 0x10, "longi", "off", "off", "longi"},  // SEP #X
};

constexpr FlowTable TABLES[] = {
    {"6502",    FLOW_ROWS(FLOW_MOS6502), FLOW_NO_PREFIX, "FCB", "FDB", 2, {RESET_VIA(0xFFFC, 2)}},
    {"65SC02",  FLOW_ROWS(FLOW_G65SC02), FLOW_NO_PREFIX, "FCB", "FDB", 2, {RESET_VIA(0xFFFC, 2)}},
    {"65C02",   FLOW_ROWS(FLOW_R65C02),  FLOW_NO_PREFIX, "FCB", "FDB", 2, {RESET_VIA(0xFFFC, 2)}},
    {"W65C02S", FLOW_ROWS(FLOW_W65C02S), FLOW_NO_PREFIX, "FCB", "FDB", 2, {RESET_VIA(0xFFFC, 2)}},
    {"65816",   FLOW_ROWS(FLOW_W65C816), FLOW_NO_PREFIX, "FCB", "FDB", 2,
            {RESET_VIA(0xFFFC, 2)}, 1, ':',
            FLOW_ROWS(STATE_W65C816)},
};
// clang-format on

const FlowTable *searchFlow(const char *cpu) {
    return searchFlowTable(TABLES, TABLES + sizeof(TABLES) / sizeof(TABLES[0]), cpu);
}

}  // namespace mos6502
}  // namespace tracer
}  // namespace libasm

// Local Variables:
// mode: c++
// c-basic-offset: 4
// tab-width: 4
// End:
// vim: set ft=cpp et ts=4 sw=4:
