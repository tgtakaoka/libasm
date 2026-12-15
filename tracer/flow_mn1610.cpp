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
namespace mn1610 {

// clang-format off
constexpr FlowRow FLOW_MN1610[] = {
    FLOW1(0x2000, 0x0000, F_HALT,   T_NONE),     // H
    FLOW1(0x2003, 0x0000, F_RETURN, T_NONE),     // RET
    FLOW1(0x2004, 0x0003, F_RETURN, T_NONE),     // LPSW
    FLOW1(0xC700, 0x08FF, F_JUMP,   T_ADDR),     // B addr
    FLOW1(0xD700, 0x08FF, F_JUMP,   T_POINTER),  // B (addr)
    FLOW1(0xC700, 0x38FF, F_JUMP,   T_NONE),     // B indexed
    FLOW1(0x8700, 0x08FF, F_CALL,   T_ADDR),     // BAL addr
    FLOW1(0x9700, 0x08FF, F_CALL,   T_POINTER),  // BAL (addr)
    FLOW1(0x8700, 0x38FF, F_CALL,   T_NONE),     // BAL indexed
    FLOWSKIP(0x8600, 0x78FF, F_BRANCH, 0),       // DMS/IMS
    FLOW1(0x2607, 0x0000, F_JUMP,   T_ADDR),     // BD (MN1613)
    FLOW1(0x2617, 0x0000, F_CALL,   T_ADDR),     // BALD (MN1613)
    FLOW1(0x270F, 0x0000, F_JUMP,   T_NONE),     // BL (MN1613)
    FLOW1(0x271F, 0x0000, F_CALL,   T_NONE),     // BALL (MN1613)
    FLOW1(0x2704, 0x0003, F_JUMP,   T_NONE),     // BR (MN1613)
    FLOW1(0x2714, 0x0003, F_CALL,   T_NONE),     // BALR (MN1613)
    FLOW1(0x3F07, 0x0000, F_RETURN, T_NONE),     // RETL (MN1613)
    FLOW1(0x2708, 0x00F7, F_NEXT,   T_NONE),     // LD/STD (MN1613)
    FLOW1(0x3F00, 0x00FF, F_NEXT,   T_NONE),     // BLK/SRBT/SETH/DEBP/CPYH (MN1613)
    FLOW1(0x2008, 0x0707, F_NEXT,   T_NONE),     // SR/SL: no skip
    FLOW1(0x2800, 0x070F, F_NEXT,   T_NONE),     // TBIT: no skip
    FLOW1(0x3000, 0x0F0F, F_NEXT,   T_NONE),     // RBIT/SBIT: no skip
    FLOW1(0x4000, 0x3F0F, F_NEXT,   T_NONE),     // SI..MV: no skip
    FLOW1(0x1700, 0x080F, F_NEXT,   T_NONE),     // TRST/TSET/FLT/FIX/NEG: no skip
    FLOWSKIP(0x2018, 0x0707, F_JUMP, 0),         // SR/SL ,SKP
    FLOWSKIP(0x2810, 0x070F, F_JUMP, 0),         // TBIT ,SKP
    FLOWSKIP(0x3010, 0x0F0F, F_JUMP, 0),         // RBIT/SBIT ,SKP
    FLOWSKIP(0x4010, 0x3F0F, F_JUMP, 0),         // SI..MV ,SKP
    FLOWSKIP(0x1710, 0x080F, F_JUMP, 0),         // TRST/TSET/FLT/FIX/NEG ,SKP
    FLOWSKIP(0x2008, 0x07F7, F_BRANCH, 0),       // SR/SL ,cond
    FLOWSKIP(0x2800, 0x07FF, F_BRANCH, 0),       // TBIT ,cond
    FLOWSKIP(0x3000, 0x0FFF, F_BRANCH, 0),       // RBIT/SBIT ,cond
    FLOWSKIP(0x4000, 0x3FFF, F_BRANCH, 0),       // SI..MV ,cond
    FLOWSKIP(0x1700, 0x08FF, F_BRANCH, 0),       // TRST/TSET/FLT/FIX/NEG ,cond
};

// The reset PSW is STR at 0108H and IC at 0109H.
constexpr FlowTable TABLES[] = {
    {"MN1610",  FLOW_ROWS(FLOW_MN1610), FLOW_NO_PREFIX, "DC", "DC", 2, {RESET_VIA(0x0109, 2)}},
    {"MN1613",  FLOW_ROWS(FLOW_MN1610), FLOW_NO_PREFIX, "DC", "DC", 2, {RESET_VIA(0x0109, 2)}},
    {"MN1613A", FLOW_ROWS(FLOW_MN1610), FLOW_NO_PREFIX, "DC", "DC", 2, {RESET_VIA(0x0109, 2)}},
};
// clang-format on

const FlowTable *searchFlow(const char *cpu) {
    return searchFlowTable(TABLES, TABLES + sizeof(TABLES) / sizeof(TABLES[0]), cpu);
}

}  // namespace mn1610
}  // namespace tracer
}  // namespace libasm

// Local Variables:
// mode: c++
// c-basic-offset: 4
// tab-width: 4
// End:
// vim: set ft=cpp et ts=4 sw=4:
