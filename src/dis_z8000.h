/*
 * Copyright 2020 Tadashi G. Takaoka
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

#ifndef __LIBASM_DIS_Z8000_H__
#define __LIBASM_DIS_Z8000_H__

#include "config_z8000.h"
#include "dis_base.h"
#include "insn_z8000.h"

namespace libasm {
namespace z8000 {

/** Address spaces besides SPACE_PROGRAM. */
enum Space : uint8_t {
    SPACE_IO = 1,          // normal I/O ports, IN/OUT
    SPACE_SPECIAL_IO = 2,  // special I/O ports, SIN/SOUT
};

struct DisZ8000 final : Disassembler, Config {
    DisZ8000(const ValueFormatter::Plugins &plugins = defaultPlugins());

    void reset() override;

    Error setShortDirect(bool enable);
    Error setSegmentedAddr(bool enable);
    Error setExternSymbol(bool enable);
    Error setSpAlias(bool enable);

private:
    const TextOption<Config> _opt_fpu;
    const BoolOption<DisZ8000> _opt_shortDirect;
    const BoolOption<DisZ8000> _opt_segmentedAddr;
    const BoolOption<DisZ8000> _opt_externSymbol;
    const BoolOption<DisZ8000> _opt_spAlias;

    bool _shortDirect;
    bool _segmentedAddr;
    bool _externSymbol;
    bool _spAlias;

    StrBuffer &outComma(StrBuffer &out, const DisInsn &insn, AddrMode mode, OprPos pos) const;
    void decodeImmediate(DisInsn &insn, StrBuffer &out, AddrMode mode, OprSize size) const;
    void decodeFlags(DisInsn &insn, StrBuffer &out, uint8_t flags) const;
    void decodeGeneralRegister(DisInsn &insn, StrBuffer &out, AddrMode mode, uint8_t num) const;
    void decodeControlRegister(DisInsn &insn, StrBuffer &out, uint8_t ctlNum, OprSize size) const;
    void decodeBaseAddressing(DisInsn &insn, StrBuffer &out, AddrMode mode, uint8_t num) const;
    void decodeGenericAddressing(DisInsn &insn, StrBuffer &out, AddrMode mode, uint8_t num) const;
    void decodeDirectAddress(DisInsn &insn, StrBuffer &out, AddrMode mode) const;
    void decodeRelativeAddressing(DisInsn &insn, StrBuffer &out, AddrMode mode) const;
    void decodeOperand(DisInsn &insn, StrBuffer &out, AddrMode mode, OprPos pos) const;
    Error checkRegisterOverlap(DisInsn &insn, StrBuffer &out) const;

    Error decodeImpl(DisMemory &memory, Insn &insn, StrBuffer &out) const override;
    bool currentOption(const char *&name, const char *&value) const override;
    const ConfigBase &config() const override { return *this; }
    ConfigSetter &configSetter() override { return *this; }
    static const ValueFormatter::Plugins &defaultPlugins();
};

}  // namespace z8000
}  // namespace libasm

#endif  // __LIBASM_DIS_Z8000_H__

// Local Variables:
// mode: c++
// c-basic-offset: 4
// tab-width: 4
// End:
// vim: set ft=cpp et ts=4 sw=4:
