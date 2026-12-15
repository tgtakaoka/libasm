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
namespace pdp8 {

// clang-format off
constexpr FlowRow FLOW_IM6100[] = {
    FLOWSKIP(02000, 00777, F_BRANCH, 1),        // ISZ
    FLOWADDR(04000, 00377, F_CALL, 1),          // JMS: runs from addr+1
    FLOW1(04400, 00377, F_CALL,   T_NONE),      // JMS I
    FLOW1(05000, 00377, F_JUMP,   T_ADDR),      // JMP
    FLOW1(05410, 00007, F_JUMP,   T_NONE),      // JMP I auto-index
    FLOW1(05400, 00377, F_JUMP,   T_POINTER),   // JMP I
    FLOW1(07402, 00204, F_HALT,   T_NONE),      // HLT
    FLOW1(07400, 00206, F_NEXT,   T_NONE),      // NOP/CLA/OSR group 2
    FLOWSKIP(07410, 00206, F_JUMP, 1),          // SKP
    FLOWSKIP(07400, 00376, F_BRANCH, 1),        // SMA/SZA/SNL/SPA/SNA/SZL
    FLOWSKIP(06000, 00000, F_BRANCH, 1),        // SKON
    FLOWSKIP(06003, 00000, F_BRANCH, 1),        // SRQ
    FLOWSKIP(06006, 00000, F_BRANCH, 1),        // SGT
};

constexpr FlowRow FLOW_HD6120[] = {
    FLOWSKIP(02000, 00777, F_BRANCH, 1),        // ISZ
    FLOWADDR(04000, 00377, F_CALL, 1),          // JMS: runs from addr+1
    FLOW1(04400, 00377, F_CALL,   T_NONE),      // JMS I
    FLOW1(05000, 00377, F_JUMP,   T_ADDR),      // JMP
    FLOW1(05410, 00007, F_JUMP,   T_NONE),      // JMP I auto-index
    FLOW1(05400, 00377, F_JUMP,   T_POINTER),   // JMP I
    FLOW1(07402, 00204, F_HALT,   T_NONE),      // HLT
    FLOW1(07400, 00206, F_NEXT,   T_NONE),      // NOP/CLA/OSR group 2
    FLOWSKIP(07410, 00206, F_JUMP, 1),          // SKP
    FLOWSKIP(07400, 00376, F_BRANCH, 1),        // SMA/SZA/SNL/SPA/SNA/SZL
    FLOWSKIP(06000, 00000, F_BRANCH, 1),        // SKON
    FLOWSKIP(06003, 00000, F_BRANCH, 1),        // SRQ
    FLOWSKIP(06006, 00000, F_BRANCH, 1),        // SGT
    FLOW1(06225, 00040, F_RETURN, T_NONE),      // RTN1/RTN2
    FLOW1(06206, 00030, F_CALL,   T_NONE),      // PR0/PR1/PR2/PR3
};

constexpr FlowTable TABLES[] = {
    {"6100", FLOW_ROWS(FLOW_IM6100), FLOW_NO_PREFIX, "", "", 2, {RESET_AT(07777)}, 1, ','},
    {"6120", FLOW_ROWS(FLOW_HD6120), FLOW_NO_PREFIX, "", "", 2, {RESET_AT(07777)}, 1, ','},
};
// clang-format on

const FlowTable *searchFlow(const char *cpu) {
    return searchFlowTable(TABLES, TABLES + sizeof(TABLES) / sizeof(TABLES[0]), cpu);
}

}  // namespace pdp8
}  // namespace tracer
}  // namespace libasm

// Local Variables:
// mode: c++
// c-basic-offset: 4
// tab-width: 4
// End:
// vim: set ft=cpp et ts=4 sw=4:
