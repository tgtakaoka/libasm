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
namespace cdp1802 {

// clang-format off
constexpr FlowRow FLOW_CDP1802[] = {
    FLOW1(0x30, 0x00, F_JUMP,   T_ADDR),  // BR
    FLOWSKIP(0x38, 0x00, F_JUMP, 1),      // SKP
    FLOW1(0x30, 0x0F, F_BRANCH, T_ADDR),  // Bcc, B1-B4, BN1-BN4
    FLOW1(0x70, 0x01, F_RETURN, T_NONE),  // RET, DIS
    FLOW1(0xC0, 0x00, F_JUMP,   T_ADDR),  // LBR
    FLOW1(0xC4, 0x00, F_NEXT,   T_NONE),  // NOP
    FLOWSKIP(0xC8, 0x00, F_JUMP, 2),      // LSKP
    FLOW1(0xC0, 0x0B, F_BRANCH, T_ADDR),  // LBcc
    FLOWSKIP(0xC4, 0x0B, F_BRANCH, 2),    // LSNQ, LSNZ, LSNF, LSIE, LSQ, LSZ, LSDF
    FLOW1(0xD0, 0x0F, F_JUMP,   T_NONE),  // SEP
    FLOW2(0x68, 0x00, 0x20, 0x0F, F_BRANCH, T_ADDR),  // DBNZ
    FLOW2(0x68, 0x00, 0x3E, 0x01, F_BRANCH, T_ADDR),  // BCI, BXI
    FLOW2(0x68, 0x00, 0x80, 0x0F, F_CALL,   T_ADDR),  // SCAL
    FLOW2(0x68, 0x00, 0x90, 0x0F, F_RETURN, T_NONE),  // SRET
};

constexpr FlowTable TABLES[] = {
    {"1802",  FLOW_ROWS(FLOW_CDP1802), FLOW_NO_PREFIX, "DC", "DC A(%s)", 2,
            {{RESET_CDP1802, 0x0000, 0}}},
    {"1804",  FLOW_ROWS(FLOW_CDP1802), FLOW_NO_PREFIX, "DC", "DC A(%s)", 2,
            {{RESET_CDP1802, 0x0000, 0}}},
    {"1804A", FLOW_ROWS(FLOW_CDP1802), FLOW_NO_PREFIX, "DC", "DC A(%s)", 2,
            {{RESET_CDP1802, 0x0000, 0}}},
};
// clang-format on

const FlowTable *searchFlow(const char *cpu) {
    return searchFlowTable(TABLES, TABLES + sizeof(TABLES) / sizeof(TABLES[0]), cpu);
}

}  // namespace cdp1802
}  // namespace tracer
}  // namespace libasm

// Local Variables:
// mode: c++
// c-basic-offset: 4
// tab-width: 4
// End:
// vim: set ft=cpp et ts=4 sw=4:
