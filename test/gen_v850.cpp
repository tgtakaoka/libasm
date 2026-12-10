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
#include "dis_v850.h"
#include "gen_driver.h"
#include "tokenizer.h"

#include <cctype>
#include <cstring>
#include <string>

using namespace libasm::v850;
using namespace libasm::gen;

namespace {

// A list12 operand names any of 4096 register sets, each a distinct text.  A
// single register is kept as it is, so that every bit of the field is
// exercised, and any longer list collapses to one token, so that PREPARE and
// DISPOSE do not crowd out the rest of the instruction set.
struct RegListTokenizer : Tokenizer {
    const char *tokenize(const char *p, std::string &out) const override {
        if (*p != '{')
            return nullptr;
        const char *r = p + 1;
        auto multiple = false;
        for (; *r && *r != '}'; r++) {
            if (*r == ',' || *r == '-')
                multiple = true;
        }
        if (*r != '}')
            return nullptr;
        if (multiple) {
            // r30 is the one register held in the first halfword.
            const std::string list(p, r + 1);
            out += list.find("r30") != std::string::npos ? "{list,r30}" : "{list}";
        } else {
            out.append(p, r + 1);
        }
        return r + 1;
    }
};

// r0 always reads zero, and a register field holding it encodes another
// instruction or none where Appendix C says so; keep it apart from the other
// registers, so that each register field is also exercised with a nonzero
// number.
struct R0Tokenizer : Tokenizer {
    const char *tokenize(const char *p, std::string &out) const override {
        if ((p[0] != 'r' && p[0] != 'R') || p[1] != '0' ||
                isalnum(static_cast<unsigned char>(p[2])))
            return nullptr;
        out += "r0";
        return p + 2;
    }
};

// MOV imm32 and the 32-bit immediates of PREPARE are written as eight hex
// digits, and only their width tells them from the shorter forms; one whose low
// half is zero is PREPARE's immediate shifted left by 16.
struct Imm32Tokenizer : Tokenizer {
    const char *tokenize(const char *p, std::string &out) const override {
        if (p[0] != '0' || (p[1] != 'x' && p[1] != 'X'))
            return nullptr;
        const char *r = p + 2;
        while (isxdigit(static_cast<unsigned char>(*r)))
            r++;
        if (r - p != 10 || isalnum(static_cast<unsigned char>(*r)))
            return nullptr;
        out += strncmp(r - 4, "0000", 4) == 0 ? "imm16<<16" : "imm32";
        return r;
    }
};

const RegListTokenizer REG_LIST;
const Imm32Tokenizer IMM32;
const R0Tokenizer R0;

}  // namespace

int main(int argc, const char **argv) {
    DisV850 disv850;
    GenDriver driver(disv850);
    if (driver.main(argc, argv))
        return 1;

    // An immediate held in a longer form than it needs assembles back to the
    // shorter one, so the generated source could not reproduce it; leave those
    // out.
    disv850.setOption("canonical-imm", "enable");
    // The SP alias spells r3, which the register tokenizer already covers.
    disv850.setOption("sp-alias", "disable");

    // GNU as takes a numeric branch operand as the displacement itself, while
    // one written against the location counter is resolved at assembly time,
    // so the generated source writes branches relatively.  Its location
    // counter is ".".
    if (driver.generateGas()) {
        disv850.setOption("relative", "enable");
        disv850.setOption("origin-char", ".");
    }

    // JR and JARL reach 0x200000 bytes back, so generate from there: from a
    // lower origin the most negative displacements would wrap past zero.
    TestGenerator generator(driver, disv850, 0x00200000,
            standardTokenizers<CstyleNumber>(disv850.curSym(), {&REG_LIST, &IMM32, &R0}));
    generator.generate();

    return driver.close();
}

// Local Variables:
// mode: c++
// c-basic-offset: 4
// tab-width: 4
// End:
// vim: set ft=cpp et ts=4 sw=4:
