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

#include "asm_commander.h"
#include "asm_directive.h"
#include "asm_mc6809.h"
#include "test_driver_helper.h"

#include <sys/stat.h>
#include <unistd.h>
#include <cstdio>
#include <string>

namespace libasm {
namespace driver {
namespace test {

constexpr const char *SOURCE = "test_asm_commander.asm";
constexpr const char *OUTPUT = "test_asm_commander.hex";
constexpr const char *LISTING = "test_asm_commander.lst";
constexpr const char *LINK = "test_asm_commander.link";

void set_up() {}

void tear_down() {
    for (const auto *name : {SOURCE, OUTPUT, LISTING, LINK})
        remove(name);
}

void write(const char *name, const char *text) {
    auto file = fopen(name, "w");
    fputs(text, file);
    fclose(file);
}

std::string read(const char *name) {
    std::string text;
    auto file = fopen(name, "r");
    if (file) {
        for (int c; (c = fgetc(file)) != EOF;)
            text += c;
        fclose(file);
    }
    return text;
}

bool exists(const char *name) {
    struct stat st;
    return lstat(name, &st) == 0;
}

int assemble(const char *source, const char *output, const char *listing = LISTING) {
    write(SOURCE, source);
    mc6809::AsmMc6809 assembler;
    MotorolaDirective directive{assembler};
    cli::AsmCommander commander{&directive};
    const char *argv[] = {"asm", "-o", output, "-l", listing, SOURCE};
    EQ("parseArgs", 0, commander.parseArgs(sizeof(argv) / sizeof(argv[0]), argv));
    return commander.assemble();
}

constexpr const char *GOOD = R"(        cpu   6809
        org   $1000
        nop
)";
constexpr const char *BAD = R"(        cpu   6809
        org   $1000
        nop
        foo
)";
// The length of the space depends on its own label, so the passes never settle.
constexpr const char *DIVERGE = R"(        cpu   6809
        org   $1000
        rmb   (label&1)^1
label:  nop
)";
constexpr const char *IMAGE = ":0110000012DD\n:00000001FF\n";

void test_output() {
    EQ("status", 0, assemble(GOOD, OUTPUT));
    EQ("image", IMAGE, read(OUTPUT).c_str());
    TRUE("listing", exists(LISTING));
}

void test_output_error() {
    EQ("status", 1, assemble(BAD, OUTPUT));
    FALSE("no image", exists(OUTPUT));
    EQ("listing", R"(          0 :                            cpu   6809
       1000 :                            org   $1000
       1000 : 12                         nop
test_asm_commander.asm:4:9: error: Unknown instruction: "foo"
       1001 :                            foo
)",
            read(LISTING).c_str());

    EQ("status", 0, assemble(GOOD, OUTPUT));
    EQ("status", 1, assemble(BAD, OUTPUT));
    FALSE("image of the earlier run", exists(OUTPUT));

    EQ("status", 0, assemble(GOOD, OUTPUT));
    EQ("status", 1, assemble(DIVERGE, OUTPUT));
    FALSE("image of the earlier run", exists(OUTPUT));

    EQ("status", 0, assemble(GOOD, OUTPUT));
    EQ("status", 1, assemble(GOOD, OUTPUT, "no-such-directory/listing"));
    FALSE("image without listing", exists(OUTPUT));
}

void test_output_not_regular() {
    write(OUTPUT, "kept");
    EQ("symlink", 0, symlink(OUTPUT, LINK));
    EQ("status", 1, assemble(BAD, LINK));
    TRUE("link", exists(LINK));
    EQ("target", "kept", read(OUTPUT).c_str());
}

void run_tests() {
    RUN_TEST(test_output);
    RUN_TEST(test_output_error);
    RUN_TEST(test_output_not_regular);
}

}  // namespace test
}  // namespace driver
}  // namespace libasm

// Local Variables:
// mode: c++
// c-basic-offset: 4
// tab-width: 4
// End:
// vim: set ft=cpp et ts=4 sw=4:
