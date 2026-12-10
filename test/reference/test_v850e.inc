# Copyright 2026 Tadashi G. Takaoka
#
# Licensed under the Apache License, Version 2.0 (the "License");
# you may not use this file except in compliance with the License.
# You may obtain a copy of the License at
#
#     http://www.apache.org/licenses/LICENSE-2.0
#
# Unless required by applicable law or agreed to in writing, software
# distributed under the License is distributed on an "AS IS" BASIS,
# WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
# See the License for the specific language governing permissions and
# limitations under the License.

# The instructions the V850E adds to the V850 (Table 1-1).

# Load/store
        sld.bu  0[ep], r1
        sld.bu  0xf[ep], r31
        sld.hu  2[ep], r2
        sld.hu  0x1e[ep], r30
        ld.bu   0[r3], r4
        ld.bu   -1[r5], r6
        ld.bu   0x7fff[r7], r8
        ld.bu   -0x8000[r9], r10
        ld.hu   0x7ffe[r11], r12
        ld.hu   -2[r13], r14

# Arithmetic
        mov     0x12345678, r15
        mov     -0x80000000, r16
        mov     16, r0
        mul     r17, r18, r19
        mul     -0x100, r20, r21
        mul     0xff, r22, r23
        mulu    r24, r25, r26
        mulu    0x1ff, r27, r28
        mulu    0, r29, r30
        div     r31, r1, r2
        divh    r3, r4, r5
        divhu   r6, r7, r8
        divu    r9, r10, r11
        cmov    v, r12, r13, r14
        cmov    gt, r15, r16, r17
        cmov    nz, -16, r18, r19
        cmov    sa, 15, r20, r21
        sasf    c, r22
        sasf    ge, r23

# Logical
        zxb     r24
        zxh     r25
        sxb     r26
        sxh     r27
        bsh     r28, r29
        bsw     r30, r31
        hsw     r1, r2

# Bit manipulation
        set1    r3, [r4]
        not1    r5, [r6]
        clr1    r7, [r8]
        tst1    r9, [r10]

# Special
        stsr    ctpc, r11
        stsr    ctpsw, r12
        stsr    dbpc, r13
        stsr    dbpsw, r14
        stsr    ctbp, r15
        ldsr    r16, ctpc
        ldsr    r17, ctpsw
        ldsr    r18, dbpc
        ldsr    r19, dbpsw
        ldsr    r20, ctbp
        switch  r21
        callt   0
        callt   0x3f
        ctret
        prepare {}, 0
        prepare {r20}, 31
        prepare {r20-r31}, 1
        prepare {r20-r22, r24, r26-r27, r29-r31}, 2
        prepare {r21, r23, r25, r28, r30}, 3, sp
        prepare {r31}, 4, 0x1234
        prepare {r31}, 5, -0x8000
        prepare {r31}, 6, 0x12340000
        prepare {r31}, 7, 0x12345678
        dispose 0, {}
        dispose 31, {r20-r31}
        dispose 8, {r20, r22-r23, r30}
        dispose 9, {r25, r31}, [r31]
        dispose 10, {r29}, [r1]
