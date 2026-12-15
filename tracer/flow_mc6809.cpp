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
namespace mc6809 {

// clang-format off
// [n,PCR] and [n16] print the address of the pointer.
constexpr FlowRow FLOW_MC6809[] = {
    FLOW1(0x0E, 0x00, F_JUMP,   T_ADDR),                 // JMP dir
    FLOW1(0x16, 0x00, F_JUMP,   T_ADDR),                 // LBRA
    FLOW1(0x17, 0x00, F_CALL,   T_ADDR),                 // LBSR
    FLOW2(0x1E, 0x00, 0x05, 0xF0, F_JUMP,   T_NONE),     // EXG r,PC
    FLOW2(0x1E, 0x00, 0x50, 0x0F, F_JUMP,   T_NONE),     // EXG PC,r
    FLOW2(0x1F, 0x00, 0x05, 0xF0, F_JUMP,   T_NONE),     // TFR r,PC
    FLOW1(0x20, 0x00, F_JUMP,   T_ADDR),                 // BRA
    FLOW1(0x21, 0x00, F_NEXT,   T_NONE),                 // BRN
    FLOW1(0x20, 0x0F, F_BRANCH, T_ADDR),                 // Bcc
    FLOW2(0x35, 0x00, 0x80, 0x7F, F_RETURN, T_NONE),     // PULS ...,PC
    FLOW2(0x37, 0x00, 0x80, 0x7F, F_RETURN, T_NONE),     // PULU ...,PC
    FLOW1(0x39, 0x00, F_RETURN, T_NONE),                 // RTS
    FLOW1(0x3B, 0x00, F_RETURN, T_NONE),                 // RTI
    FLOW1(0x3F, 0x00, F_CALL,   T_NONE),                 // SWI
    FLOW2(0x6E, 0x00, 0x8C, 0x61, F_JUMP,   T_ADDR),     // JMP n,PCR
    FLOW2(0x6E, 0x00, 0x9C, 0x61, F_JUMP,   T_POINTER),  // JMP [n,PCR]
    FLOW2(0x6E, 0x00, 0x9F, 0x00, F_JUMP,   T_POINTER),  // JMP [n16]
    FLOW1(0x6E, 0x00, F_JUMP,   T_NONE),                 // JMP indexed
    FLOW1(0x7E, 0x00, F_JUMP,   T_ADDR),                 // JMP ext
    FLOW1(0x8D, 0x00, F_CALL,   T_ADDR),                 // BSR
    FLOW1(0x9D, 0x00, F_CALL,   T_ADDR),                 // JSR dir
    FLOW2(0xAD, 0x00, 0x8C, 0x61, F_CALL,   T_ADDR),     // JSR n,PCR
    FLOW2(0xAD, 0x00, 0x9C, 0x61, F_CALL,   T_POINTER),  // JSR [n,PCR]
    FLOW2(0xAD, 0x00, 0x9F, 0x00, F_CALL,   T_POINTER),  // JSR [n16]
    FLOW1(0xAD, 0x00, F_CALL,   T_NONE),                 // JSR indexed
    FLOW1(0xBD, 0x00, F_CALL,   T_ADDR),                 // JSR ext
    FLOW2(0x10, 0x00, 0x21, 0x00, F_NEXT,   T_NONE),     // LBRN
    FLOW2(0x10, 0x00, 0x20, 0x0F, F_BRANCH, T_ADDR),     // LBcc
    FLOW2(0x10, 0x00, 0x3F, 0x00, F_CALL,   T_NONE),     // SWI2
    FLOW2(0x11, 0x00, 0x3F, 0x00, F_CALL,   T_NONE),     // SWI3
};

constexpr FlowRow FLOW_HD6309[] = {
    FLOW1(0x0E, 0x00, F_JUMP,   T_ADDR),                        // JMP dir
    FLOW1(0x16, 0x00, F_JUMP,   T_ADDR),                        // LBRA
    FLOW1(0x17, 0x00, F_CALL,   T_ADDR),                        // LBSR
    FLOW2(0x1E, 0x00, 0x05, 0xF0, F_JUMP,   T_NONE),            // EXG r,PC
    FLOW2(0x1E, 0x00, 0x50, 0x0F, F_JUMP,   T_NONE),            // EXG PC,r
    FLOW2(0x1F, 0x00, 0x05, 0xF0, F_JUMP,   T_NONE),            // TFR r,PC
    FLOW1(0x20, 0x00, F_JUMP,   T_ADDR),                        // BRA
    FLOW1(0x21, 0x00, F_NEXT,   T_NONE),                        // BRN
    FLOW1(0x20, 0x0F, F_BRANCH, T_ADDR),                        // Bcc
    FLOW2(0x35, 0x00, 0x80, 0x7F, F_RETURN, T_NONE),            // PULS ...,PC
    FLOW2(0x37, 0x00, 0x80, 0x7F, F_RETURN, T_NONE),            // PULU ...,PC
    FLOW1(0x39, 0x00, F_RETURN, T_NONE),                        // RTS
    FLOW1(0x3B, 0x00, F_RETURN, T_NONE),                        // RTI
    FLOW1(0x3F, 0x00, F_CALL,   T_NONE),                        // SWI
    FLOW2(0x6E, 0x00, 0x8C, 0x61, F_JUMP,   T_ADDR),            // JMP n,PCR
    FLOW2(0x6E, 0x00, 0x9C, 0x61, F_JUMP,   T_POINTER),         // JMP [n,PCR]
    FLOW2(0x6E, 0x00, 0x9F, 0x00, F_JUMP,   T_POINTER),         // JMP [n16]
    FLOW1(0x6E, 0x00, F_JUMP,   T_NONE),                        // JMP indexed
    FLOW1(0x7E, 0x00, F_JUMP,   T_ADDR),                        // JMP ext
    FLOW1(0x8D, 0x00, F_CALL,   T_ADDR),                        // BSR
    FLOW1(0x9D, 0x00, F_CALL,   T_ADDR),                        // JSR dir
    FLOW2(0xAD, 0x00, 0x8C, 0x61, F_CALL,   T_ADDR),            // JSR n,PCR
    FLOW2(0xAD, 0x00, 0x9C, 0x61, F_CALL,   T_POINTER),         // JSR [n,PCR]
    FLOW2(0xAD, 0x00, 0x9F, 0x00, F_CALL,   T_POINTER),         // JSR [n16]
    FLOW1(0xAD, 0x00, F_CALL,   T_NONE),                        // JSR indexed
    FLOW1(0xBD, 0x00, F_CALL,   T_ADDR),                        // JSR ext
    FLOW2(0x10, 0x00, 0x21, 0x00, F_NEXT,   T_NONE),            // LBRN
    FLOW2(0x10, 0x00, 0x20, 0x0F, F_BRANCH, T_ADDR),            // LBcc
    FLOW3(0x10, 0x00, 0x37, 0x00, 0x05, 0xF0, F_NEXT, T_NONE),  // CMPR r,PC
    FLOW3(0x10, 0x00, 0x30, 0x07, 0x05, 0xF0, F_JUMP, T_NONE),  // ADDR..EORR r,PC
    FLOW2(0x10, 0x00, 0x3F, 0x00, F_CALL,   T_NONE),            // SWI2
    FLOW2(0x11, 0x00, 0x3F, 0x00, F_CALL,   T_NONE),            // SWI3
};

constexpr FlowTable TABLES[] = {
    {"6809", FLOW_ROWS(FLOW_MC6809), FLOW_NO_PREFIX, "FCB", "FDB", 2, {RESET_VIA(0xFFFE, 2)}},
    {"6309", FLOW_ROWS(FLOW_HD6309), FLOW_NO_PREFIX, "FCB", "FDB", 2, {RESET_VIA(0xFFFE, 2)}},
};
// clang-format on

const FlowTable *searchFlow(const char *cpu) {
    return searchFlowTable(TABLES, TABLES + sizeof(TABLES) / sizeof(TABLES[0]), cpu);
}

}  // namespace mc6809
}  // namespace tracer
}  // namespace libasm

// Local Variables:
// mode: c++
// c-basic-offset: 4
// tab-width: 4
// End:
// vim: set ft=cpp et ts=4 sw=4:
