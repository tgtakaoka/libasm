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
namespace cp1600 {

// clang-format off
constexpr FlowRow FLOW_CP1600[] = {
    FLOW1(00000, 00000, F_HALT,   T_NONE),       // HLT
    FLOW1(00066, 00001, F_CALL,   T_NONE),       // SIN
    FLOW2(00004, 00000, 01400, 00374, F_JUMP, T_ADDR),  // J
    FLOW2(00004, 00000, 01401, 00374, F_JUMP, T_ADDR),  // JE
    FLOW2(00004, 00000, 01402, 00374, F_JUMP, T_ADDR),  // JD
    FLOW2(00004, 00000, 00000, 01774, F_CALL, T_ADDR),  // JSR
    FLOW2(00004, 00000, 00001, 01774, F_CALL, T_ADDR),  // JSRE
    FLOW2(00004, 00000, 00002, 01774, F_CALL, T_ADDR),  // JSRD
    FLOW1(01010, 00040, F_NEXT,   T_NONE),       // NOPP
    FLOW1(01000, 00040, F_JUMP,   T_ADDR),       // B
    FLOW1(01000, 00077, F_BRANCH, T_ADDR),       // Bcc/BEXT
    FLOWSKIP(00017, 00000, F_JUMP, 1),           // INCR R7: skips one word
    FLOW1(00027, 00010, F_JUMP,   T_NONE),       // DECR/COMR R7
    FLOW1(00047, 00010, F_JUMP,   T_NONE),       // NEGR/ADCR R7
    FLOW1(00277, 00000, F_NEXT,   T_NONE),       // TSTR R7
    FLOW1(00207, 00070, F_JUMP,   T_NONE),       // JR (MOVR Rs,R7)
    FLOW1(00307, 00070, F_JUMP,   T_NONE),       // ADDR Rs,R7
    FLOW1(00407, 00070, F_JUMP,   T_NONE),       // SUBR Rs,R7
    FLOW1(00607, 00070, F_JUMP,   T_NONE),       // ANDR Rs,R7
    FLOW1(00707, 00070, F_JUMP,   T_NONE),       // XORR Rs,R7
    FLOW1(01207, 00000, F_JUMP,   T_POINTER),    // MVI addr,R7
    FLOW1(01267, 00000, F_RETURN, T_NONE),       // PULR R7
    FLOW1(01207, 00070, F_JUMP,   T_NONE),       // MVI@ Rs,R7 / MVII #imm,R7
    FLOW1(01307, 00070, F_JUMP,   T_NONE),       // ADD/ADD@/ADDI ..,R7
    FLOW1(01407, 00070, F_JUMP,   T_NONE),       // SUB/SUB@/SUBI ..,R7
    FLOW1(01607, 00070, F_JUMP,   T_NONE),       // AND/AND@/ANDI ..,R7
    FLOW1(01707, 00070, F_JUMP,   T_NONE),       // XOR/XOR@/XORI ..,R7
};

constexpr uint32_t PREFIX_CP1600[] = {
    00001,  // SDBD
};

// The system puts the reset address on the bus, commonly 1000H.
constexpr FlowTable TABLES[] = {
    {"CP1600", FLOW_ROWS(FLOW_CP1600), FLOW_ROWS(PREFIX_CP1600), "WORD", "WORD", 2,
            {RESET_AT(0x1000)}},
};
// clang-format on

const FlowTable *searchFlow(const char *cpu) {
    return searchFlowTable(TABLES, TABLES + sizeof(TABLES) / sizeof(TABLES[0]), cpu);
}

}  // namespace cp1600
}  // namespace tracer
}  // namespace libasm

// Local Variables:
// mode: c++
// c-basic-offset: 4
// tab-width: 4
// End:
// vim: set ft=cpp et ts=4 sw=4:
