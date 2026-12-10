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
#ifndef __LIBASM_DIS_V850_H__
#define __LIBASM_DIS_V850_H__

#include "config_v850.h"
#include "dis_base.h"
#include "insn_v850.h"

namespace libasm {
namespace v850 {

struct DisV850 final : Disassembler, Config {
    DisV850(const ValueFormatter::Plugins &plugins = defaultPlugins());

    void reset() override;

    Error setSpAlias(bool enable);

    // Turns down an immediate held in a longer form than it needs, which would
    // not assemble back to the same bytes.
    Error setCanonicalImm(bool enable);

private:
    const BoolOption<DisV850> _opt_spAlias;
    const BoolOption<DisV850> _opt_canonicalImm;

    bool _spAlias;
    bool _canonicalImm;

    StrBuffer &outReg(StrBuffer &out, uint8_t regno) const;

    StrBuffer &outRegList(StrBuffer &out, uint32_t regs) const;
    Error decodePrepareImm(DisInsn &insn, StrBuffer &out) const;
    Error decodeRelative(DisInsn &insn, StrBuffer &out, int32_t delta, uint8_t bits) const;
    Error decodeOperand(DisInsn &insn, StrBuffer &out, AddrMode mode) const;

    Error decodeImpl(DisMemory &memory, Insn &insn, StrBuffer &out) const override;
    const ConfigBase &config() const override { return *this; }
    ConfigSetter &configSetter() override { return *this; }
    static const ValueFormatter::Plugins &defaultPlugins();
};

}  // namespace v850
}  // namespace libasm

#endif  // __LIBASM_DIS_V850_H__

// Local Variables:
// mode: c++
// c-basic-offset: 4
// tab-width: 4
// End:
// vim: set ft=cpp et ts=4 sw=4:
