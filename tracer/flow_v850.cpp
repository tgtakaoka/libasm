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
namespace v850 {

// clang-format off
// Units are halfwords; a 32-bit instruction is its first halfword, then its
// second.
constexpr FlowRow FLOW_V850[] = {
    FLOW1(0x007F, 0x0000, F_RETURN, T_NONE),  // JMP [lp]
    FLOW1(0x0060, 0x001F, F_JUMP,   T_NONE),  // JMP [reg1]
    FLOW1(0x0585, 0xF870, F_JUMP,   T_ADDR),  // BR disp9
    FLOW1(0x0580, 0xF87F, F_BRANCH, T_ADDR),  // Bcond disp9
    FLOW2(0x0780, 0x003F, 0x0000, 0xFFFE, F_JUMP, T_ADDR),  // JR disp22
    FLOW2(0x0780, 0xF83F, 0x0000, 0xFFFE, F_CALL, T_ADDR),  // JARL disp22, reg2
    // TRAP vectors 0-15 go to 0x40 and 16-31 to 0x50.
    {2, F_CALL, T_OPCODE, 0, 0, 0x40, {0x07E0, 0x0100}, {0x000F, 0x0000}},  // TRAP 0-15
    {2, F_CALL, T_OPCODE, 0, 0, 0x50, {0x07F0, 0x0100}, {0x000F, 0x0000}},  // TRAP 16-31
    FLOW2(0x07E0, 0x0000, 0x0140, 0x0000, F_RETURN, T_NONE),  // RETI
};

constexpr FlowRow FLOW_V850E[] = {
    FLOW1(0x007F, 0x0000, F_RETURN, T_NONE),  // JMP [lp]
    FLOW1(0x0060, 0x001F, F_JUMP,   T_NONE),  // JMP [reg1]
    FLOW1(0x0040, 0x001F, F_JUMP,   T_NONE),  // SWITCH reg1
    FLOW1(0x0200, 0x003F, F_CALL,   T_NONE),  // CALLT imm6
    FLOW1(0x0585, 0xF870, F_JUMP,   T_ADDR),  // BR disp9
    FLOW1(0x0580, 0xF87F, F_BRANCH, T_ADDR),  // Bcond disp9
    FLOW2(0x0780, 0x003F, 0x0000, 0xFFFE, F_JUMP, T_ADDR),  // JR disp22
    FLOW2(0x0780, 0xF83F, 0x0000, 0xFFFE, F_CALL, T_ADDR),  // JARL disp22, reg2
    // TRAP vectors 0-15 go to 0x40 and 16-31 to 0x50.
    {2, F_CALL, T_OPCODE, 0, 0, 0x40, {0x07E0, 0x0100}, {0x000F, 0x0000}},  // TRAP 0-15
    {2, F_CALL, T_OPCODE, 0, 0, 0x50, {0x07F0, 0x0100}, {0x000F, 0x0000}},  // TRAP 16-31
    FLOW2(0x07E0, 0x0000, 0x0140, 0x0000, F_RETURN, T_NONE),  // RETI
    FLOW2(0x07E0, 0x0000, 0x0144, 0x0000, F_RETURN, T_NONE),  // CTRET
    FLOW2(0x0640, 0x003F, 0x0000, 0xFFE0, F_NEXT,   T_NONE),  // DISPOSE imm5, list
    FLOW2(0x0640, 0x003F, 0x0000, 0xFFFF, F_RETURN, T_NONE),  // DISPOSE imm5, list, [reg1]
};

constexpr FlowTable TABLES[] = {
    {"V850",  FLOW_ROWS(FLOW_V850),  FLOW_NO_PREFIX, ".byte", ".word", 4,
            {RESET_AT(0x00000000)}, 4},
    {"V850E", FLOW_ROWS(FLOW_V850E), FLOW_NO_PREFIX, ".byte", ".word", 4,
            {RESET_AT(0x00000000)}, 4},
};
// clang-format on

const FlowTable *searchFlow(const char *cpu) {
    return searchFlowTable(TABLES, TABLES + sizeof(TABLES) / sizeof(TABLES[0]), cpu);
}

}  // namespace v850
}  // namespace tracer
}  // namespace libasm

// Local Variables:
// mode: c++
// c-basic-offset: 4
// tab-width: 4
// End:
// vim: set ft=cpp et ts=4 sw=4:
