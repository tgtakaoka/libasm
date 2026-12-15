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
namespace pdp11 {

// clang-format off
constexpr FlowRow FLOW_PDP11[] = {
    FLOW1(0000000, 0000000, F_HALT,   T_NONE),     // HALT
    FLOW1(0000002, 0000000, F_RETURN, T_NONE),     // RTI
    FLOW1(0000003, 0000000, F_CALL,   T_NONE),     // BPT
    FLOW1(0000004, 0000000, F_CALL,   T_NONE),     // IOT
    FLOW1(0000006, 0000000, F_RETURN, T_NONE),     // RTT
    FLOW1(0000137, 0000000, F_JUMP,   T_ADDR),     // JMP @#addr
    FLOW1(0000167, 0000000, F_JUMP,   T_ADDR),     // JMP addr
    FLOW1(0000177, 0000000, F_JUMP,   T_POINTER),  // JMP @addr
    FLOW1(0000100, 0000077, F_JUMP,   T_NONE),     // JMP
    FLOW1(0000200, 0000007, F_RETURN, T_NONE),     // RTS
    FLOW1(0000400, 0000377, F_JUMP,   T_ADDR),     // BR
    FLOW1(0001000, 0000777, F_BRANCH, T_ADDR),     // BNE/BEQ
    FLOW1(0002000, 0001777, F_BRANCH, T_ADDR),     // BGE/BLT/BGT/BLE
    FLOW1(0100000, 0003777, F_BRANCH, T_ADDR),     // BPL/BMI/BHI/BLOS/BVC/BVS/BCC/BCS
    FLOW1(0004037, 0000700, F_CALL,   T_ADDR),     // JSR Rn,@#addr
    FLOW1(0004067, 0000700, F_CALL,   T_ADDR),     // JSR Rn,addr
    FLOW1(0004077, 0000700, F_CALL,   T_POINTER),  // JSR Rn,@addr
    FLOW1(0004000, 0000777, F_CALL,   T_NONE),     // JSR
    FLOW1(0077000, 0000777, F_BRANCH, T_ADDR),     // SOB
    FLOW1(0104000, 0000377, F_CALL,   T_NONE),     // EMT
    FLOW1(0104400, 0000377, F_CALL,   T_NONE),     // TRAP
    FLOW1(0012607, 0000000, F_RETURN, T_NONE),     // MOV (SP)+,PC
    FLOW1(0010007, 0007700, F_JUMP,   T_NONE),     // MOV src,PC
    FLOW1(0060007, 0007700, F_JUMP,   T_NONE),     // ADD src,PC
    FLOW1(0160007, 0007700, F_JUMP,   T_NONE),     // SUB src,PC
    FLOW1(0006400, 0000077, F_RETURN, T_NONE),     // MARK (J11)
    FLOW1(0007000, 0000077, F_CALL,   T_NONE),     // CSM (J11)
};

// The power-up mode selects the start address: 173000 for a boot ROM, or the
// power-fail vector of the DCJ11.
constexpr FlowTable TABLES[] = {
    {"J11", FLOW_ROWS(FLOW_PDP11), FLOW_NO_PREFIX, ".BYTE", ".WORD", 2,
            {RESET_AT(0173000), RESET_VIA(0024, 2)}, 2},
    {"T11", FLOW_ROWS(FLOW_PDP11), FLOW_NO_PREFIX, ".BYTE", ".WORD", 2, {RESET_AT(0173000)}, 2},
};
// clang-format on

const FlowTable *searchFlow(const char *cpu) {
    return searchFlowTable(TABLES, TABLES + sizeof(TABLES) / sizeof(TABLES[0]), cpu);
}

}  // namespace pdp11
}  // namespace tracer
}  // namespace libasm

// Local Variables:
// mode: c++
// c-basic-offset: 4
// tab-width: 4
// End:
// vim: set ft=cpp et ts=4 sw=4:
