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
namespace scn2650 {

// clang-format off
// The indirect bit is bit 7 of the first operand byte.
constexpr FlowRow FLOW_SCN2650[] = {
    FLOW1(0x9F, 0x00, F_JUMP,   T_NONE),                    // BXA
    FLOW1(0xBF, 0x00, F_CALL,   T_NONE),                    // BSXA
    FLOW1(0x17, 0x00, F_RETURN, T_NONE),                    // RETC,UN
    FLOW1(0x14, 0x03, F_RETCC,  T_NONE),                    // RETC
    FLOW1(0x37, 0x00, F_RETURN, T_NONE),                    // RETE,UN
    FLOW1(0x34, 0x03, F_RETCC,  T_NONE),                    // RETE
    FLOW2(0x1B, 0x04, 0x80, 0x7F, F_JUMP,   T_POINTER),     // BCTR,UN *, BCTA,UN *
    FLOW2(0x18, 0x07, 0x80, 0x7F, F_BRANCH, T_POINTER),     // BCTR *, BCTA *
    FLOW2(0x38, 0x07, 0x80, 0x7F, F_CALL,   T_POINTER),     // BSTR *, BSTA *
    FLOW2(0x58, 0x07, 0x80, 0x7F, F_BRANCH, T_POINTER),     // BRNR *, BRNA *
    FLOW2(0x78, 0x07, 0x80, 0x7F, F_CALL,   T_POINTER),     // BSNR *, BSNA *
    FLOW2(0x9B, 0x00, 0x80, 0x7F, F_JUMP,   T_POINTER),     // ZBRR *
    FLOW2(0x98, 0x07, 0x80, 0x7F, F_BRANCH, T_POINTER),     // BCFR *, BCFA *
    FLOW2(0xBB, 0x00, 0x80, 0x7F, F_CALL,   T_POINTER),     // ZBSR *
    FLOW2(0xB8, 0x07, 0x80, 0x7F, F_CALL,   T_POINTER),     // BSFR *, BSFA *
    FLOW2(0xD8, 0x07, 0x80, 0x7F, F_BRANCH, T_POINTER),     // BIRR *, BIRA *
    FLOW2(0xF8, 0x07, 0x80, 0x7F, F_BRANCH, T_POINTER),     // BDRR *, BDRA *
    FLOW1(0x1B, 0x04, F_JUMP,   T_ADDR),                    // BCTR,UN, BCTA,UN
    FLOW1(0x18, 0x07, F_BRANCH, T_ADDR),                    // BCTR, BCTA
    FLOW1(0x38, 0x07, F_CALL,   T_ADDR),                    // BSTR, BSTA
    FLOW1(0x58, 0x07, F_BRANCH, T_ADDR),                    // BRNR, BRNA
    FLOW1(0x78, 0x07, F_CALL,   T_ADDR),                    // BSNR, BSNA
    FLOW1(0x9B, 0x00, F_JUMP,   T_ADDR),                    // ZBRR
    FLOW1(0x98, 0x07, F_BRANCH, T_ADDR),                    // BCFR, BCFA
    FLOW1(0xBB, 0x00, F_CALL,   T_ADDR),                    // ZBSR
    FLOW1(0xB8, 0x07, F_CALL,   T_ADDR),                    // BSFR, BSFA
    FLOW1(0xD8, 0x07, F_BRANCH, T_ADDR),                    // BIRR, BIRA
    FLOW1(0xF8, 0x07, F_BRANCH, T_ADDR),                    // BDRR, BDRA
};

constexpr FlowTable TABLES[] = {
    {"2650", FLOW_ROWS(FLOW_SCN2650), FLOW_NO_PREFIX, "DATA", "ACON", 2, {RESET_AT(0x0000)}},
};
// clang-format on

const FlowTable *searchFlow(const char *cpu) {
    return searchFlowTable(TABLES, TABLES + sizeof(TABLES) / sizeof(TABLES[0]), cpu);
}

}  // namespace scn2650
}  // namespace tracer
}  // namespace libasm

// Local Variables:
// mode: c++
// c-basic-offset: 4
// tab-width: 4
// End:
// vim: set ft=cpp et ts=4 sw=4:
