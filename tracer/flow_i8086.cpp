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
namespace i8086 {

// clang-format off
// BOUND is not decoded on the 8086.
constexpr FlowRow FLOW_I8086[] = {
    FLOW1(0x70, 0x0F, F_BRANCH, T_ADDR),            // Jcc rel8
    FLOW1(0xE0, 0x03, F_BRANCH, T_ADDR),            // LOOPNE/LOOPE/LOOP/JCXZ
    FLOW1(0xE8, 0x00, F_CALL,   T_ADDR),            // CALL rel16
    FLOW1(0xE9, 0x00, F_JUMP,   T_ADDR),            // JMP rel16
    FLOW1(0xEB, 0x00, F_JUMP,   T_ADDR),            // JMP rel8
    FLOW1(0xEA, 0x00, F_JUMP,   T_FAR),             // JMPF seg:off
    FLOW1(0x9A, 0x00, F_CALL,   T_FAR),             // CALLF seg:off
    FLOW2(0xFF, 0x00, 0x10, 0xCF, F_CALL, T_NONE),  // CALL/CALLF r/m
    FLOW2(0xFF, 0x00, 0x20, 0xCF, F_JUMP, T_NONE),  // JMP/JMPF r/m
    FLOW1(0xC2, 0x01, F_RETURN, T_NONE),            // RET [n]
    FLOW1(0xCA, 0x01, F_RETURN, T_NONE),            // RETF [n]
    FLOW1(0xCF, 0x00, F_RETURN, T_NONE),            // IRET
    FLOW1(0xCC, 0x01, F_CALL,   T_NONE),            // INT 3/INT n
    FLOW1(0xCE, 0x00, F_CALL,   T_NONE),            // INTO
    FLOW1(0x62, 0x00, F_CALL,   T_NONE),            // BOUND (INT 5 when out of range)
    FLOW1(0xF4, 0x00, F_HALT,   T_NONE),            // HLT
};

constexpr FlowRow FLOW_I80386[] = {
    FLOW1(0x70, 0x0F, F_BRANCH, T_ADDR),            // Jcc rel8
    FLOW2(0x0F, 0x00, 0x80, 0x0F, F_BRANCH, T_ADDR),  // Jcc rel16/rel32
    FLOW1(0xE0, 0x03, F_BRANCH, T_ADDR),            // LOOPNE/LOOPE/LOOP/JCXZ/JECXZ
    FLOW1(0xE8, 0x00, F_CALL,   T_ADDR),            // CALL rel16/rel32
    FLOW1(0xE9, 0x00, F_JUMP,   T_ADDR),            // JMP rel16/rel32
    FLOW1(0xEB, 0x00, F_JUMP,   T_ADDR),            // JMP rel8
    FLOW1(0xEA, 0x00, F_JUMP,   T_FAR),             // JMPF seg:off
    FLOW1(0x9A, 0x00, F_CALL,   T_FAR),             // CALLF seg:off
    FLOW2(0xFF, 0x00, 0x10, 0xCF, F_CALL, T_NONE),  // CALL/CALLF r/m
    FLOW2(0xFF, 0x00, 0x20, 0xCF, F_JUMP, T_NONE),  // JMP/JMPF r/m
    FLOW1(0xC2, 0x01, F_RETURN, T_NONE),            // RET [n]
    FLOW1(0xCA, 0x01, F_RETURN, T_NONE),            // RETF [n]
    FLOW1(0xCF, 0x00, F_RETURN, T_NONE),            // IRET/IRETD
    FLOW1(0xCC, 0x01, F_CALL,   T_NONE),            // INT 3/INT n
    FLOW1(0xCE, 0x00, F_CALL,   T_NONE),            // INTO
    FLOW1(0x62, 0x00, F_CALL,   T_NONE),            // BOUND (INT 5 when out of range)
    FLOW1(0xF4, 0x00, F_HALT,   T_NONE),            // HLT
};

constexpr FlowRow FLOW_V30[] = {
    FLOW1(0x70, 0x0F, F_BRANCH, T_ADDR),            // Jcc rel8
    FLOW1(0xE0, 0x03, F_BRANCH, T_ADDR),            // LOOPNE/LOOPE/LOOP/JCXZ
    FLOW1(0xE8, 0x00, F_CALL,   T_ADDR),            // CALL rel16
    FLOW1(0xE9, 0x00, F_JUMP,   T_ADDR),            // JMP rel16
    FLOW1(0xEB, 0x00, F_JUMP,   T_ADDR),            // JMP rel8
    FLOW1(0xEA, 0x00, F_JUMP,   T_FAR),             // JMPF seg:off
    FLOW1(0x9A, 0x00, F_CALL,   T_FAR),             // CALLF seg:off
    FLOW2(0xFF, 0x00, 0x10, 0xCF, F_CALL, T_NONE),  // CALL/CALLF r/m
    FLOW2(0xFF, 0x00, 0x20, 0xCF, F_JUMP, T_NONE),  // JMP/JMPF r/m
    FLOW1(0xC2, 0x01, F_RETURN, T_NONE),            // RET [n]
    FLOW1(0xCA, 0x01, F_RETURN, T_NONE),            // RETF [n]
    FLOW1(0xCF, 0x00, F_RETURN, T_NONE),            // IRET
    FLOW1(0xCC, 0x01, F_CALL,   T_NONE),            // INT 3/INT n
    FLOW1(0xCE, 0x00, F_CALL,   T_NONE),            // INTO
    FLOW1(0x62, 0x00, F_CALL,   T_NONE),            // BOUND (INT 5 when out of range)
    FLOW1(0xF4, 0x00, F_HALT,   T_NONE),            // HLT
    FLOW2(0x0F, 0x00, 0xFF, 0x00, F_CALL, T_NONE),  // BRKEM n
};

// BRKXA and RETXA jump through an interrupt vector and push nothing.
constexpr FlowRow FLOW_V33[] = {
    FLOW1(0x70, 0x0F, F_BRANCH, T_ADDR),            // Jcc rel8
    FLOW1(0xE0, 0x03, F_BRANCH, T_ADDR),            // LOOPNE/LOOPE/LOOP/JCXZ
    FLOW1(0xE8, 0x00, F_CALL,   T_ADDR),            // CALL rel16
    FLOW1(0xE9, 0x00, F_JUMP,   T_ADDR),            // JMP rel16
    FLOW1(0xEB, 0x00, F_JUMP,   T_ADDR),            // JMP rel8
    FLOW1(0xEA, 0x00, F_JUMP,   T_FAR),             // JMPF seg:off
    FLOW1(0x9A, 0x00, F_CALL,   T_FAR),             // CALLF seg:off
    FLOW2(0xFF, 0x00, 0x10, 0xCF, F_CALL, T_NONE),  // CALL/CALLF r/m
    FLOW2(0xFF, 0x00, 0x20, 0xCF, F_JUMP, T_NONE),  // JMP/JMPF r/m
    FLOW1(0xC2, 0x01, F_RETURN, T_NONE),            // RET [n]
    FLOW1(0xCA, 0x01, F_RETURN, T_NONE),            // RETF [n]
    FLOW1(0xCF, 0x00, F_RETURN, T_NONE),            // IRET
    FLOW1(0xCC, 0x01, F_CALL,   T_NONE),            // INT 3/INT n
    FLOW1(0xCE, 0x00, F_CALL,   T_NONE),            // INTO
    FLOW1(0x62, 0x00, F_CALL,   T_NONE),            // BOUND (INT 5 when out of range)
    FLOW1(0xF4, 0x00, F_HALT,   T_NONE),            // HLT
    FLOW2(0x0F, 0x00, 0xE0, 0x00, F_JUMP, T_NONE),  // BRKXA n
    FLOW2(0x0F, 0x00, 0xF0, 0x00, F_JUMP, T_NONE),  // RETXA n
};

constexpr FlowRow FLOW_V35[] = {
    FLOW1(0x70, 0x0F, F_BRANCH, T_ADDR),            // Jcc rel8
    FLOW1(0xE0, 0x03, F_BRANCH, T_ADDR),            // LOOPNE/LOOPE/LOOP/JCXZ
    FLOW1(0xE8, 0x00, F_CALL,   T_ADDR),            // CALL rel16
    FLOW1(0xE9, 0x00, F_JUMP,   T_ADDR),            // JMP rel16
    FLOW1(0xEB, 0x00, F_JUMP,   T_ADDR),            // JMP rel8
    FLOW1(0xEA, 0x00, F_JUMP,   T_FAR),             // JMPF seg:off
    FLOW1(0x9A, 0x00, F_CALL,   T_FAR),             // CALLF seg:off
    FLOW2(0xFF, 0x00, 0x10, 0xCF, F_CALL, T_NONE),  // CALL/CALLF r/m
    FLOW2(0xFF, 0x00, 0x20, 0xCF, F_JUMP, T_NONE),  // JMP/JMPF r/m
    FLOW1(0xC2, 0x01, F_RETURN, T_NONE),            // RET [n]
    FLOW1(0xCA, 0x01, F_RETURN, T_NONE),            // RETF [n]
    FLOW1(0xCF, 0x00, F_RETURN, T_NONE),            // IRET
    FLOW1(0xCC, 0x01, F_CALL,   T_NONE),            // INT 3/INT n
    FLOW1(0xCE, 0x00, F_CALL,   T_NONE),            // INTO
    FLOW1(0x62, 0x00, F_CALL,   T_NONE),            // BOUND (INT 5 when out of range)
    FLOW1(0xF4, 0x00, F_HALT,   T_NONE),            // HLT
    FLOW2(0x0F, 0x00, 0x9C, 0x00, F_BRANCH, T_ADDR),  // BTCLR sfr,bit,rel8
    FLOW2(0x0F, 0x00, 0x91, 0x00, F_RETURN, T_NONE),  // RETRBI
    FLOW3(0x0F, 0x00, 0x2D, 0x00, 0xC0, 0x07, F_CALL, T_NONE),  // BRKCS reg
    FLOW3(0x0F, 0x00, 0x94, 0x00, 0xF8, 0x07, F_CALL, T_NONE),  // TSKSW reg
};

// Segment overrides, LOCK and REP; the i80386 adds FS/GS and the operand and
// address size prefixes, the V series REPNC/REPC.
constexpr uint32_t PREFIX_I8086[] = {0x26, 0x2E, 0x36, 0x3E, 0xF0, 0xF2, 0xF3};
constexpr uint32_t PREFIX_I80386[] = {
    0x26, 0x2E, 0x36, 0x3E, 0x64, 0x65, 0x66, 0x67, 0xF0, 0xF2, 0xF3};
constexpr uint32_t PREFIX_V30[] = {0x26, 0x2E, 0x36, 0x3E, 0x64, 0x65, 0xF0, 0xF2, 0xF3};

// A 24-bit or 32-bit CPU starts in real mode at the top of its address space,
// where a PC has a copy of the ROM below 1 MB.
constexpr FlowTable TABLES[] = {
    {"8086",  FLOW_ROWS(FLOW_I8086),  FLOW_ROWS(PREFIX_I8086),  "DB", "DW", 2, {RESET_AT(-16)}},
    {"80186", FLOW_ROWS(FLOW_I8086),  FLOW_ROWS(PREFIX_I8086),  "DB", "DW", 2, {RESET_AT(-16)}},
    {"80286", FLOW_ROWS(FLOW_I8086),  FLOW_ROWS(PREFIX_I8086),  "DB", "DW", 2,
            {RESET_AT(-16), RESET_AT(0xFFFF0)}},
    {"80386", FLOW_ROWS(FLOW_I80386), FLOW_ROWS(PREFIX_I80386), "DB", "DD", 4,
            {RESET_AT(-16), RESET_AT(0xFFFF0)}},
    {"80486", FLOW_ROWS(FLOW_I80386), FLOW_ROWS(PREFIX_I80386), "DB", "DD", 4,
            {RESET_AT(-16), RESET_AT(0xFFFF0)}},
    {"V30",   FLOW_ROWS(FLOW_V30),    FLOW_ROWS(PREFIX_V30),    "DB", "DW", 2, {RESET_AT(-16)}},
    {"V33",   FLOW_ROWS(FLOW_V33),    FLOW_ROWS(PREFIX_V30),    "DB", "DW", 2, {RESET_AT(-16)}},
    {"V35",   FLOW_ROWS(FLOW_V35),    FLOW_ROWS(PREFIX_V30),    "DB", "DW", 2, {RESET_AT(-16)}},
};
// clang-format on

const FlowTable *searchFlow(const char *cpu) {
    return searchFlowTable(TABLES, TABLES + sizeof(TABLES) / sizeof(TABLES[0]), cpu);
}

}  // namespace i8086
}  // namespace tracer
}  // namespace libasm

// Local Variables:
// mode: c++
// c-basic-offset: 4
// tab-width: 4
// End:
// vim: set ft=cpp et ts=4 sw=4:
