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

#ifndef __LIBASM_SYMBOL_TABLE_H__
#define __LIBASM_SYMBOL_TABLE_H__

#include <stdint.h>

namespace libasm {

struct Functor;
struct StrScanner;
struct Value;

/**
 * Address space of an address operand. Program space, where instructions
 * are, is common; each architecture numbers its other spaces from 1.
 */
enum AddressSpace : uint8_t {
    SPACE_PROGRAM = 0,
};

struct SymbolTable {
    virtual const char *lookupValue(const Value &) const { return nullptr; }
    /** Disassembler lookup of an address operand in |space|. */
    virtual const char *lookupAddress(const Value &val, uint8_t /* space */) const {
        return lookupValue(val);
    }
    virtual bool hasSymbol(const StrScanner &symbol) const = 0;
    virtual const Value *lookupSymbol(const StrScanner &symbol) const = 0;
    virtual const Functor *lookupFunction(const StrScanner &symbol) const = 0;
};

}  // namespace libasm

#endif  // __LIBASM_SYMBOL_TABLE_H__

// Local Variables:
// mode: c++
// c-basic-offset: 4
// tab-width: 4
// End:
// vim: set ft=cpp et ts=4 sw=4:
