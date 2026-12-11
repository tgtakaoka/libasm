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

#include "asm_v850.h"
#include "dis_v850.h"
#include "test_formatter_helper.h"

namespace libasm {
namespace driver {
namespace test {

void set_up() {}

void tear_down() {}

void test_asm_v850() {
    PREP_ASM(v850::AsmV850, V850Directive);

    ASM("v850",
            R"(        .cpu    v850
# .equ takes the symbol name as an operand rather than as a line label
        .org    0x00200000
        .equ    L_DATA, 0x1234
        mov     r1, r2         # comment
        movea   L_DATA, r0, r1 ; comment
L_HERE:
        br      L_HERE
        jarl    L_HERE, lp
        ld.w    -4[sp], r6
        sld.w   0x10[ep], r7
        .hword  L_DATA
        .word   L_DATA
)",
            R"(          0 :                            .cpu    v850
          0 :                    # .equ takes the symbol name as an operand rather than as a line label
     200000 :                            .org    0x00200000
     200000 : =1234                      .equ    L_DATA, 0x1234
     200000 : 1001                       mov     r1, r2         # comment
     200002 : 0E20 1234                  movea   L_DATA, r0, r1 ; comment
     200006 :                    L_HERE:
     200006 : 0585                       br      L_HERE
     200008 : FFBF FFFE                  jarl    L_HERE, lp
     20000C : 3723 FFFD                  ld.w    -4[sp], r6
     200010 : 3D08                       sld.w   0x10[ep], r7
     200012 : 1234                       .hword  L_DATA
     200014 : 1234 0000                  .word   L_DATA
)");
}

void test_asm_v850e() {
    PREP_ASM(v850::AsmV850, V850Directive);

    ASM("v850e",
            R"(        .cpu    v850e
        .org    0x00200000
# a forward reference settles in a later pass
        mov     SMALL, r1
        mov     LARGE, r2
        prepare {r20-r21, lp}, 2, LARGE
        prepare {}, 0, SMALL
        dispose 2, {r20-r21, lp}, [lp]
L_NEXT:
        br      L_NEXT
        .equ    SMALL, 5
        .equ    LARGE, 0x12345678
)",
            R"(          0 :                            .cpu    v850e
     200000 :                            .org    0x00200000
     200000 :                    # a forward reference settles in a later pass
     200000 : 0A05                       mov     SMALL, r1
     200002 : 0622 5678 1234             mov     LARGE, r2
     200008 : 0784 0C3B 5678             prepare {r20-r21, lp}, 2, LARGE
     20000E : 1234
     200010 : 0780 000B 0005             prepare {}, 0, SMALL
     200016 : 0644 0C3F                  dispose 2, {r20-r21, lp}, [lp]
     20001A :                    L_NEXT:
     20001A : 0585                       br      L_NEXT
     20001C : =5                         .equ    SMALL, 5
     20001C : =12345678                  .equ    LARGE, 0x12345678
)");
}

void test_dis_v850() {
    PREP_DIS(v850::DisV850);

    DIS16("v850", 0x00200000,
            R"(      cpu     v850
      org     0x00200000
      mov     r1, r2
      movea   0x1234, r0, r1
      ld.w    -4[r3], r6
      sld.w   16[ep], r7
      br      0x00200010
)",
            R"(       0 :                            cpu     v850
  200000 :                            org     0x00200000
  200000 : 1001                       mov     r1, r2
  200002 : 0E20 1234                  movea   0x1234, r0, r1
  200006 : 3723 FFFD                  ld.w    -4[r3], r6
  20000A : 3D08                       sld.w   16[ep], r7
  20000C : 05A5                       br      0x00200010
)",
            0x1001, 0x0E20, 0x1234, 0x3723, 0xFFFD, 0x3D08, 0x05A5);
}

void test_dis_v850e() {
    PREP_DIS(v850::DisV850);

    DIS16("v850e", 0x00200000,
            R"(      cpu     v850e
      org     0x00200000
      mov     0x12345678, r2
      prepare {r20-r21, r31}, 2, 0x12345678
      callt   5
)",
            R"(       0 :                            cpu     v850e
  200000 :                            org     0x00200000
  200000 : 0622 5678 1234             mov     0x12345678, r2
  200006 : 0784 0C3B 5678             prepare {r20-r21, r31}, 2, 0x12345678
  20000C : 1234
  20000E : 0205                       callt   5
)",
            0x0622, 0x5678, 0x1234, 0x0784, 0x0C3B, 0x5678, 0x1234, 0x0205);
}

void test_label_align() {
    PREP_ASM(v850::AsmV850, V850Directive);

    ASM("v850",
            R"(        .cpu    v850
        .org    0x1000
        .byte   1
hword:  .hword  hword
        .byte   2
short:  .short  short
        .byte   3
word:   .word   word
        .byte   4
long:   .long   long
        .byte   5
space:  .space  2
empty:  .hword  ""
        .word   hword, short, word, long, space, empty
)",
            R"(          0 :                            .cpu    v850
       1000 :                            .org    0x1000
       1000 :   01                       .byte   1
       1002 : 1002               hword:  .hword  hword
       1004 :   02                       .byte   2
       1006 : 1006               short:  .short  short
       1008 :   03                       .byte   3
       100C : 100C 0000          word:   .word   word
       1010 :   04                       .byte   4
       1014 : 1014 0000          long:   .long   long
       1018 :   05                       .byte   5
       1019 :                    space:  .space  2
       101C :                    empty:  .hword  ""
       101C : 1002 0000 1006             .word   hword, short, word, long, space, empty
       1022 : 0000 100C 0000
       1028 : 1014 0000 1019
       102E : 0000 101C 0000
)");
}

void run_tests() {
    RUN_TEST(test_asm_v850);
    RUN_TEST(test_label_align);
    RUN_TEST(test_asm_v850e);
    RUN_TEST(test_dis_v850);
    RUN_TEST(test_dis_v850e);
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
