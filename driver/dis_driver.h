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

#ifndef __LIBASM_DIS_DRIVER_H__
#define __LIBASM_DIS_DRIVER_H__

#include "bin_reader.h"
#include "dis_base.h"

#include <initializer_list>
#include <list>
#include <string>
#include <utility>
#include <vector>

namespace libasm {
namespace driver {

struct TextPrinter;
struct BinMemory;
struct DisFormatter;

/**
 * Decides what DisDriver prints at each address of memory, such as a
 * tracer that knows which bytes are instructions.
 */
struct DisPlan {
    virtual ~DisPlan() {}
    /** The label of |addr| or nullptr, and in |end| the letter that ends its definition. */
    virtual const char *labelAt(uint32_t addr, char &end) const = 0;
    /** Whether |addr| starts an instruction; otherwise |setData| prints it. */
    virtual bool isInsn(uint32_t addr) const = 0;
    /** Set |formatter| to the data at |addr|; returns its address units. */
    virtual uint32_t setData(DisFormatter &formatter, uint32_t addr, bool upperHex) = 0;
    /**
     * Start the instruction at |addr|: adds to |directives| the assembler
     * directive and value of each mode it changes, and returns the symbol
     * table to decode it with, until |endInsn|.
     */
    using Directives = std::vector<std::pair<const char *, const char *>>;
    virtual SymbolTable *beginInsn(uint32_t addr, Directives &directives) = 0;
    virtual void endInsn() = 0;
};

struct DisDriver final {
    DisDriver(std::initializer_list<Disassembler *> disassemblers);

    Disassembler *restrictCpu(const char *cpu);
    Disassembler *setCpu(const char *cpu);
    std::list<std::string> listCpu() const;
    Disassembler *current() const { return _current; }

    void setUpperHex(bool upperHex);
    void setUppercase(bool uppercase);
    Error setOption(const char *name, const char *value);

    /** Disassemble |memory|, as |plan| decides when given. */
    void disassemble(BinReader &memory, const char *inputName, TextPrinter &output,
            TextPrinter &listout, TextPrinter &errorout, DisPlan *plan = nullptr);

    auto begin() const { return _disassemblers.cbegin(); }
    auto end() const { return _disassemblers.cend(); }

private:
    std::list<Disassembler *> _disassemblers;
    Disassembler *_current;
    bool _upperHex;
    bool _uppercase;

    void print(DisFormatter &formatter, StrBuffer &out, TextPrinter &output, TextPrinter &listout);
    void printInsn(DisFormatter &formatter, const Insn &insn, StrBuffer &out, TextPrinter &output,
            TextPrinter &listout, TextPrinter &errorout);
};

}  // namespace driver
}  // namespace libasm

#endif

// Local Variables:
// mode: c++
// c-basic-offset: 4
// tab-width: 4
// End:
// vim: set ft=cpp et ts=4 sw=4:
