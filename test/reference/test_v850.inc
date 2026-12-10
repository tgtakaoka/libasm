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

# The V850 instruction set, in the operand order and with the operand forms the
# manual writes.  GNU as reads this file too, so comments start with '#', and
# a branch names a label, since GNU as takes a numeric branch operand as the
# displacement itself.

# Load/store
        sld.b   0[ep], r1
        sld.b   0x7f[ep], r31
        sld.h   0x80[ep], r2
        sld.h   0xfe[ep], r3
        sld.w   4[ep], r4
        sld.w   0xfc[ep], r5
        sst.b   r6, 0x40[ep]
        sst.b   r7, 0x7f[ep]
        sst.h   r8, 2[ep]
        sst.h   r9, 0xfe[ep]
        sst.w   r10, 0x10[ep]
        sst.w   r11, 0xfc[ep]
        ld.b    0[r1], r2
        ld.b    -1[r3], r4
        ld.b    0x7fff[r5], r6
        ld.h    -0x8000[r7], r8
        ld.h    0x7ffe[r9], r10
        ld.w    -2[r11], r12
        ld.w    0x1234[r13], r14
        st.b    r15, 0x7fff[r16]
        st.b    r17, -0x8000[r18]
        st.h    r19, 0x7ffe[r20]
        st.h    r21, -2[r22]
        st.w    r23, 0x7ffc[r24]
        st.w    r25, -0x8000[r26]

# Arithmetic
        mov     r1, r2
        mov     -16, r3
        mov     15, r4
        movea   -0x8000, r5, r6
        movea   0x7fff, r0, r7
        movhi   0x1234, r8, r9
        movhi   0xffff, r0, r10
        add     r11, r12
        add     -16, r13
        add     15, r14
        addi    -0x8000, r15, r16
        addi    0x7fff, r17, r18
        sub     r19, r20
        subr    r21, r22
        mulh    r23, r24
        mulh    -16, r25
        mulh    15, r26
        mulhi   -0x8000, r27, r28
        mulhi   0x7fff, r29, r30
        divh    r31, r1
        cmp     r2, r3
        cmp     -16, r4
        cmp     15, r5
        setf    v, r6
        setf    c, r7
        setf    z, r8
        setf    nh, r9
        setf    s, r10
        setf    t, r11
        setf    lt, r12
        setf    le, r13
        setf    nv, r14
        setf    nc, r15
        setf    nz, r16
        setf    h, r17
        setf    ns, r18
        setf    sa, r19
        setf    ge, r20
        setf    gt, r21

# Saturated
        satadd  r22, r23
        satadd  -16, r24
        satadd  15, r25
        satsub  r26, r27
        satsubi -0x8000, r28, r29
        satsubi 0x7fff, r30, r31
        satsubr r1, r2

# Logical
        tst     r3, r4
        or      r5, r6
        ori     0xffff, r7, r8
        and     r9, r10
        andi    0x8000, r11, r12
        xor     r13, r14
        xori    0x1234, r15, r16
        not     r17, r18
        shl     r19, r20
        shl     31, r21
        shr     r22, r23
        shr     1, r24
        sar     r25, r26
        sar     16, r27

# Branch
        jmp     [r28]
back:   jr      back
        jr      forward
        jarl    back, r31
        jarl    forward, r1
        bv      back
        bl      back
        be      back
        bnh     back
        bn      back
        br      back
        blt     back
        ble     back
        bnv     forward
        bnl     forward
        bne     forward
        bh      forward
        bp      forward
        bsa     forward
        bge     forward
        bgt     forward
forward:

# Bit manipulation
        set1    0, 0[r1]
        set1    7, -1[r2]
        not1    1, 0x7fff[r3]
        not1    6, -0x8000[r4]
        clr1    2, 0x1234[r5]
        clr1    5, -0x1234[r6]
        tst1    3, 0x10[r7]
        tst1    4, -0x10[r8]

# Special
        ldsr    r9, eipc
        ldsr    r10, eipsw
        ldsr    r11, fepc
        ldsr    r12, fepsw
        ldsr    r13, psw
        stsr    eipc, r14
        stsr    eipsw, r15
        stsr    fepc, r16
        stsr    fepsw, r17
        stsr    ecr, r18
        stsr    psw, r19
        trap    0
        trap    0x1f
        reti
        halt
        di
        ei
        nop
