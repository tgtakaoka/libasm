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

namespace libasm {
namespace v850 {
namespace reg {

using namespace libasm::reg;
using namespace text::v850;

namespace {

// Indexed by system register number.
constexpr const char *const SYS_REGS[] = {
        TEXT_REG_EIPC,
        TEXT_REG_EIPSW,
        TEXT_REG_FEPC,
        TEXT_REG_FEPSW,
        TEXT_REG_ECR,
        TEXT_REG_PSW,
};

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

}  // namespace

StrBuffer &outRegName(StrBuffer &out, uint8_t regno) {
    return out.letter('R').int16(regno);
}

const char *sysRegName_P(uint8_t regid) {
    return regid < sizeof(SYS_REGS) / sizeof(SYS_REGS[0]) ? SYS_REGS[regid] : nullptr;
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
