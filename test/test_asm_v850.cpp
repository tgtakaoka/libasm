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
#include "test_asm_helper.h"

#include <string>

using namespace libasm;
using namespace libasm::v850;
using namespace libasm::test;

AsmV850 asmv850;
Assembler &assembler(asmv850);

void set_up() {
    assembler.reset();
}

void tear_down() {
    symtab.reset();
}

static bool v850e() {
    return strcmp("V850E", assembler.config().cpu_P()) == 0;
}

void test_cpu() {
    const std::string cpu{assembler.config().cpu_P()};

    EQUALS("cpu v850", true, assembler.setCpu("v850"));
    EQUALS_P("cpu v850", "V850", assembler.config().cpu_P());

    EQUALS("cpu v850e", true, assembler.setCpu("v850e"));
    EQUALS_P("cpu v850e", "V850E", assembler.config().cpu_P());

    assembler.setCpu(cpu.c_str());
}

void test_load_store() {
    TEST("SLD.B 0[EP], R1",         0x0B00);
    TEST("SLD.B 0x7F[EP], R31",     0xFB7F);
    TEST("SLD.H 0[EP], R2",         0x1400);
    TEST("SLD.H 0xFE[EP], R3",      0x1C7F);
    TEST("SLD.W 0[EP], R4",         0x2500);
    TEST("SLD.W 0xFC[EP], R5",      0x2D7E);
    TEST("SST.B R1, 0[EP]",         0x0B80);
    TEST("SST.B R31, 0x7F[EP]",     0xFBFF);
    TEST("SST.H R2, 0x80[EP]",      0x14C0);
    TEST("SST.H R3, 0xFE[EP]",      0x1CFF);
    TEST("SST.W R4, 4[EP]",         0x2503);
    TEST("SST.W R5, 0xFC[EP]",      0x2D7F);
    TEST("LD.B  0[R1], R2",         0x1701, 0x0000);
    TEST("LD.B  -1[R31], R31",      0xFF1F, 0xFFFF);
    TEST("LD.B  0x7FFF[R0], R1",    0x0F00, 0x7FFF);
    TEST("LD.B  -0x8000[R2], R3",   0x1F02, 0x8000);
    TEST("LD.H  0[R1], R2",         0x1721, 0x0000);
    TEST("LD.H  0x7FFE[R4], R5",    0x2F24, 0x7FFE);
    TEST("LD.H  -0x8000[R6], R7",   0x3F26, 0x8000);
    TEST("LD.W  -2[R8], R9",        0x4F28, 0xFFFF);
    TEST("LD.W  0x7FFC[R10], R11",  0x5F2A, 0x7FFD);
    TEST("LD.W  -0x8000[R12], R13", 0x6F2C, 0x8001);
    TEST("ST.B  R2, 0[R1]",         0x1741, 0x0000);
    TEST("ST.B  R31, -1[R31]",      0xFF5F, 0xFFFF);
    TEST("ST.B  R3, 0x1234[R4]",    0x1F44, 0x1234);
    TEST("ST.H  R5, -0x1234[R6]",   0x2F66, 0xEDCC);
    TEST("ST.H  R7, 0x7FFE[R8]",    0x3F68, 0x7FFE);
    TEST("ST.W  R9, -0x8000[R10]",  0x4F6A, 0x8001);
    TEST("ST.W  R11, 0x7FFC[R12]",  0x5F6C, 0x7FFD);
}

void test_arithmetic() {
    TEST("MOV   R1, R2",          0x1001);
    TEST("MOV   R31, R0",         0x001F);
    TEST("MOV   -16, R1",         0x0A10);
    TEST("MOV   15, R31",         0xFA0F);
    TEST("MOVEA -0x8000, R1, R2", 0x1621, 0x8000);
    TEST("MOVEA 0x7FFF, R0, R31", 0xFE20, 0x7FFF);
    TEST("MOVHI 0xFFFF, R1, R2",  0x1641, 0xFFFF);
    TEST("MOVHI 0x1234, R0, R31", 0xFE40, 0x1234);
    TEST("ADD   R1, R2",          0x11C1);
    TEST("ADD   R0, R0",          0x01C0);
    TEST("ADD   -16, R3",         0x1A50);
    TEST("ADD   15, R0",          0x024F);
    TEST("ADDI  -0x8000, R1, R2", 0x1601, 0x8000);
    TEST("ADDI  0x7FFF, R3, R0",  0x0603, 0x7FFF);
    TEST("SUB   R1, R2",          0x11A1);
    TEST("SUB   R31, R0",         0x01BF);
    TEST("SUBR  R1, R2",          0x1181);
    TEST("SUBR  R31, R0",         0x019F);
    TEST("MULH  R1, R2",          0x10E1);
    TEST("MULH  R0, R31",         0xF8E0);
    TEST("MULH  -16, R3",         0x1AF0);
    TEST("MULH  15, R31",         0xFAEF);
    TEST("MULHI -0x8000, R1, R2", 0x16E1, 0x8000);
    TEST("MULHI 0x7FFF, R0, R31", 0xFEE0, 0x7FFF);
    TEST("DIVH  R1, R2",          0x1041);
    TEST("DIVH  R31, R31",        0xF85F);
    TEST("CMP   R1, R2",          0x11E1);
    TEST("CMP   R31, R0",         0x01FF);
    TEST("CMP   -16, R3",         0x1A70);
    TEST("CMP   15, R0",          0x026F);
    TEST("SETF  V, R1",           0x0FE0, 0x0000);
    TEST("SETF  C, R2",           0x17E1, 0x0000);
    TEST("SETF  Z, R3",           0x1FE2, 0x0000);
    TEST("SETF  NH, R4",          0x27E3, 0x0000);
    TEST("SETF  S, R5",           0x2FE4, 0x0000);
    TEST("SETF  T, R6",           0x37E5, 0x0000);
    TEST("SETF  LT, R7",          0x3FE6, 0x0000);
    TEST("SETF  LE, R8",          0x47E7, 0x0000);
    TEST("SETF  NV, R9",          0x4FE8, 0x0000);
    TEST("SETF  NC, R10",         0x57E9, 0x0000);
    TEST("SETF  NZ, R11",         0x5FEA, 0x0000);
    TEST("SETF  H, R12",          0x67EB, 0x0000);
    TEST("SETF  NS, R13",         0x6FEC, 0x0000);
    TEST("SETF  SA, R14",         0x77ED, 0x0000);
    TEST("SETF  GE, R15",         0x7FEE, 0x0000);
    TEST("SETF  GT, R0",          0x07EF, 0x0000);
}

void test_saturated() {
    TEST("SATADD  R1, R2",          0x10C1);
    TEST("SATADD  R0, R31",         0xF8C0);
    TEST("SATADD  -16, R3",         0x1A30);
    TEST("SATADD  15, R31",         0xFA2F);
    TEST("SATSUB  R1, R2",          0x10A1);
    TEST("SATSUB  R0, R31",         0xF8A0);
    TEST("SATSUBI -0x8000, R1, R2", 0x1661, 0x8000);
    TEST("SATSUBI 0x7FFF, R0, R31", 0xFE60, 0x7FFF);
    TEST("SATSUBR R1, R2",          0x1081);
    TEST("SATSUBR R0, R31",         0xF880);
}

void test_logical() {
    TEST("TST  R1, R2",         0x1161);
    TEST("TST  R31, R0",        0x017F);
    TEST("OR   R1, R2",         0x1101);
    TEST("OR   R31, R0",        0x011F);
    TEST("ORI  0xFFFF, R1, R2", 0x1681, 0xFFFF);
    TEST("ORI  0, R0, R0",      0x0680, 0x0000);
    TEST("AND  R1, R2",         0x1141);
    TEST("AND  R31, R0",        0x015F);
    TEST("ANDI 0x8000, R1, R2", 0x16C1, 0x8000);
    TEST("ANDI 0x7FFF, R0, R0", 0x06C0, 0x7FFF);
    TEST("XOR  R1, R2",         0x1121);
    TEST("XOR  R31, R0",        0x013F);
    TEST("XORI 0xABCD, R1, R2", 0x16A1, 0xABCD);
    TEST("XORI 1, R0, R0",      0x06A0, 0x0001);
    TEST("NOT  R1, R2",         0x1021);
    TEST("NOT  R31, R0",        0x003F);
    TEST("SHL  R1, R2",         0x17E1, 0x00C0);
    TEST("SHL  R31, R0",        0x07FF, 0x00C0);
    TEST("SHL  0, R3",          0x1AC0);
    TEST("SHL  31, R0",         0x02DF);
    TEST("SHR  R1, R2",         0x17E1, 0x0080);
    TEST("SHR  R31, R0",        0x07FF, 0x0080);
    TEST("SHR  0, R3",          0x1A80);
    TEST("SHR  31, R0",         0x029F);
    TEST("SAR  R1, R2",         0x17E1, 0x00A0);
    TEST("SAR  R31, R0",        0x07FF, 0x00A0);
    TEST("SAR  0, R3",          0x1AA0);
    TEST("SAR  31, R0",         0x02BF);
}

void test_branch() {
    TEST("JMP [R1]",  0x0061);
    TEST("JMP [R31]", 0x007F);
    ATEST(0x1000,   "JR   0x00001000",      0x0780, 0x0000);
    ATEST(0x1000,   "JR   0x00200FFE",      0x079F, 0xFFFE);
    ATEST(0x200000, "JR   0x00000000",      0x07A0, 0x0000);
    ATEST(0x1000,   "JARL 0x00001004, R31", 0xFF80, 0x0004);
    ATEST(0x1000,   "JARL 0x00200FFE, R1",  0x0F9F, 0xFFFE);
    ATEST(0x200000, "JARL 0x00000000, R31", 0xFFA0, 0x0000);
    ATEST(0x1000,   "BV   0x00001000",      0x0580);
    ATEST(0x1000,   "BL   0x000010FE",      0x7DF1);
    ATEST(0x1000,   "BE   0x00000F00",      0x8582);
    ATEST(0x1000,   "BNH  0x00001002",      0x0593);
    ATEST(0x1000,   "BN   0x00000FFE",      0xFDF4);
    ATEST(0x1000,   "BR   0x00001010",      0x0D85);
    ATEST(0x1000,   "BLT  0x00001020",      0x1586);
    ATEST(0x1000,   "BLE  0x00001040",      0x2587);
    ATEST(0x1000,   "BNV  0x00001080",      0x4588);
    ATEST(0x1000,   "BNL  0x00000FF0",      0xFD89);
    ATEST(0x1000,   "BNE  0x00000FE0",      0xF58A);
    ATEST(0x1000,   "BH   0x00000FC0",      0xE58B);
    ATEST(0x1000,   "BP   0x00000F80",      0xC58C);
    ATEST(0x1000,   "BSA  0x00001004",      0x05AD);
    ATEST(0x1000,   "BGE  0x00001008",      0x05CE);
    ATEST(0x1000,   "BGT  0x0000100A",      0x05DF);
    // The program counter drops a carry out of its 24 bits, or 26 on the
    // V850E.
    if (v850e()) {
        ATEST(0x3FFFFF0, "BR 0x00000010", 0x1585);
        ATEST(0x0000000, "BR 0x03FFFFFE", 0xFDF5);
        ATEST(0x3FFFFFC, "JR 0x00000004", 0x0780, 0x0008);
    } else {
        ATEST(0xFFFFF0, "BR 0x00000010", 0x1585);
        ATEST(0x000000, "BR 0x00FFFFFE", 0xFDF5);
        ATEST(0xFFFFFC, "JR 0x00000004", 0x0780, 0x0008);
    }
}

void test_bit_manipulation() {
    TEST("SET1 0, 0[R1]",       0x07C1, 0x0000);
    TEST("SET1 7, -1[R31]",     0x3FDF, 0xFFFF);
    TEST("NOT1 1, 0x7FFF[R2]",  0x4FC2, 0x7FFF);
    TEST("NOT1 6, -0x8000[R3]", 0x77C3, 0x8000);
    TEST("CLR1 2, 0x1234[R4]",  0x97C4, 0x1234);
    TEST("CLR1 5, -0x1234[R5]", 0xAFC5, 0xEDCC);
    TEST("TST1 3, 16[R0]",      0xDFC0, 0x0010);
    TEST("TST1 4, -16[R6]",     0xE7C6, 0xFFF0);
}

void test_special() {
    TEST("LDSR R1, EIPC",  0x07E1, 0x0020);
    TEST("LDSR R2, EIPSW", 0x0FE2, 0x0020);
    TEST("LDSR R3, FEPC",  0x17E3, 0x0020);
    TEST("LDSR R4, FEPSW", 0x1FE4, 0x0020);
    TEST("LDSR R31, PSW",  0x2FFF, 0x0020);
    TEST("STSR EIPC, R1",  0x0FE0, 0x0040);
    TEST("STSR EIPSW, R2", 0x17E1, 0x0040);
    TEST("STSR FEPC, R3",  0x1FE2, 0x0040);
    TEST("STSR FEPSW, R4", 0x27E3, 0x0040);
    TEST("STSR ECR, R5",   0x2FE4, 0x0040);
    TEST("STSR PSW, R31",  0xFFE5, 0x0040);
    TEST("TRAP 0",         0x07E0, 0x0100);
    TEST("TRAP 31",        0x07FF, 0x0100);
    TEST("RETI",           0x07E0, 0x0140);
    TEST("HALT",           0x07E0, 0x0120);
    TEST("DI",             0x07E0, 0x0160);
    TEST("EI",             0x87E0, 0x0160);
    TEST("NOP",            0x0000);
}

// The other names Table 5-8 and Table 5-9 give a condition code, and the
// names Figure 2-1 gives some of the registers.
void test_alias() {
    ATEST(0x1000, "BC  0x000010FE", 0x7DF1);
    ATEST(0x1000, "BZ  0x00000F00", 0x8582);
    ATEST(0x1000, "BNC 0x00000FF0", 0xFD89);
    ATEST(0x1000, "BNZ 0x00000FE0", 0xF58A);
    TEST("SETF  L, R2",      0x17E1, 0x0000);
    TEST("SETF  NL, R2",     0x17E9, 0x0000);
    TEST("SETF  N, R2",      0x17E4, 0x0000);
    TEST("SETF  P, R2",      0x17EC, 0x0000);
    TEST("MOV   ZERO, SP",   0x1800);
    TEST("MOV   GP, TP",     0x2804);
    TEST("MOV   EP, LP",     0xF81E);
    TEST("SLD.W 4[R30], R1", 0x0D02);
    TEST("LDSR  R1, 5",      0x2FE1, 0x0020);
    TEST("STSR  4, R1",      0x0FE4, 0x0040);
}

void test_spaces() {
    TEST("LD.W 4 [ R1 ] , R2", 0x1721, 0x0005);
    TEST("JMP  [ R1 ]",        0x0061);
}

void test_symbol() {
    symtab.intern(0x1000, "label");
    symtab.intern(-2, "minus2");
    symtab.intern(30, "ep_disp");
    ATEST(0x1000, "BR   label",     0x0585);
    ATEST(0x0F00, "JARL label, LP", 0xFF80, 0x0100);
    TEST("MOV   minus2, R1",      0x0A1E);
    TEST("LD.W  minus2[R1], R2",  0x1721, 0xFFFF);
    TEST("SLD.H ep_disp[EP], R3", 0x1C0F);
    ATEST(0x1000, "BR .",       0x0585);
    ATEST(0x1000, "JR .+0x100", 0x0780, 0x0100);
}

void test_data_constant() {
    BTEST(".byte   -128, 255",  0x80, 0xFF);
    BTEST(".byte   'A', '\"'",  0x41, 0x22);
    BTEST(R"(.ascii "cat")",    0x63, 0x61, 0x74);
    BTEST(".short  0x1234",     0x34, 0x12);
    BTEST(".hword  -128, 255",  0x80, 0xFF, 0xFF, 0x00);
    BTEST(".word   0x12345678", 0x78, 0x56, 0x34, 0x12);
    BTEST(".long   -1",         0xFF, 0xFF, 0xFF, 0xFF);
    BTEST(".space  4");
}

void test_errors() {
    ERUI("NOSUCH R1, R2");
    // Appendix C gives a field holding r0 to another instruction or to none.
    ERRT("MOV     1, R0",     REGISTER_NOT_ALLOWED, "R0",     0x0201);
    ERRT("SATADD  1, R0",     REGISTER_NOT_ALLOWED, "R0",     0x0221);
    ERRT("MULH    1, R0",     REGISTER_NOT_ALLOWED, "R0",     0x02E1);
    ERRT("DIVH    R1, R0",    REGISTER_NOT_ALLOWED, "R0",     0x0041);
    ERRT("DIVH    R0, R1",    REGISTER_NOT_ALLOWED, "R0, R1", 0x0840);
    ERRT("SATSUBR R1, R0",    REGISTER_NOT_ALLOWED, "R0",     0x0081);
    ERRT("SATSUB  R1, R0",    REGISTER_NOT_ALLOWED, "R0",     0x00A1);
    ERRT("SATADD  R1, R0",    REGISTER_NOT_ALLOWED, "R0",     0x00C1);
    ERRT("MULH    R1, R0",    REGISTER_NOT_ALLOWED, "R0",     0x00E1);
    ERRT("MOVEA   1, R1, R0", REGISTER_NOT_ALLOWED, "R0",     0x0621, 0x0001);
    ERRT("MOVHI   1, R1, R0", REGISTER_NOT_ALLOWED, "R0",     0x0641, 0x0001);
    ERRT("SATSUBI 1, R1, R0", REGISTER_NOT_ALLOWED, "R0",     0x0661, 0x0001);
    ERRT("MULHI   1, R1, R0", REGISTER_NOT_ALLOWED, "R0",     0x06E1, 0x0001);
    ERRT("JARL    0x10, R0",  REGISTER_NOT_ALLOWED, "R0",     0x0780, 0x0010);
    // Immediates and displacements have to fit their fields.
    ERRT("MOV   16, R1",          OVERFLOW_RANGE, "16, R1",          0x0A10);
    ERRT("ADD   -17, R1",         OVERFLOW_RANGE, "-17, R1",         0x0A4F);
    ERRT("SHL   32, R1",          OVERFLOW_RANGE, "32, R1",          0x0AC0);
    ERRT("SHR   -1, R1",          OVERFLOW_RANGE, "-1, R1",          0x0A9F);
    ERRT("TRAP  32",              OVERFLOW_RANGE, "32",              0x07E0, 0x0100);
    ERRT("ADDI  0x8000, R1, R2",  OVERFLOW_RANGE, "0x8000, R1, R2",  0x1601, 0x8000);
    ERRT("ORI   0x10000, R1, R2", OVERFLOW_RANGE, "0x10000, R1, R2", 0x1681, 0x0000);
    ERRT("SET1  8, 0[R1]",        OVERFLOW_RANGE, "8, 0[R1]",        0x07C1, 0x0000);
    ERRT("LD.B  0x8000[R1], R2",  OVERFLOW_RANGE, "0x8000[R1], R2",  0x1701, 0x8000);
    ERRT("SLD.B 0x80[EP], R1",    OVERFLOW_RANGE, "0x80[EP], R1",    0x0B00);
    ERRT("SLD.H 0x100[EP], R1",   OVERFLOW_RANGE, "0x100[EP], R1",   0x0C00);
    // A halfword or word displacement leaves out the bits it does not use.
    ERRT("LD.H  1[R1], R2", OPERAND_NOT_ALIGNED, "1[R1], R2", 0x1721, 0x0000);
    ERRT("LD.W  3[R1], R2", OPERAND_NOT_ALIGNED, "3[R1], R2", 0x1721, 0x0003);
    ERRT("ST.H  R2, 1[R1]", OPERAND_NOT_ALIGNED, "1[R1]",     0x1761, 0x0000);
    ERRT("SLD.H 1[EP], R1", OPERAND_NOT_ALIGNED, "1[EP], R1", 0x0C00);
    ERRT("SLD.W 2[EP], R1", OPERAND_NOT_ALIGNED, "2[EP], R1", 0x0D00);
    ERRT("SST.W R1, 6[EP]", OPERAND_NOT_ALIGNED, "6[EP]",     0x0D03);
    // SLD and SST address through the element pointer only.
    ERRT("SLD.B 0[R1], R2",  OPERAND_NOT_ALLOWED,     "0[R1], R2");
    ERRT("LD.B  [R1], R2",   OPERAND_NOT_ALLOWED,     "[R1], R2");
    ERRT("LD.B  0[R32], R2", UNKNOWN_OPERAND,         "R32], R2");
    ERRT("JMP   [R1",        MISSING_CLOSING_BRACKET, "");
    // A branch target sits on a halfword boundary and within reach.
    AERRT(0x1000, "BR 0x1001",   OPERAND_NOT_ALIGNED, "0x1001",   0x0585);
    AERRT(0x1000, "BR 0x1100",   OPERAND_TOO_FAR,     "0x1100",   0x8585);
    AERRT(0x1000, "BR 0x0EFE",   OPERAND_TOO_FAR,     "0x0EFE",   0x7DF5);
    AERRT(0x1000, "JR 0x201000", OPERAND_TOO_FAR,     "0x201000", 0x07A0, 0x0000);
    // A target beyond the program counter is out of range.
    if (v850e()) {
        AERRT(0x1000, "JR 0x4000000", OVERFLOW_RANGE, "0x4000000", 0x07BF, 0xF000);
    } else {
        AERRT(0x1000, "JR 0x1000000", OVERFLOW_RANGE, "0x1000000", 0x07BF, 0xF000);
    }
    // A reserved system register, and the read-only ECR.
    ERRT("LDSR R1, ECR", REGISTER_NOT_ALLOWED, "ECR",    0x27E1, 0x0020);
    ERRT("LDSR R1, 4",   REGISTER_NOT_ALLOWED, "4",      0x27E1, 0x0020);
    ERRT("STSR 6, R1",   ILLEGAL_REGISTER,     "6, R1",  0x0FE6, 0x0040);
    ERRT("STSR 32, R1",  OVERFLOW_RANGE,       "32, R1", 0x0FE0, 0x0040);
    // A condition name is the operand of SETF only.
    ERRT("SETF 1, R1", OPERAND_NOT_ALLOWED, "1, R1");
    ERRT("MOV  Z, R1", OPERAND_NOT_ALLOWED, "Z, R1");
}

void test_undefined_symbol() {
    ERUS("MOV   undef, R1",     "undef, R1",     0x0A00);
    ERUS("MOVEA undef, R1, R2", "undef, R1, R2", 0x1621, 0x0000);
    ERUS("LD.W  undef[R1], R2", "undef[R1], R2", 0x1721, 0x0001);
    ERUS("SLD.W undef[EP], R2", "undef[EP], R2", 0x1500);
    AERUS(0x1000, "BR   undef",      "undef",      0x0585);
    AERUS(0x1000, "JARL undef, R31", "undef, R31", 0xFF80, 0x0000);
}

void run_tests(const char *cpu) {
    assembler.setCpu(cpu);
    RUN_TEST(test_cpu);
    RUN_TEST(test_load_store);
    RUN_TEST(test_arithmetic);
    RUN_TEST(test_saturated);
    RUN_TEST(test_logical);
    RUN_TEST(test_branch);
    RUN_TEST(test_bit_manipulation);
    RUN_TEST(test_special);
    RUN_TEST(test_alias);
    RUN_TEST(test_spaces);
    RUN_TEST(test_symbol);
    RUN_TEST(test_data_constant);
    RUN_TEST(test_errors);
    RUN_TEST(test_undefined_symbol);
}

// Local Variables:
// mode: c++
// c-basic-offset: 4
// tab-width: 4
// End:
// vim: set ft=cpp et ts=4 sw=4:
