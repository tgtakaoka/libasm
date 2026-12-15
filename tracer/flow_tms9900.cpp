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
namespace tms9900 {

// clang-format off
constexpr FlowRow FLOW_TMS9900[] = {
    FLOW1(0x045B, 0x0000, F_RETURN, T_NONE),  // RT (B *R11)
    FLOW1(0x0460, 0x0000, F_JUMP,   T_ADDR),  // B @addr
    FLOW1(0x0440, 0x003F, F_JUMP,   T_NONE),  // B
    FLOW1(0x06A0, 0x0000, F_CALL,   T_ADDR),  // BL @addr
    FLOW1(0x0680, 0x003F, F_CALL,   T_NONE),  // BL
    FLOW1(0x0400, 0x003F, F_CALL,   T_NONE),  // BLWP
    FLOW1(0x2C00, 0x03FF, F_CALL,   T_NONE),  // XOP
    FLOW1(0x0380, 0x0000, F_RETURN, T_NONE),  // RTWP
    FLOW1(0x1000, 0x00FF, F_JUMP,   T_ADDR),  // JMP
    FLOW1(0x1100, 0x00FF, F_BRANCH, T_ADDR),  // JLT
    FLOW1(0x1200, 0x01FF, F_BRANCH, T_ADDR),  // JLE/JEQ
    FLOW1(0x1400, 0x03FF, F_BRANCH, T_ADDR),  // JHE/JGT/JNE/JNC
    FLOW1(0x1800, 0x03FF, F_BRANCH, T_ADDR),  // JOC/JNO/JL/JH
    FLOW1(0x1C00, 0x00FF, F_BRANCH, T_ADDR),  // JOP
};

constexpr FlowRow FLOW_TMS99105[] = {
    FLOW1(0x045B, 0x0000, F_RETURN, T_NONE),     // RT (B *R11)
    FLOW1(0x0460, 0x0000, F_JUMP,   T_ADDR),     // B @addr
    FLOW1(0x0440, 0x003F, F_JUMP,   T_NONE),     // B
    FLOW1(0x06A0, 0x0000, F_CALL,   T_ADDR),     // BL @addr
    FLOW1(0x0680, 0x003F, F_CALL,   T_NONE),     // BL
    FLOW1(0x0400, 0x003F, F_CALL,   T_NONE),     // BLWP
    FLOW1(0x2C00, 0x03FF, F_CALL,   T_NONE),     // XOP
    FLOW1(0x0380, 0x0007, F_RETURN, T_NONE),     // RTWP n
    FLOW1(0x1000, 0x00FF, F_JUMP,   T_ADDR),     // JMP
    FLOW1(0x1100, 0x00FF, F_BRANCH, T_ADDR),     // JLT
    FLOW1(0x1200, 0x01FF, F_BRANCH, T_ADDR),     // JLE/JEQ
    FLOW1(0x1400, 0x03FF, F_BRANCH, T_ADDR),     // JHE/JGT/JNE/JNC
    FLOW1(0x1800, 0x03FF, F_BRANCH, T_ADDR),     // JOC/JNO/JL/JH
    FLOW1(0x1C00, 0x00FF, F_BRANCH, T_ADDR),     // JOP
    FLOW1(0x0160, 0x0000, F_JUMP,   T_POINTER),  // BIND @addr
    FLOW1(0x0140, 0x003F, F_JUMP,   T_NONE),     // BIND
    FLOWOPR(0x00B0, 0x000F, F_CALL, 2),          // BLSK Rn,addr
};

// The reset vector is WP, then PC.
constexpr FlowTable TABLES[] = {
    {"9900",  FLOW_ROWS(FLOW_TMS9900),  FLOW_NO_PREFIX, "BYTE", "DATA", 2,
            {RESET_VIA(0x0002, 2)}, 2},
    {"9980",  FLOW_ROWS(FLOW_TMS9900),  FLOW_NO_PREFIX, "BYTE", "DATA", 2,
            {RESET_VIA(0x0002, 2)}, 2},
    {"9995",  FLOW_ROWS(FLOW_TMS9900),  FLOW_NO_PREFIX, "BYTE", "DATA", 2,
            {RESET_VIA(0x0002, 2)}, 2},
    {"99105", FLOW_ROWS(FLOW_TMS99105), FLOW_NO_PREFIX, "BYTE", "DATA", 2,
            {RESET_VIA(0x0002, 2)}, 2},
    {"99110", FLOW_ROWS(FLOW_TMS99105), FLOW_NO_PREFIX, "BYTE", "DATA", 2,
            {RESET_VIA(0x0002, 2)}, 2},
};
// clang-format on

const FlowTable *searchFlow(const char *cpu) {
    return searchFlowTable(TABLES, TABLES + sizeof(TABLES) / sizeof(TABLES[0]), cpu);
}

}  // namespace tms9900
}  // namespace tracer
}  // namespace libasm

// Local Variables:
// mode: c++
// c-basic-offset: 4
// tab-width: 4
// End:
// vim: set ft=cpp et ts=4 sw=4:
