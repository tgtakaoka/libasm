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

void run_tests() {
    RUN_TEST(test_asm_v850);
    RUN_TEST(test_dis_v850);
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
