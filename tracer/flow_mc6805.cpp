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
namespace mc6805 {

// clang-format off
constexpr FlowRow FLOW_MC6805[] = {
    FLOW1(0x00, 0x0F, F_BRANCH, T_ADDR),  // BRSET/BRCLR n,dir
    FLOW1(0x20, 0x00, F_JUMP,   T_ADDR),  // BRA
    FLOW1(0x21, 0x00, F_NEXT,   T_NONE),  // BRN
    FLOW1(0x20, 0x0F, F_BRANCH, T_ADDR),  // Bcc
    FLOW1(0x80, 0x00, F_RETURN, T_NONE),  // RTI
    FLOW1(0x81, 0x00, F_RETURN, T_NONE),  // RTS
    FLOW1(0x83, 0x00, F_CALL,   T_NONE),  // SWI
    FLOW1(0xAD, 0x00, F_CALL,   T_ADDR),  // BSR
    FLOW1(0xBC, 0x00, F_JUMP,   T_ADDR),  // JMP dir
    FLOW1(0xCC, 0x00, F_JUMP,   T_ADDR),  // JMP ext
    FLOW1(0xDC, 0x00, F_JUMP,   T_NONE),  // JMP n16,X
    FLOW1(0xEC, 0x00, F_JUMP,   T_NONE),  // JMP n8,X
    FLOW1(0xFC, 0x00, F_JUMP,   T_NONE),  // JMP ,X
    FLOW1(0xBD, 0x00, F_CALL,   T_ADDR),  // JSR dir
    FLOW1(0xCD, 0x00, F_CALL,   T_ADDR),  // JSR ext
    FLOW1(0xDD, 0x00, F_CALL,   T_NONE),  // JSR n16,X
    FLOW1(0xED, 0x00, F_CALL,   T_NONE),  // JSR n8,X
    FLOW1(0xFD, 0x00, F_CALL,   T_NONE),  // JSR ,X
};

constexpr FlowRow FLOW_MC68HC08[] = {
    FLOW1(0x00, 0x0F, F_BRANCH, T_ADDR),              // BRSET/BRCLR n,dir
    FLOW1(0x20, 0x00, F_JUMP,   T_ADDR),              // BRA
    FLOW1(0x21, 0x00, F_NEXT,   T_NONE),              // BRN
    FLOW1(0x20, 0x0F, F_BRANCH, T_ADDR),              // Bcc
    FLOW1(0x90, 0x03, F_BRANCH, T_ADDR),              // BGE/BLT/BGT/BLE
    FLOW1(0x31, 0x00, F_BRANCH, T_ADDR),              // CBEQ dir
    FLOW1(0x41, 0x00, F_BRANCH, T_ADDR),              // CBEQA
    FLOW1(0x51, 0x00, F_BRANCH, T_ADDR),              // CBEQX
    FLOW1(0x61, 0x00, F_BRANCH, T_ADDR),              // CBEQ n,X+
    FLOW1(0x71, 0x00, F_BRANCH, T_ADDR),              // CBEQ ,X+
    FLOW1(0x3B, 0x00, F_BRANCH, T_ADDR),              // DBNZ dir
    FLOW1(0x4B, 0x00, F_BRANCH, T_ADDR),              // DBNZA
    FLOW1(0x5B, 0x00, F_BRANCH, T_ADDR),              // DBNZX
    FLOW1(0x6B, 0x00, F_BRANCH, T_ADDR),              // DBNZ n,X
    FLOW1(0x7B, 0x00, F_BRANCH, T_ADDR),              // DBNZ ,X
    FLOW2(0x9E, 0x00, 0x61, 0x00, F_BRANCH, T_ADDR),  // CBEQ n,SP
    FLOW2(0x9E, 0x00, 0x6B, 0x00, F_BRANCH, T_ADDR),  // DBNZ n,SP
    FLOW1(0x80, 0x00, F_RETURN, T_NONE),              // RTI
    FLOW1(0x81, 0x00, F_RETURN, T_NONE),              // RTS
    FLOW1(0x83, 0x00, F_CALL,   T_NONE),              // SWI
    FLOW1(0xAD, 0x00, F_CALL,   T_ADDR),              // BSR
    FLOW1(0xBC, 0x00, F_JUMP,   T_ADDR),              // JMP dir
    FLOW1(0xCC, 0x00, F_JUMP,   T_ADDR),              // JMP ext
    FLOW1(0xDC, 0x00, F_JUMP,   T_NONE),              // JMP n16,X
    FLOW1(0xEC, 0x00, F_JUMP,   T_NONE),              // JMP n8,X
    FLOW1(0xFC, 0x00, F_JUMP,   T_NONE),              // JMP ,X
    FLOW1(0xBD, 0x00, F_CALL,   T_ADDR),              // JSR dir
    FLOW1(0xCD, 0x00, F_CALL,   T_ADDR),              // JSR ext
    FLOW1(0xDD, 0x00, F_CALL,   T_NONE),              // JSR n16,X
    FLOW1(0xED, 0x00, F_CALL,   T_NONE),              // JSR n8,X
    FLOW1(0xFD, 0x00, F_CALL,   T_NONE),              // JSR ,X
};

constexpr FlowTable TABLES[] = {
    {"6805",    FLOW_ROWS(FLOW_MC6805),   FLOW_NO_PREFIX, "FCB", "FDB", 2, {RESET_VIA(-2, 2)}},
    {"146805",  FLOW_ROWS(FLOW_MC6805),   FLOW_NO_PREFIX, "FCB", "FDB", 2, {RESET_VIA(-2, 2)}},
    {"68HC05",  FLOW_ROWS(FLOW_MC6805),   FLOW_NO_PREFIX, "FCB", "FDB", 2, {RESET_VIA(-2, 2)}},
    {"68HC08",  FLOW_ROWS(FLOW_MC68HC08), FLOW_NO_PREFIX, "FCB", "FDB", 2, {RESET_VIA(-2, 2)}},
    {"68HCS08", FLOW_ROWS(FLOW_MC68HC08), FLOW_NO_PREFIX, "FCB", "FDB", 2, {RESET_VIA(-2, 2)}},
};
// clang-format on

const FlowTable *searchFlow(const char *cpu) {
    return searchFlowTable(TABLES, TABLES + sizeof(TABLES) / sizeof(TABLES[0]), cpu);
}

}  // namespace mc6805
}  // namespace tracer
}  // namespace libasm

// Local Variables:
// mode: c++
// c-basic-offset: 4
// tab-width: 4
// End:
// vim: set ft=cpp et ts=4 sw=4:
