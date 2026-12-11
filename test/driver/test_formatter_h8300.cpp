/*
 * Copyright 2026 Tadashi G. Takaoka
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache..org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#include "asm_h8300.h"
#include "dis_h8300.h"
#include "test_formatter_helper.h"

namespace libasm {
namespace driver {
namespace test {

void set_up() {}

void tear_down() {}

void test_asm_h8300() {
    PREP_ASM(h8300::AsmH8300, HitachiDirective);

    driver.setUpperHex(false);

    ASM("H8/300",
            R"(        .cpu   H8/300
; comment line
        .org   H'abcc
label1: .equ   H'f1f2
        nop
        mov.b r0h, r0h
        jmp   @label1
label2: nop
)",
            R"(          0 :                            .cpu   H8/300
          0 :                    ; comment line
       abcc :                            .org   H'abcc
       abcc : =f1f2              label1: .equ   H'f1f2
       abcc : 0000                       nop
       abce : 0c00                       mov.b r0h, r0h
       abd0 : 5a00 f1f2                  jmp   @label1
       abd4 : 0000               label2: nop
)");
}

void test_dis_h8300() {
    PREP_DIS(h8300::DisH8300);

    driver.setUppercase(true);

    DIS16("H8/300", 0xabcc,
            R"(      CPU    H8/300
      ORG    H'ABCC
      NOP
      MOV.B  R0H, R0H
)",
            R"(       0 :                            CPU    H8/300
    ABCC :                            ORG    H'ABCC
    ABCC : 0000                       NOP
    ABCE : 0C00                       MOV.B  R0H, R0H
)",
            0x0000, 0x0C00);
}

void test_asm_h8300h() {
    PREP_ASM(h8300::AsmH8300, HitachiDirective);

    driver.setUpperHex(false);

    ASM("H8/300H",
            R"(        .cpu     H8/300H
        .option  advanced-mode, on
        .org     H'abcdee
        nop
        mov.b   r0h, @H'fedcba:24
)",
            R"(          0 :                            .cpu     H8/300H
          0 :                            .option  advanced-mode, on
     abcdee :                            .org     H'abcdee
     abcdee : 0000                       nop
     abcdf0 : 6aa0 00fe dcba             mov.b   r0h, @H'fedcba:24
)");
}

void test_dis_h8300h() {
    PREP_DIS(h8300::DisH8300);

    driver.setUppercase(true);
    driver.setOption("advanced-mode", "on");

    DIS16("H8/300H", 0xabcdee,
            R"(      CPU    H8/300H
      ORG    H'ABCDEE
      NOP
      MOV.B  R0H, @H'FEDCBA:24
)",
            R"(       0 :                            CPU    H8/300H
  ABCDEE :                            ORG    H'ABCDEE
  ABCDEE : 0000                       NOP
  ABCDF0 : 6AA0 00FE DCBA             MOV.B  R0H, @H'FEDCBA:24
)",
            0x0000, 0x6AA0, 0x00FE, 0xDCBA);
}

void test_asm_h8s2000() {
    PREP_ASM(h8300::AsmH8300, HitachiDirective);

    driver.setUpperHex(false);

    ASM("H8S/2000",
            R"(        .cpu     H8S/2000
        .option  advanced-mode, on
        .org     H'abcdee
        nop
        mov.b   r0h, @H'fedcba12:32
)",
            R"(          0 :                            .cpu     H8S/2000
          0 :                            .option  advanced-mode, on
     abcdee :                            .org     H'abcdee
     abcdee : 0000                       nop
     abcdf0 : 6aa0 fedc ba12             mov.b   r0h, @H'fedcba12:32
)");
}

void test_dis_h8s2000() {
    PREP_DIS(h8300::DisH8300);

    driver.setUppercase(true);
    driver.setOption("advanced-mode", "on");

    DIS16("H8S/2000", 0xabcdee,
            R"(      CPU    H8S/2000
      ORG    H'ABCDEE
      NOP
      MOV.B  R0H, @H'FEDCBA12:32
)",
            R"(       0 :                            CPU    H8S/2000
  ABCDEE :                            ORG    H'ABCDEE
  ABCDEE : 0000                       NOP
  ABCDF0 : 6AA0 FEDC BA12             MOV.B  R0H, @H'FEDCBA12:32
)",
            0x0000, 0x6AA0, 0xFEDC, 0xBA12);
}

void test_asm_h8300_assign() {
    PREP_ASM(h8300::AsmH8300, HitachiDirective);

    driver.setUpperHex(false);

    ASM("H8/300",
            R"(        .cpu     H8/300
        .assign var1, H'abcc
        .data   var1
        .assign var1, H'1234
        .data   var1
)",
            R"(          0 :                            .cpu     H8/300
          0 : =abcc                      .assign var1, H'abcc
          0 : abcc                       .data   var1
          2 : =1234                      .assign var1, H'1234
          2 : 1234                       .data   var1
)");
}

void test_label_align() {
    PREP_ASM(h8300::AsmH8300, HitachiDirective);

    driver.setUpperHex(false);

    ASM("H8/300H",
            R"(        .cpu     H8/300H
        .org     H'1000
        .data.b  1
word:   .data.w  word
        .data.b  2
long:   .data.l  long
        .data.b  3
data:   .data    data
        .data.b  4
space:  .res.w   1
        .data.b  5
lspace: .res.l   1
        .data.b  6
bspace: .res.b   1
        .data.b  7
none:   .res.w   0
        .data.l  word, long, data, space, lspace, bspace, none
)",
            R"(          0 :                            .cpu     H8/300H
       1000 :                            .org     H'1000
       1000 : 01                         .data.b  1
       1002 : 1002               word:   .data.w  word
       1004 : 02                         .data.b  2
       1006 : 0000 1006          long:   .data.l  long
       100a : 03                         .data.b  3
       100c : 100c               data:   .data    data
       100e : 04                         .data.b  4
       1010 :                    space:  .res.w   1
       1012 : 05                         .data.b  5
       1014 :                    lspace: .res.l   1
       1018 : 06                         .data.b  6
       1019 :                    bspace: .res.b   1
       101a : 07                         .data.b  7
       101c :                    none:   .res.w   0
       101c : 0000 1002 0000             .data.l  word, long, data, space, lspace, bspace, none
       1022 : 1006 0000 100c
       1028 : 0000 1010 0000
       102e : 1014 0000 1019
       1034 : 0000 101c
)");
}

void run_tests() {
    RUN_TEST(test_asm_h8300);
    RUN_TEST(test_dis_h8300);
    RUN_TEST(test_asm_h8300h);
    RUN_TEST(test_dis_h8300h);
    RUN_TEST(test_asm_h8s2000);
    RUN_TEST(test_dis_h8s2000);
    RUN_TEST(test_asm_h8300_assign);
    RUN_TEST(test_label_align);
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
