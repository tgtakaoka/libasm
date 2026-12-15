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
namespace mc68hc12 {

// clang-format off
// [n16,PC] prints the address of the pointer.
constexpr FlowRow FLOW_MC68HC12[] = {
    FLOW2(0x04, 0x00, 0x00, 0xFF, F_BRANCH, T_ADDR),     // DBEQ..IBNE
    FLOW2(0x05, 0x00, 0xC0, 0x1F, F_JUMP,   T_ADDR),     // JMP n5,PC
    FLOW2(0x05, 0x00, 0xFB, 0x00, F_JUMP,   T_POINTER),  // JMP [n16,PC]
    FLOW2(0x05, 0x00, 0xF8, 0x03, F_JUMP,   T_ADDR),     // JMP n9,PC n16,PC
    FLOW1(0x05, 0x00, F_JUMP,   T_NONE),                 // JMP indexed
    FLOW1(0x06, 0x00, F_JUMP,   T_ADDR),                 // JMP ext
    FLOW1(0x07, 0x00, F_CALL,   T_ADDR),                 // BSR
    FLOW1(0x0A, 0x00, F_RETURN, T_NONE),                 // RTC
    FLOW1(0x0B, 0x00, F_RETURN, T_NONE),                 // RTI
    FLOW1(0x0E, 0x01, F_BRANCH, T_ADDR),                 // BRSET/BRCLR indexed
    FLOW2(0x15, 0x00, 0xC0, 0x1F, F_CALL,   T_ADDR),     // JSR n5,PC
    FLOW2(0x15, 0x00, 0xFB, 0x00, F_CALL,   T_POINTER),  // JSR [n16,PC]
    FLOW2(0x15, 0x00, 0xF8, 0x03, F_CALL,   T_ADDR),     // JSR n9,PC n16,PC
    FLOW1(0x15, 0x00, F_CALL,   T_NONE),                 // JSR indexed
    FLOW1(0x16, 0x00, F_CALL,   T_ADDR),                 // JSR ext
    FLOW1(0x17, 0x00, F_CALL,   T_ADDR),                 // JSR dir
    FLOW1(0x1E, 0x01, F_BRANCH, T_ADDR),                 // BRSET/BRCLR ext
    FLOW1(0x20, 0x00, F_JUMP,   T_ADDR),                 // BRA
    FLOW1(0x21, 0x00, F_NEXT,   T_NONE),                 // BRN
    FLOW1(0x20, 0x0F, F_BRANCH, T_ADDR),                 // Bcc
    FLOW1(0x3D, 0x00, F_RETURN, T_NONE),                 // RTS
    FLOW1(0x3F, 0x00, F_CALL,   T_NONE),                 // SWI
    FLOW1(0x4A, 0x00, F_CALL,   T_NONE),                 // CALL ext,page
    FLOW1(0x4B, 0x00, F_CALL,   T_NONE),                 // CALL indexed
    FLOW1(0x4E, 0x01, F_BRANCH, T_ADDR),                 // BRSET/BRCLR dir
    FLOW2(0x18, 0x00, 0x20, 0x00, F_JUMP,   T_ADDR),     // LBRA
    FLOW2(0x18, 0x00, 0x21, 0x00, F_NEXT,   T_NONE),     // LBRN
    FLOW2(0x18, 0x00, 0x20, 0x0F, F_BRANCH, T_ADDR),     // LBcc
    FLOW2(0x18, 0x00, 0x30, 0x07, F_CALL,   T_NONE),     // TRAP
    FLOW2(0x18, 0x00, 0x38, 0x01, F_CALL,   T_NONE),     // TRAP
    FLOW2(0x18, 0x00, 0x40, 0x3F, F_CALL,   T_NONE),     // TRAP
    FLOW2(0x18, 0x00, 0x80, 0x7F, F_CALL,   T_NONE),     // TRAP
};

constexpr FlowRow FLOW_MC68HCS12X[] = {
    FLOW2(0x04, 0x00, 0x00, 0xFF, F_BRANCH, T_ADDR),     // DBEQ..IBNE
    FLOW2(0x05, 0x00, 0xC0, 0x1F, F_JUMP,   T_ADDR),     // JMP n5,PC
    FLOW2(0x05, 0x00, 0xFB, 0x00, F_JUMP,   T_POINTER),  // JMP [n16,PC]
    FLOW2(0x05, 0x00, 0xF8, 0x03, F_JUMP,   T_ADDR),     // JMP n9,PC n16,PC
    FLOW1(0x05, 0x00, F_JUMP,   T_NONE),                 // JMP indexed
    FLOW1(0x06, 0x00, F_JUMP,   T_ADDR),                 // JMP ext
    FLOW1(0x07, 0x00, F_CALL,   T_ADDR),                 // BSR
    FLOW1(0x0A, 0x00, F_RETURN, T_NONE),                 // RTC
    FLOW1(0x0B, 0x00, F_RETURN, T_NONE),                 // RTI
    FLOW1(0x0E, 0x01, F_BRANCH, T_ADDR),                 // BRSET/BRCLR indexed
    FLOW2(0x15, 0x00, 0xC0, 0x1F, F_CALL,   T_ADDR),     // JSR n5,PC
    FLOW2(0x15, 0x00, 0xFB, 0x00, F_CALL,   T_POINTER),  // JSR [n16,PC]
    FLOW2(0x15, 0x00, 0xF8, 0x03, F_CALL,   T_ADDR),     // JSR n9,PC n16,PC
    FLOW1(0x15, 0x00, F_CALL,   T_NONE),                 // JSR indexed
    FLOW1(0x16, 0x00, F_CALL,   T_ADDR),                 // JSR ext
    FLOW1(0x17, 0x00, F_CALL,   T_ADDR),                 // JSR dir
    FLOW1(0x1E, 0x01, F_BRANCH, T_ADDR),                 // BRSET/BRCLR ext
    FLOW1(0x20, 0x00, F_JUMP,   T_ADDR),                 // BRA
    FLOW1(0x21, 0x00, F_NEXT,   T_NONE),                 // BRN
    FLOW1(0x20, 0x0F, F_BRANCH, T_ADDR),                 // Bcc
    FLOW1(0x3D, 0x00, F_RETURN, T_NONE),                 // RTS
    FLOW1(0x3F, 0x00, F_CALL,   T_NONE),                 // SWI
    FLOW1(0x4A, 0x00, F_CALL,   T_NONE),                 // CALL ext,page
    FLOW1(0x4B, 0x00, F_CALL,   T_NONE),                 // CALL indexed
    FLOW1(0x4E, 0x01, F_BRANCH, T_ADDR),                 // BRSET/BRCLR dir
    FLOW2(0x18, 0x00, 0x20, 0x00, F_JUMP,   T_ADDR),     // LBRA
    FLOW2(0x18, 0x00, 0x21, 0x00, F_NEXT,   T_NONE),     // LBRN
    FLOW2(0x18, 0x00, 0x20, 0x0F, F_BRANCH, T_ADDR),     // LBcc
    FLOW2(0x18, 0x00, 0xA7, 0x00, F_CALL,   T_NONE),     // SYS
    FLOW2(0x18, 0x00, 0x30, 0x03, F_CALL,   T_NONE),     // TRAP
    FLOW2(0x18, 0x00, 0x34, 0x00, F_CALL,   T_NONE),     // TRAP
    FLOW2(0x18, 0x00, 0x49, 0x00, F_CALL,   T_NONE),     // TRAP
    FLOW2(0x18, 0x00, 0x4A, 0x01, F_CALL,   T_NONE),     // TRAP
    FLOW2(0x18, 0x00, 0x4C, 0x03, F_CALL,   T_NONE),     // TRAP
    FLOW2(0x18, 0x00, 0x59, 0x00, F_CALL,   T_NONE),     // TRAP
    FLOW2(0x18, 0x00, 0x81, 0x30, F_CALL,   T_NONE),     // TRAP
    FLOW2(0x18, 0x00, 0x86, 0x00, F_CALL,   T_NONE),     // TRAP
    FLOW2(0x18, 0x00, 0xB7, 0x00, F_CALL,   T_NONE),     // TRAP
    FLOW2(0x18, 0x00, 0xC1, 0x30, F_CALL,   T_NONE),     // TRAP
    FLOW2(0x18, 0x00, 0xC6, 0x00, F_CALL,   T_NONE),     // TRAP
    FLOW2(0x18, 0x00, 0xCC, 0x03, F_CALL,   T_NONE),     // TRAP
};

constexpr FlowTable TABLES[] = {
    {"68HC12",   FLOW_ROWS(FLOW_MC68HC12),   FLOW_NO_PREFIX, "FCB", "FDB", 2,
            {RESET_VIA(0xFFFE, 2)}},
    {"68HCS12",  FLOW_ROWS(FLOW_MC68HC12),   FLOW_NO_PREFIX, "FCB", "FDB", 2,
            {RESET_VIA(0xFFFE, 2)}},
    {"68HCS12X", FLOW_ROWS(FLOW_MC68HCS12X), FLOW_NO_PREFIX, "FCB", "FDB", 2,
            {RESET_VIA(0xFFFE, 2)}},
};
// clang-format on

const FlowTable *searchFlow(const char *cpu) {
    return searchFlowTable(TABLES, TABLES + sizeof(TABLES) / sizeof(TABLES[0]), cpu);
}

}  // namespace mc68hc12
}  // namespace tracer
}  // namespace libasm

// Local Variables:
// mode: c++
// c-basic-offset: 4
// tab-width: 4
// End:
// vim: set ft=cpp et ts=4 sw=4:
