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

#ifndef __LIBASM_DIS_TLCS900_H__
#define __LIBASM_DIS_TLCS900_H__

#include "config_tlcs900.h"
#include "dis_base.h"
#include "insn_tlcs900.h"
#include "option_base.h"

namespace libasm {
namespace tlcs900 {

struct DisTlcs900 final : Disassembler, Config {
    DisTlcs900(const ValueFormatter::Plugins &plugins = defaultPlugins());

private:
    const BoolOption<Config> _opt_maxMode;

    Error readPrefix(DisInsn &insn, Operand &prefixOp) const;
    Error decodePrefixAddr(
            DisInsn &insn, PrefixMode pm, Operand &op, Config::opcode_t prefix) const;
    /** Output |addr| as a program address, a label when known, else as outHex does. */
    StrBuffer &outAddress(StrBuffer &out, uint32_t addr, uint8_t bits) const;
    void outMemAddr(StrBuffer &out, const Operand &op) const;
    // Register width of a memory base register: index registers (XIX/XIY/XIZ/XSP,
    // code >= 0xF0) are always 32-bit; the general pairs are 16-bit in minimum mode.
    uint8_t baseRegSize(uint8_t code) const { return (!maxMode() && code < 0xF0) ? 1 : 2; }
    // Output an opcode-encoded 32-bit register; flags it illegal when the CPU
    // is in minimum mode and the register is one of the general pairs XWA-XHL.
    void outReg32(DisInsn &insn, StrBuffer &out, RegName reg) const;
    void decodeOperand(DisInsn &insn, StrBuffer &out, AddrMode mode, const Operand &prefixOp) const;

    Error decodeImpl(DisMemory &memory, Insn &insn, StrBuffer &out) const override;
    const ConfigBase &config() const override { return *this; }
    ConfigSetter &configSetter() override { return *this; }
    static const ValueFormatter::Plugins &defaultPlugins();
};

}  // namespace tlcs900
}  // namespace libasm

#endif  // __LIBASM_DIS_TLCS900_H__

// Local Variables:
// mode: c++
// c-basic-offset: 4
// tab-width: 4
// End:
// vim: set ft=cpp et ts=4 sw=4:
