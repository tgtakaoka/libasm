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

#include "reg_v850.h"

#include "reg_base.h"
#include "text_v850.h"
#include "value_parser.h"

namespace libasm {
namespace v850 {
namespace reg {

using namespace libasm::reg;
using namespace text::v850;

namespace {

constexpr NameEntry REG_NAMES[] = {
        {TEXT_REG_EP, REG_EP},
        {TEXT_REG_GP, 4},
        {TEXT_REG_LP, 31},
        {TEXT_REG_SP, REG_SP},
        {TEXT_REG_TP, 5},
        {TEXT_REG_ZERO, 0},
};

constexpr NameTable REG_TABLE{ARRAY_RANGE(REG_NAMES)};

// Indexed by system register number; 6 to 15 are reserved, and the V850 has
// none of 16 to 20.
constexpr const char *const SYS_REGS[] = {
        TEXT_REG_EIPC,
        TEXT_REG_EIPSW,
        TEXT_REG_FEPC,
        TEXT_REG_FEPSW,
        TEXT_REG_ECR,
        TEXT_REG_PSW,
        nullptr,
        nullptr,
        nullptr,
        nullptr,
        nullptr,
        nullptr,
        nullptr,
        nullptr,
        nullptr,
        nullptr,
        TEXT_REG_CTPC,
        TEXT_REG_CTPSW,
        TEXT_REG_DBPC,
        TEXT_REG_DBPSW,
        TEXT_REG_CTBP,
};

constexpr uint8_t SYS_REGS_V850 = 6;
constexpr uint8_t SYS_REG_MAX = sizeof(SYS_REGS) / sizeof(SYS_REGS[0]);

// Indexed by condition code.  Where Table 5-9 gives two names for a code, the
// first is written.
constexpr const char *const CC_NAMES[] = {
        TEXT_CC_V,
        TEXT_CC_C,
        TEXT_CC_Z,
        TEXT_CC_NH,
        TEXT_CC_S,
        TEXT_CC_T,
        TEXT_CC_LT,
        TEXT_CC_LE,
        TEXT_CC_NV,
        TEXT_CC_NC,
        TEXT_CC_NZ,
        TEXT_CC_H,
        TEXT_CC_NS,
        TEXT_CC_SA,
        TEXT_CC_GE,
        TEXT_CC_GT,
};

constexpr NameEntry CC_ALIASES[] = {
        {TEXT_CC_L, 1},
        {TEXT_CC_N, 4},
        {TEXT_CC_NL, 9},
        {TEXT_CC_P, 12},
};

constexpr NameTable CC_ALIAS_TABLE{ARRAY_RANGE(CC_ALIASES)};

}  // namespace

namespace {

// The bit of a list12 field which names each of r20 to r31.
constexpr uint8_t LIST_BITS[] = {
        27, 26, 25, 24,  // r20-r23
        31, 30, 29, 28,  // r24-r27
        23, 22,          // r28-r29
        0,               // r30
        21,              // r31
};

}  // namespace

uint32_t decodeRegList(uint32_t code) {
    uint32_t regs = 0;
    for (uint8_t i = 0; i < sizeof(LIST_BITS); i++) {
        if (code & (UINT32_C(1) << LIST_BITS[i]))
            regs |= UINT32_C(1) << (20 + i);
    }
    return regs;
}

uint32_t encodeRegList(uint32_t regs) {
    uint32_t code = 0;
    for (uint8_t i = 0; i < sizeof(LIST_BITS); i++) {
        if (regs & (UINT32_C(1) << (20 + i)))
            code |= UINT32_C(1) << LIST_BITS[i];
    }
    return code;
}

uint8_t parseRegName(StrScanner &scan, const ValueParser &parser) {
    auto p = scan;
    const auto symbol = parser.readRegName(p);
    const auto *entry = REG_TABLE.searchText(symbol);
    if (entry) {
        scan = p;
        return entry->name();
    }
    auto s = symbol;
    if (!s.iexpect('R'))
        return NO_REG;
    // The whole symbol has to be the register name; r32 and r1x are symbols
    // which merely start like one.
    const auto num = parseRegNumber(s);
    if (num < 0 || num >= NO_REG || s.size())
        return NO_REG;
    scan = p;
    return static_cast<uint8_t>(num);
}

uint8_t parseSysRegName(StrScanner &scan, const ValueParser &parser, CpuType cpuType) {
    auto p = scan;
    const auto symbol = parser.readRegName(p);
    for (uint8_t regid = 0; regid < SYS_REG_MAX; regid++) {
        const auto *name_P = sysRegName_P(cpuType, regid);
        if (name_P && symbol.iequals_P(name_P)) {
            scan = p;
            return regid;
        }
    }
    return NO_REG;
}

uint8_t parseCcName(StrScanner &scan, const ValueParser &parser) {
    auto p = scan;
    const auto symbol = parser.readRegName(p);
    for (uint8_t cc = 0; cc < NO_CC; cc++) {
        if (symbol.iequals_P(CC_NAMES[cc])) {
            scan = p;
            return cc;
        }
    }
    const auto *entry = CC_ALIAS_TABLE.searchText(symbol);
    if (entry) {
        scan = p;
        return entry->name();
    }
    return NO_CC;
}

StrBuffer &outRegName(StrBuffer &out, uint8_t regno) {
    return out.letter('R').int16(regno);
}

const char *sysRegName_P(CpuType cpuType, uint8_t regid) {
    const auto regs = cpuType == V850 ? SYS_REGS_V850 : SYS_REG_MAX;
    return regid < regs ? SYS_REGS[regid] : nullptr;
}

StrBuffer &outCcName(StrBuffer &out, uint8_t cc) {
    return out.text_P(CC_NAMES[cc & 0xF]);
}

}  // namespace reg
}  // namespace v850
}  // namespace libasm

// Local Variables:
// mode: c++
// c-basic-offset: 4
// tab-width: 4
// End:
// vim: set ft=cpp et ts=4 sw=4:
