/*
 * Copyright 2023 Tadashi G. Takaoka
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

#include "asm_i8096.h"
#include "dis_i8096.h"
#include "test_formatter_helper.h"

namespace libasm {
namespace driver {
namespace test {

void set_up() {}

void tear_down() {}

void test_asm_i8096() {
    PREP_ASM(i8096::AsmI8096, IntelDirective);

    driver.setUpperHex(false);
    options.set("smart-branch", "on");

    ASM("i8096",
            R"(        cpu   i8096
; comment line
label1: equ   817bh
        org   0abcdh
        mulb  130, label1[124]
        ljmp  label2
        scall label3
label2: equ   0ac00h
label3: equ   0b000h
)",
            R"(          0 :                            cpu   i8096
          0 :                    ; comment line
          0 : =817b              label1: equ   817bh
       abcd :                            org   0abcdh
       abcd : fe 7f 7d 7b 81 82          mulb  130, label1[124]
       abd3 : 20 2b                      ljmp  label2
       abd5 : ef 28 04                   scall label3
       abd8 : =ac00              label2: equ   0ac00h
       abd8 : =b000              label3: equ   0b000h
)");
}

void test_dis_i8096() {
    PREP_DIS(i8096::DisI8096);

    driver.setUpperHex(false);

    DIS8("i8096", 0xabcd,
            R"(      cpu   8096
      org   0abcdh
      mulb  130, 817bh[124]
; test.bin: error: Illegal register: "[18]"
;     abd3 : 67 13 34 56 79             add   121, 5634h[18]
)",
            R"(       0 :                            cpu   8096
    abcd :                            org   0abcdh
    abcd : fe 7f 7d 7b 81 82          mulb  130, 817bh[124]
test.bin: error: Illegal register: "[18]"
    abd3 : 67 13 34 56 79             add   121, 5634h[18]
)",
            0xfe, 0x7f, 0x7d, 0x7b, 0x81, 0x82, 0x67, 0x13, 0x34, 0x56, 0x79);
}

void test_label_align() {
    PREP_ASM(i8096::AsmI8096, IntelDirective);

    driver.setUpperHex(false);

    ASM("i8096",
            R"(        cpu    i8096
        org    1000h
        dcb    1
word:   dcw    word
        dcb    2
long:   dcl    long
        dcb    3
space:  dsw    1
        dcb    4
lspace: dsl    1
        dcb    5
none:   dsw    0
        dcb    6
empty:  dcw    ''
        dcw    word, long, space, lspace, none, empty
)",
            R"(          0 :                            cpu    i8096
       1000 :                            org    1000h
       1000 : 01                         dcb    1
       1002 : 02 10              word:   dcw    word
       1004 : 02                         dcb    2
       1006 : 06 10 00 00        long:   dcl    long
       100a : 03                         dcb    3
       100c :                    space:  dsw    1
       100e : 04                         dcb    4
       1010 :                    lspace: dsl    1
       1014 : 05                         dcb    5
       1016 :                    none:   dsw    0
       1016 : 06                         dcb    6
       1018 :                    empty:  dcw    ''
       1018 : 02 10 06 10 0c 10          dcw    word, long, space, lspace, none, empty
       101e : 10 10 16 10 18 10
)");
}

void run_tests() {
    RUN_TEST(test_asm_i8096);
    RUN_TEST(test_label_align);
    RUN_TEST(test_dis_i8096);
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
