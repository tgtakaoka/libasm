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
namespace z8 {

// clang-format off
constexpr FlowRow FLOW_Z8[] = {
    FLOW1(0x8D, 0x00, F_JUMP,   T_ADDR),  // JP DA
    FLOW1(0x0D, 0x00, F_NEXT,   T_NONE),  // JP F,DA: never
    FLOW1(0x0D, 0xF0, F_BRANCH, T_ADDR),  // JP cc,DA
    FLOW1(0x30, 0x00, F_JUMP,   T_NONE),  // JP @IRR
    FLOW1(0x8B, 0x00, F_JUMP,   T_ADDR),  // JR RA
    FLOW1(0x0B, 0x00, F_NEXT,   T_NONE),  // JR F,RA: never
    FLOW1(0x0B, 0xF0, F_BRANCH, T_ADDR),  // JR cc,RA
    FLOW1(0x0A, 0xF0, F_BRANCH, T_ADDR),  // DJNZ r,RA
    FLOW1(0xD6, 0x00, F_CALL,   T_ADDR),  // CALL DA
    FLOW1(0xD4, 0x00, F_CALL,   T_NONE),  // CALL @IRR
    FLOW1(0xAF, 0x00, F_RETURN, T_NONE),  // RET
    FLOW1(0xBF, 0x00, F_RETURN, T_NONE),  // IRET
    FLOW1(0x7F, 0x00, F_HALT,   T_NONE),  // HALT (Z86C)
};

constexpr FlowRow FLOW_SUPER8[] = {
    FLOW1(0x8D, 0x00, F_JUMP,   T_ADDR),  // JP DA
    FLOW1(0x0D, 0x00, F_NEXT,   T_NONE),  // JP F,DA: never
    FLOW1(0x0D, 0xF0, F_BRANCH, T_ADDR),  // JP cc,DA
    FLOW1(0x30, 0x00, F_JUMP,   T_NONE),  // JP @IRR
    FLOW1(0x8B, 0x00, F_JUMP,   T_ADDR),  // JR RA
    FLOW1(0x0B, 0x00, F_NEXT,   T_NONE),  // JR F,RA: never
    FLOW1(0x0B, 0xF0, F_BRANCH, T_ADDR),  // JR cc,RA
    FLOW1(0x0A, 0xF0, F_BRANCH, T_ADDR),  // DJNZ r,RA
    FLOW1(0x37, 0x00, F_BRANCH, T_ADDR),  // BTJRF, BTJRT
    FLOW1(0xC2, 0x00, F_BRANCH, T_ADDR),  // CPIJE
    FLOW1(0xD2, 0x00, F_BRANCH, T_ADDR),  // CPIJNE
    FLOW1(0xF6, 0x00, F_CALL,   T_ADDR),  // CALL DA
    FLOW1(0xF4, 0x00, F_CALL,   T_NONE),  // CALL @IRR
    FLOW1(0xD4, 0x00, F_CALL,   T_NONE),  // CALL #IA
    FLOW1(0xAF, 0x00, F_RETURN, T_NONE),  // RET
    FLOW1(0xBF, 0x00, F_RETURN, T_NONE),  // IRET
    FLOW1(0x0F, 0x00, F_JUMP,   T_NONE),  // NEXT
    FLOW1(0x1F, 0x00, F_JUMP,   T_NONE),  // ENTER
    FLOW1(0x2F, 0x00, F_JUMP,   T_NONE),  // EXIT
};

constexpr FlowTable TABLES[] = {
    {"Z8",   FLOW_ROWS(FLOW_Z8),     FLOW_NO_PREFIX, "DB", "DW", 2, {RESET_AT(0x000C)}},
    {"Z86C", FLOW_ROWS(FLOW_Z8),     FLOW_NO_PREFIX, "DB", "DW", 2, {RESET_AT(0x000C)}},
    {"Z88",  FLOW_ROWS(FLOW_SUPER8), FLOW_NO_PREFIX, "DB", "DW", 2, {RESET_AT(0x0020)}},
};
// clang-format on

const FlowTable *searchFlow(const char *cpu) {
    return searchFlowTable(TABLES, TABLES + sizeof(TABLES) / sizeof(TABLES[0]), cpu);
}

}  // namespace z8
}  // namespace tracer
}  // namespace libasm

// Local Variables:
// mode: c++
// c-basic-offset: 4
// tab-width: 4
// End:
// vim: set ft=cpp et ts=4 sw=4:
