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

#ifndef __LIBASM_DIS_I8086_H__
#define __LIBASM_DIS_I8086_H__

#include "config_i8086.h"
#include "dis_base.h"
#include "insn_i8086.h"
#include "reg_i8086.h"

namespace libasm {
namespace i8086 {

/** Address spaces besides SPACE_PROGRAM. */
enum Space : uint8_t {
    SPACE_DATA = 1,  // memory operand offset within a data segment
    SPACE_FAR = 2,   // offset of a far segment:offset target
};

struct DisI8086 final : Disassembler, Config {
    DisI8086(const ValueFormatter::Plugins &plugins = defaultPlugins());

    void reset() override;

    Error setLockInsn(bool enable);
    Error setRepeatInsn(bool enable);
    Error setSegmentInsn(bool enable);
    Error setFarInsn(bool enable);
    Error setPtrSuffix(bool enable);
    Error setWaitFollower(bool enable);

private:
    const TextOption<Config> _opt_fpu;
    const TextOption<Config> _opt_fwait;
    const BoolOption<DisI8086> _opt_segInsn;
    const BoolOption<DisI8086> _opt_repInsn;
    const BoolOption<DisI8086> _opt_lockInsn;
    const BoolOption<DisI8086> _opt_farInsn;
    const BoolOption<DisI8086> _opt_ptrSuffix;
    const BoolOption<DisI8086> _opt_use16;
    const BoolOption<DisI8086> _opt_use32;
    const BoolOption<DisI8086> _opt_waitFollower;

    bool _segInsn;
    bool _repInsn;
    bool _lockInsn;
    FarMode _farMode;
    bool _ptrSuffix;
    bool _waitFollower;

    Error setGnuAs(bool enable) override;
    StrBuffer &outRegister(StrBuffer &out, RegName name, const char prefix = 0) const;
    StrBuffer &outMemPrefix(DisInsn &insn, StrBuffer &out, RegName seg) const;
    StrBuffer &outMemReg(
            DisInsn &insn, StrBuffer &out, RegName seg, uint_fast8_t mode, uint_fast8_t r_m) const;
    StrBuffer &prependLockPrefix(DisInsn &insn, StrBuffer &out) const;
    StrBuffer &prependRepeatInsn(DisInsn &insn, StrBuffer &out) const;
    StrBuffer &outDisplacement(DisInsn &insn, StrBuffer &out, uint_fast8_t mod) const;
    StrBuffer &outScaledIndex(DisInsn &insn, StrBuffer &out, uint_fast8_t mod) const;
    StrBuffer &out32bitAddr(DisInsn &insn, StrBuffer &out, uint_fast8_t mod) const;

    RegName decodeRegister(DisInsn &insn, AddrMode mode, OprPos pos) const;
    void decodeRelative(DisInsn &insn, StrBuffer &out, AddrMode mode) const;
    void decodeImmediate(DisInsn &insn, StrBuffer &out, AddrMode mode) const;
    void decodeMemReg(DisInsn &insn, StrBuffer &out, AddrMode mode, OprPos pos) const;
    void decodeOperand(DisInsn &insn, StrBuffer &out, AddrMode mode, OprPos pos) const;
    void decodeStringInsn(DisInsn &insn, StrBuffer &out) const;
    Error searchCodes(DisInsn &insn, StrBuffer &out, const CpuSpec &spec, bool waiting) const;
    Error decodeInsn(DisInsn &insn, Insn &_insn, StrBuffer &out, const CpuSpec &spec,
            bool waiting = false) const;
    Error decodeWait(DisMemory &memory, Insn &_insn, StrBuffer &out) const;
    Error decodeFollower(Insn &_insn, StrBuffer &out) const;

    Error decodeImpl(DisMemory &memory, Insn &insn, StrBuffer &out) const override;
    const ConfigBase &config() const override { return *this; }
    ConfigSetter &configSetter() override { return *this; }
    static const ValueFormatter::Plugins &defaultPlugins();
};

}  // namespace i8086
}  // namespace libasm

#endif  // __LIBASM_DIS_I8086_H__

// Local Variables:
// mode: c++
// c-basic-offset: 4
// tab-width: 4
// End:
// vim: set ft=cpp et ts=4 sw=4:
