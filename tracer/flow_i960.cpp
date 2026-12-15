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
namespace i960 {

// clang-format off
constexpr FlowRow FLOW_I960[] = {
    FLOW1(0x08000000, 0x00FFFFFF, F_JUMP,   T_ADDR),  // B targ
    FLOW1(0x09000000, 0x00FFFFFF, F_CALL,   T_ADDR),  // CALL targ
    FLOW1(0x0A000000, 0x00FFFFFF, F_RETURN, T_NONE),  // RET
    FLOW1(0x0B000000, 0x00FFFFFF, F_CALL,   T_ADDR),  // BAL targ
    FLOW1(0x10000000, 0x07FFFFFF, F_BRANCH, T_ADDR),  // Bcc targ
    FLOW1(0x18000000, 0x07FFFFFF, F_CALL,   T_NONE),  // FAULTcc
    // An integer compare never leaves the condition code unordered.
    FLOW1(0x38000000, 0x00FFFFFF, F_NEXT,   T_NONE),  // CMPIBNO src1, src2, targ
    FLOW1(0x3F000000, 0x00FFFFFF, F_JUMP,   T_ADDR),  // CMPIBO src1, src2, targ
    FLOW1(0x30000000, 0x0FFFFFFF, F_BRANCH, T_ADDR),  // BBC/BBS/CMPOBcc/CMPIBcc src1, src2, targ
    FLOW1(0x66003000, 0x0000081F, F_CALL,   T_NONE),  // CALLS src1
    FLOW1(0x84000000, 0x00FFFFFF, F_JUMP,   T_ADDR),  // BX efa
    FLOW1(0x85000000, 0x00FFFFFF, F_CALL,   T_ADDR),  // BALX efa, dst
    FLOW1(0x86000000, 0x00FFFFFF, F_CALL,   T_ADDR),  // CALLX efa
};

// The fourth check-sum word is the first instruction pointer.
constexpr FlowTable TABLES[] = {
    {"80960", FLOW_ROWS(FLOW_I960), FLOW_NO_PREFIX, ".byte", ".word", 4,
            {RESET_VIA(0x0000000C, 4)}, 4},
};
// clang-format on

const FlowTable *searchFlow(const char *cpu) {
    return searchFlowTable(TABLES, TABLES + sizeof(TABLES) / sizeof(TABLES[0]), cpu);
}

}  // namespace i960
}  // namespace tracer
}  // namespace libasm

// Local Variables:
// mode: c++
// c-basic-offset: 4
// tab-width: 4
// End:
// vim: set ft=cpp et ts=4 sw=4:
