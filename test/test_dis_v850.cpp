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
#include "test_dis_helper.h"

#include <string>

using namespace libasm;
using namespace libasm::v850;
using namespace libasm::test;

DisV850 disv850;
Disassembler &disassembler(disv850);

void set_up() {
    disassembler.reset();
}

void tear_down() {
    symtab.reset();
}

static bool v850e() {
    return strcmp("V850E", disassembler.config().cpu_P()) == 0;
}

void test_cpu() {
    const std::string cpu{disassembler.config().cpu_P()};

    EQUALS("cpu v850", true, disassembler.setCpu("v850"));
    EQUALS_P("cpu v850", "V850", disassembler.config().cpu_P());

    EQUALS("cpu v850e", true, disassembler.setCpu("v850e"));
    EQUALS_P("cpu v850e", "V850E", disassembler.config().cpu_P());

    disassembler.setCpu(cpu.c_str());
}

void test_load_store() {
    TEST("SLD.B", "0[EP], R1",         0x0B00);
    TEST("SLD.B", "0x7F[EP], R31",     0xFB7F);
    TEST("SLD.H", "0[EP], R2",         0x1400);
    TEST("SLD.H", "0xFE[EP], R3",      0x1C7F);
    TEST("SLD.W", "0[EP], R4",         0x2500);
    TEST("SLD.W", "0xFC[EP], R5",      0x2D7E);
    TEST("SST.B", "R1, 0[EP]",         0x0B80);
    TEST("SST.B", "R31, 0x7F[EP]",     0xFBFF);
    TEST("SST.H", "R2, 0x80[EP]",      0x14C0);
    TEST("SST.H", "R3, 0xFE[EP]",      0x1CFF);
    TEST("SST.W", "R4, 4[EP]",         0x2503);
    TEST("SST.W", "R5, 0xFC[EP]",      0x2D7F);
    TEST("LD.B",  "0[R1], R2",         0x1701, 0x0000);
    TEST("LD.B",  "-1[R31], R31",      0xFF1F, 0xFFFF);
    TEST("LD.B",  "0x7FFF[R0], R1",    0x0F00, 0x7FFF);
    TEST("LD.B",  "-0x8000[R2], R3",   0x1F02, 0x8000);
    TEST("LD.H",  "0[R1], R2",         0x1721, 0x0000);
    TEST("LD.H",  "0x7FFE[R4], R5",    0x2F24, 0x7FFE);
    TEST("LD.H",  "-0x8000[R6], R7",   0x3F26, 0x8000);
    TEST("LD.W",  "-2[R8], R9",        0x4F28, 0xFFFF);
    TEST("LD.W",  "0x7FFC[R10], R11",  0x5F2A, 0x7FFD);
    TEST("LD.W",  "-0x8000[R12], R13", 0x6F2C, 0x8001);
    TEST("ST.B",  "R2, 0[R1]",         0x1741, 0x0000);
    TEST("ST.B",  "R31, -1[R31]",      0xFF5F, 0xFFFF);
    TEST("ST.B",  "R3, 0x1234[R4]",    0x1F44, 0x1234);
    TEST("ST.H",  "R5, -0x1234[R6]",   0x2F66, 0xEDCC);
    TEST("ST.H",  "R7, 0x7FFE[R8]",    0x3F68, 0x7FFE);
    TEST("ST.W",  "R9, -0x8000[R10]",  0x4F6A, 0x8001);
    TEST("ST.W",  "R11, 0x7FFC[R12]",  0x5F6C, 0x7FFD);
}

void test_arithmetic() {
    TEST("MOV",   "R1, R2",          0x1001);
    TEST("MOV",   "R31, R0",         0x001F);
    TEST("MOV",   "-16, R1",         0x0A10);
    TEST("MOV",   "15, R31",         0xFA0F);
    TEST("MOVEA", "-0x8000, R1, R2", 0x1621, 0x8000);
    TEST("MOVEA", "0x7FFF, R0, R31", 0xFE20, 0x7FFF);
    TEST("MOVHI", "0xFFFF, R1, R2",  0x1641, 0xFFFF);
    TEST("MOVHI", "0x1234, R0, R31", 0xFE40, 0x1234);
    TEST("ADD",   "R1, R2",          0x11C1);
    TEST("ADD",   "R0, R0",          0x01C0);
    TEST("ADD",   "-16, R3",         0x1A50);
    TEST("ADD",   "15, R0",          0x024F);
    TEST("ADDI",  "-0x8000, R1, R2", 0x1601, 0x8000);
    TEST("ADDI",  "0x7FFF, R3, R0",  0x0603, 0x7FFF);
    TEST("SUB",   "R1, R2",          0x11A1);
    TEST("SUB",   "R31, R0",         0x01BF);
    TEST("SUBR",  "R1, R2",          0x1181);
    TEST("SUBR",  "R31, R0",         0x019F);
    TEST("MULH",  "R1, R2",          0x10E1);
    TEST("MULH",  "R0, R31",         0xF8E0);
    TEST("MULH",  "-16, R3",         0x1AF0);
    TEST("MULH",  "15, R31",         0xFAEF);
    TEST("MULHI", "-0x8000, R1, R2", 0x16E1, 0x8000);
    TEST("MULHI", "0x7FFF, R0, R31", 0xFEE0, 0x7FFF);
    TEST("DIVH",  "R1, R2",          0x1041);
    TEST("DIVH",  "R31, R31",        0xF85F);
    TEST("CMP",   "R1, R2",          0x11E1);
    TEST("CMP",   "R31, R0",         0x01FF);
    TEST("CMP",   "-16, R3",         0x1A70);
    TEST("CMP",   "15, R0",          0x026F);
    TEST("SETF",  "V, R1",           0x0FE0, 0x0000);
    TEST("SETF",  "C, R2",           0x17E1, 0x0000);
    TEST("SETF",  "Z, R3",           0x1FE2, 0x0000);
    TEST("SETF",  "NH, R4",          0x27E3, 0x0000);
    TEST("SETF",  "S, R5",           0x2FE4, 0x0000);
    TEST("SETF",  "T, R6",           0x37E5, 0x0000);
    TEST("SETF",  "LT, R7",          0x3FE6, 0x0000);
    TEST("SETF",  "LE, R8",          0x47E7, 0x0000);
    TEST("SETF",  "NV, R9",          0x4FE8, 0x0000);
    TEST("SETF",  "NC, R10",         0x57E9, 0x0000);
    TEST("SETF",  "NZ, R11",         0x5FEA, 0x0000);
    TEST("SETF",  "H, R12",          0x67EB, 0x0000);
    TEST("SETF",  "NS, R13",         0x6FEC, 0x0000);
    TEST("SETF",  "SA, R14",         0x77ED, 0x0000);
    TEST("SETF",  "GE, R15",         0x7FEE, 0x0000);
    TEST("SETF",  "GT, R0",          0x07EF, 0x0000);
}

void test_saturated() {
    TEST("SATADD",  "R1, R2",          0x10C1);
    TEST("SATADD",  "R0, R31",         0xF8C0);
    TEST("SATADD",  "-16, R3",         0x1A30);
    TEST("SATADD",  "15, R31",         0xFA2F);
    TEST("SATSUB",  "R1, R2",          0x10A1);
    TEST("SATSUB",  "R0, R31",         0xF8A0);
    TEST("SATSUBI", "-0x8000, R1, R2", 0x1661, 0x8000);
    TEST("SATSUBI", "0x7FFF, R0, R31", 0xFE60, 0x7FFF);
    TEST("SATSUBR", "R1, R2",          0x1081);
    TEST("SATSUBR", "R0, R31",         0xF880);
}

void test_logical() {
    TEST("TST",  "R1, R2",         0x1161);
    TEST("TST",  "R31, R0",        0x017F);
    TEST("OR",   "R1, R2",         0x1101);
    TEST("OR",   "R31, R0",        0x011F);
    TEST("ORI",  "0xFFFF, R1, R2", 0x1681, 0xFFFF);
    TEST("ORI",  "0, R0, R0",      0x0680, 0x0000);
    TEST("AND",  "R1, R2",         0x1141);
    TEST("AND",  "R31, R0",        0x015F);
    TEST("ANDI", "0x8000, R1, R2", 0x16C1, 0x8000);
    TEST("ANDI", "0x7FFF, R0, R0", 0x06C0, 0x7FFF);
    TEST("XOR",  "R1, R2",         0x1121);
    TEST("XOR",  "R31, R0",        0x013F);
    TEST("XORI", "0xABCD, R1, R2", 0x16A1, 0xABCD);
    TEST("XORI", "1, R0, R0",      0x06A0, 0x0001);
    TEST("NOT",  "R1, R2",         0x1021);
    TEST("NOT",  "R31, R0",        0x003F);
    TEST("SHL",  "R1, R2",         0x17E1, 0x00C0);
    TEST("SHL",  "R31, R0",        0x07FF, 0x00C0);
    TEST("SHL",  "0, R3",          0x1AC0);
    TEST("SHL",  "31, R0",         0x02DF);
    TEST("SHR",  "R1, R2",         0x17E1, 0x0080);
    TEST("SHR",  "R31, R0",        0x07FF, 0x0080);
    TEST("SHR",  "0, R3",          0x1A80);
    TEST("SHR",  "31, R0",         0x029F);
    TEST("SAR",  "R1, R2",         0x17E1, 0x00A0);
    TEST("SAR",  "R31, R0",        0x07FF, 0x00A0);
    TEST("SAR",  "0, R3",          0x1AA0);
    TEST("SAR",  "31, R0",         0x02BF);
}

void test_branch() {
    TEST("JMP", "[R1]",  0x0061);
    TEST("JMP", "[R31]", 0x007F);
    ATEST(0x1000,   "JR",   "0x00001000",      0x0780, 0x0000);
    ATEST(0x1000,   "JR",   "0x00200FFE",      0x079F, 0xFFFE);
    ATEST(0x200000, "JR",   "0x00000000",      0x07A0, 0x0000);
    ATEST(0x1000,   "JARL", "0x00001004, R31", 0xFF80, 0x0004);
    ATEST(0x1000,   "JARL", "0x00200FFE, R1",  0x0F9F, 0xFFFE);
    ATEST(0x200000, "JARL", "0x00000000, R31", 0xFFA0, 0x0000);
    ATEST(0x1000,   "BV",   "0x00001000",      0x0580);
    ATEST(0x1000,   "BL",   "0x000010FE",      0x7DF1);
    ATEST(0x1000,   "BE",   "0x00000F00",      0x8582);
    ATEST(0x1000,   "BNH",  "0x00001002",      0x0593);
    ATEST(0x1000,   "BN",   "0x00000FFE",      0xFDF4);
    ATEST(0x1000,   "BR",   "0x00001010",      0x0D85);
    ATEST(0x1000,   "BLT",  "0x00001020",      0x1586);
    ATEST(0x1000,   "BLE",  "0x00001040",      0x2587);
    ATEST(0x1000,   "BNV",  "0x00001080",      0x4588);
    ATEST(0x1000,   "BNL",  "0x00000FF0",      0xFD89);
    ATEST(0x1000,   "BNE",  "0x00000FE0",      0xF58A);
    ATEST(0x1000,   "BH",   "0x00000FC0",      0xE58B);
    ATEST(0x1000,   "BP",   "0x00000F80",      0xC58C);
    ATEST(0x1000,   "BSA",  "0x00001004",      0x05AD);
    ATEST(0x1000,   "BGE",  "0x00001008",      0x05CE);
    ATEST(0x1000,   "BGT",  "0x0000100A",      0x05DF);
    // The program counter drops a carry out of its 24 bits, or 26 on the
    // V850E.
    if (v850e()) {
        ATEST(0x3FFFFF0, "BR", "0x00000010", 0x1585);
        ATEST(0x0000000, "BR", "0x03FFFFFE", 0xFDF5);
        ATEST(0x3FFFFFC, "JR", "0x00000004", 0x0780, 0x0008);
        ATEST(0x0FFFFF0, "BR", "0x01000010", 0x1585);
    } else {
        ATEST(0xFFFFF0, "BR", "0x00000010", 0x1585);
        ATEST(0x000000, "BR", "0x00FFFFFE", 0xFDF5);
        ATEST(0xFFFFFC, "JR", "0x00000004", 0x0780, 0x0008);
    }
}

void test_bit_manipulation() {
    TEST("SET1", "0, 0[R1]",       0x07C1, 0x0000);
    TEST("SET1", "7, -1[R31]",     0x3FDF, 0xFFFF);
    TEST("NOT1", "1, 0x7FFF[R2]",  0x4FC2, 0x7FFF);
    TEST("NOT1", "6, -0x8000[R3]", 0x77C3, 0x8000);
    TEST("CLR1", "2, 0x1234[R4]",  0x97C4, 0x1234);
    TEST("CLR1", "5, -0x1234[R5]", 0xAFC5, 0xEDCC);
    TEST("TST1", "3, 16[R0]",      0xDFC0, 0x0010);
    TEST("TST1", "4, -16[R6]",     0xE7C6, 0xFFF0);
}

void test_special() {
    TEST("LDSR", "R1, EIPC",  0x07E1, 0x0020);
    TEST("LDSR", "R2, EIPSW", 0x0FE2, 0x0020);
    TEST("LDSR", "R3, FEPC",  0x17E3, 0x0020);
    TEST("LDSR", "R4, FEPSW", 0x1FE4, 0x0020);
    TEST("LDSR", "R31, PSW",  0x2FFF, 0x0020);
    TEST("STSR", "EIPC, R1",  0x0FE0, 0x0040);
    TEST("STSR", "EIPSW, R2", 0x17E1, 0x0040);
    TEST("STSR", "FEPC, R3",  0x1FE2, 0x0040);
    TEST("STSR", "FEPSW, R4", 0x27E3, 0x0040);
    TEST("STSR", "ECR, R5",   0x2FE4, 0x0040);
    TEST("STSR", "PSW, R31",  0xFFE5, 0x0040);
    TEST("TRAP", "0",         0x07E0, 0x0100);
    TEST("TRAP", "31",        0x07FF, 0x0100);
    TEST("RETI", "",          0x07E0, 0x0140);
    TEST("HALT", "",          0x07E0, 0x0120);
    TEST("DI",   "",          0x07E0, 0x0160);
    TEST("EI",   "",          0x87E0, 0x0160);
    TEST("NOP",  "",          0x0000);
}

// The instructions the V850E adds (Table 1-1).  The V850 leaves their
// encodings undefined or gives them to an instruction writing r0, which the
// manual tells not to write (Appendix D).
void test_v850e() {
    if (v850e()) {
            TEST("SLD.BU",  "0[EP], R1",                           0x0860);
            TEST("SLD.BU",  "15[EP], R31",                         0xF86F);
            TEST("SLD.HU",  "2[EP], R2",                           0x1071);
            TEST("SLD.HU",  "30[EP], R30",                         0xF07F);
            TEST("LD.BU",   "0[R3], R4",                           0x2783, 0x0001);
            TEST("LD.BU",   "-1[R5], R6",                          0x37A5, 0xFFFF);
            TEST("LD.BU",   "0x7FFF[R7], R8",                      0x47A7, 0x7FFF);
            TEST("LD.BU",   "-0x8000[R9], R10",                    0x5789, 0x8001);
            TEST("LD.HU",   "0x7FFE[R11], R12",                    0x67EB, 0x7FFF);
            TEST("LD.HU",   "-2[R13], R14",                        0x77ED, 0xFFFF);
            TEST("MOV",     "0x12345678, R15",                     0x062F, 0x5678, 0x1234);
            TEST("MOV",     "0x80000000, R16",                     0x0630, 0x0000, 0x8000);
            TEST("MOV",     "16, R0",                              0x0620, 0x0010, 0x0000);
            TEST("MOV",     "0xFFFFFFEF, R1",                      0x0621, 0xFFEF, 0xFFFF);
            TEST("MUL",     "R17, R18, R19",                       0x97F1, 0x9A20);
            TEST("MUL",     "-256, R20, R21",                      0xA7E0, 0xAA60);
            TEST("MUL",     "255, R22, R23",                       0xB7FF, 0xBA5C);
            TEST("MULU",    "R24, R25, R26",                       0xCFF8, 0xD222);
            TEST("MULU",    "511, R27, R28",                       0xDFFF, 0xE27E);
            TEST("MULU",    "0, R29, R30",                         0xEFE0, 0xF242);
            TEST("DIV",     "R31, R1, R2",                         0x0FFF, 0x12C0);
            TEST("DIVH",    "R3, R4, R5",                          0x27E3, 0x2A80);
            TEST("DIVH",    "R0, R0, R0",                          0x07E0, 0x0280);
            TEST("DIVHU",   "R6, R7, R8",                          0x3FE6, 0x4282);
            TEST("DIVU",    "R9, R10, R11",                        0x57E9, 0x5AC2);
            TEST("CMOV",    "V, R12, R13, R14",                    0x6FEC, 0x7320);
            TEST("CMOV",    "GT, R15, R16, R17",                   0x87EF, 0x8B3E);
            TEST("CMOV",    "NZ, -16, R18, R19",                   0x97F0, 0x9B14);
            TEST("CMOV",    "SA, 15, R20, R21",                    0xA7EF, 0xAB1A);
            TEST("SASF",    "C, R22",                              0xB7E1, 0x0200);
            TEST("SASF",    "GE, R0",                              0x07EE, 0x0200);
            TEST("ZXB",     "R24",                                 0x0098);
            TEST("ZXB",     "R0",                                  0x0080);
            TEST("ZXH",     "R25",                                 0x00D9);
            TEST("SXB",     "R26",                                 0x00BA);
            TEST("SXH",     "R27",                                 0x00FB);
            TEST("BSH",     "R28, R29",                            0xE7E0, 0xEB42);
            TEST("BSW",     "R30, R31",                            0xF7E0, 0xFB40);
            TEST("HSW",     "R1, R2",                              0x0FE0, 0x1344);
            TEST("SET1",    "R3, [R4]",                            0x1FE4, 0x00E0);
            TEST("NOT1",    "R5, [R6]",                            0x2FE6, 0x00E2);
            TEST("CLR1",    "R7, [R8]",                            0x3FE8, 0x00E4);
            TEST("TST1",    "R9, [R10]",                           0x4FEA, 0x00E6);
            TEST("STSR",    "CTPC, R11",                           0x5FF0, 0x0040);
            TEST("STSR",    "CTPSW, R12",                          0x67F1, 0x0040);
            TEST("STSR",    "DBPC, R13",                           0x6FF2, 0x0040);
            TEST("STSR",    "DBPSW, R14",                          0x77F3, 0x0040);
            TEST("STSR",    "CTBP, R15",                           0x7FF4, 0x0040);
            TEST("LDSR",    "R16, CTPC",                           0x87F0, 0x0020);
            TEST("LDSR",    "R17, CTPSW",                          0x8FF1, 0x0020);
            TEST("LDSR",    "R18, DBPC",                           0x97F2, 0x0020);
            TEST("LDSR",    "R19, DBPSW",                          0x9FF3, 0x0020);
            TEST("LDSR",    "R20, CTBP",                           0xA7F4, 0x0020);
            TEST("SWITCH",  "R21",                                 0x0055);
            TEST("SWITCH",  "R31",                                 0x005F);
            TEST("CALLT",   "0",                                   0x0200);
            TEST("CALLT",   "63",                                  0x023F);
            TEST("CTRET",   "",                                    0x07E0, 0x0144);
            TEST("PREPARE", "{}, 0",                               0x0780, 0x0001);
            TEST("PREPARE", "{R20}, 31",                           0x07BE, 0x0801);
            TEST("PREPARE", "{R20-R31}, 1",                        0x0783, 0xFFE1);
            TEST("PREPARE", "{R20-R22, R24, R26-R27, R29-R31}, 2", 0x0785, 0xBE61);
            TEST("PREPARE", "{R21, R23, R25, R28, R30}, 3, SP",    0x0787, 0x4583);
            TEST("PREPARE", "{R31}, 4, 0x1234",                    0x0788, 0x002B, 0x1234);
            TEST("PREPARE", "{R31}, 5, -0x8000",                   0x078A, 0x002B, 0x8000);
            TEST("PREPARE", "{R31}, 6, 0x12340000",                0x078C, 0x0033, 0x1234);
            TEST("PREPARE", "{R31}, 7, 0x12345678",                0x078E, 0x003B, 0x5678, 0x1234);
            TEST("PREPARE", "{R30}, 8, 0xFFFF0001",                0x0791, 0x001B, 0x0001, 0xFFFF);
            TEST("DISPOSE", "0, {}",                               0x0640, 0x0000);
            TEST("DISPOSE", "31, {R20-R31}",                       0x067F, 0xFFE0);
            TEST("DISPOSE", "8, {R20, R22-R23, R30}",              0x0651, 0x0B00);
            TEST("DISPOSE", "9, {R25, R31}, [R31]",                0x0652, 0x403F);
            TEST("DISPOSE", "10, {R29}, [R1]",                     0x0654, 0x0041);
    } else {
        UNKN(0x0860);          // SLD.BU 0[EP], R1
        UNKN(0x1071);          // SLD.HU 2[EP], R2
        UNKN(0x2783, 0x0001);  // LD.BU 0[R3], R4
        UNKN(0x67EB, 0x7FFF);  // LD.HU 0x7FFE[R11], R12
        UNKN(0x062F, 0x5678);  // MOV 0x12345678, R15
        UNKN(0x97F1, 0x9A20);  // MUL R17, R18, R19
        UNKN(0xA7E0, 0xAA60);  // MUL -256, R20, R21
        UNKN(0x0FFF, 0x12C0);  // DIV R31, R1, R2
        UNKN(0x6FEC, 0x7320);  // CMOV V, R12, R13, R14
        UNKN(0x97F0, 0x9B14);  // CMOV NZ, -16, R18, R19
        UNKN(0xB7E1, 0x0200);  // SASF C, R22
        UNKN(0x0098);          // ZXB R24
        UNKN(0x00D9);          // ZXH R25
        UNKN(0x00BA);          // SXB R26
        UNKN(0x00FB);          // SXH R27
        UNKN(0xE7E0, 0xEB42);  // BSH R28, R29
        UNKN(0x1FE4, 0x00E0);  // SET1 R3, [R4]
        UNKN(0x0055);          // SWITCH R21
        UNKN(0x023F);          // CALLT 63
        UNKN(0x07E0, 0x0144);  // CTRET
        UNKN(0x0783, 0xFFE1);  // PREPARE {R20-R31}, 1
        UNKN(0x067F, 0xFFE0);  // DISPOSE 31, {R20-R31}
        ERRT("STSR", "16",      ILLEGAL_REGISTER, "16", 0x5FF0, 0x0040);
        ERRT("LDSR", "R20, 20", ILLEGAL_REGISTER, "20", 0xA7F4, 0x0020);
    }
}

// r3 is the stack pointer (Figure 2-1); the sp-alias option writes it as SP.
void test_sp_alias() {
    TEST("MOV", "R3, R1", 0x0803);

    disassembler.setOption("sp-alias", "enable");
    TEST("MOV",  "SP, R1",      0x0803);
    TEST("MOV",  "R1, SP",      0x1801);
    TEST("ADD",  "-4, SP",      0x1A5C);
    TEST("ADDI", "16, SP, SP",  0x1E03, 0x0010);
    TEST("LD.W", "-4[SP], R2",  0x1723, 0xFFFD);
    TEST("SET1", "1, 0[SP]",    0x0FC3, 0x0000);
    TEST("JMP",  "[SP]",        0x0063);
    if (v850e()) {
        TEST("DIV",     "R1, SP, SP",     0x1FE1, 0x1AC0);
        TEST("PREPARE", "{R20}, 1, SP",   0x0782, 0x0803);
        TEST("DISPOSE", "1, {R20}, [SP]", 0x0642, 0x0803);
    }
}

// An immediate held in a longer form than it needs assembles back to the
// shorter one, so the canonical-imm option, which the test generator sets,
// turns it down.
void test_canonical_imm() {
    if (!v850e())
        return;
    TEST("MOV",     "15, R1",            0x0621, 0x000F, 0x0000);
    TEST("PREPARE", "{}, 0, 0",          0x0780, 0x0013, 0x0000);
    TEST("PREPARE", "{}, 0, 0x00001234", 0x0780, 0x001B, 0x1234, 0x0000);
    TEST("PREPARE", "{}, 0, 0x56780000", 0x0780, 0x001B, 0x0000, 0x5678);
    disassembler.setOption("canonical-imm", "enable");
    TEST("MOV", "16, R1",         0x0621, 0x0010, 0x0000);
    TEST("MOV", "0xFFFFFFEF, R1", 0x0621, 0xFFEF, 0xFFFF);
    ERRT("MOV", "", ILLEGAL_OPERAND_MODE, "", 0x0621, 0x000F, 0x0000);
    ERRT("MOV", "", ILLEGAL_OPERAND_MODE, "", 0x0621, 0xFFF0, 0xFFFF);
    TEST("PREPARE", "{}, 0, 0x00010000", 0x0780, 0x0013, 0x0001);
    ERRT("PREPARE", "{}, 0, ", ILLEGAL_OPERAND_MODE, "", 0x0780, 0x0013, 0x0000);
    TEST("PREPARE", "{}, 0, 0x12345678", 0x0780, 0x001B, 0x5678, 0x1234);
    ERRT("PREPARE", "{}, 0, ", ILLEGAL_OPERAND_MODE, "", 0x0780, 0x001B, 0x1234, 0x0000);
    ERRT("PREPARE", "{}, 0, ", ILLEGAL_OPERAND_MODE, "", 0x0780, 0x001B, 0x8000, 0xFFFF);
    ERRT("PREPARE", "{}, 0, ", ILLEGAL_OPERAND_MODE, "", 0x0780, 0x001B, 0x0000, 0x5678);
}

// Encodings the manual leaves undefined on both CPUs (Appendix C), and those
// whose register field holds r0 where the manual tells not to write it.
void test_illegal() {
    UNKN(0x02E5);          // MULH imm5, r0
    UNKN(0x0840);          // DIVH r0, r1
    UNKN(0x06E1, 0x1234);  // MULHI imm16, r1, r0
    UNKN(0x07E1, 0x0001);  // bit 16 set in the Extend 1 row, reg2 r0
    // The undefined slots of Extend 1, the PSW operations and the return
    // instructions.
    UNKN(0x07E0, 0x0060);
    UNKN(0x07E0, 0x0160 | 0x0004);
    UNKN(0x0FE0, 0x0160);
    UNKN(0xC7E0, 0x0160);
    UNKN(0x07E0, 0x0146);
    UNKN(0x07E0, 0x0348);
    UNKN(0x07E0, 0x0360);
    UNKN(0x07E0, 0x0380);
    UNKN(0x07E0, 0xFFE0);
    if (v850e())
        return;
    // Appendix C gives these to instructions the V850E adds.
    UNKN(0x0205);          // MOV imm5, r0
    UNKN(0x0225);          // SATADD imm5, r0
    UNKN(0x0041);          // DIVH r1, r0
    UNKN(0x0081);          // SATSUBR r1, r0
    UNKN(0x00A1);          // SATSUB r1, r0
    UNKN(0x00C1);          // SATADD r1, r0
    UNKN(0x00E1);          // MULH r1, r0
    UNKN(0x0621, 0x1234);  // MOVEA imm16, r1, r0
    UNKN(0x0641, 0x1234);  // MOVHI imm16, r1, r0
    UNKN(0x0661, 0x1234);  // SATSUBI imm16, r1, r0
    UNKN(0x0861);          // JMP with reg2
    UNKN(0xF86F);
    UNKN(0x0F81, 0x0001);  // bit 16 set in the JR/JARL row
    UNKN(0x0FE1, 0x0001);  // bit 16 set in the Extend 1 row
    UNKN(0x07E0, 0x00E0);
    UNKN(0x07E0, 0x0144);
    UNKN(0x07E0, 0x0200);
    UNKN(0x07E0, 0x0220);
    UNKN(0x07E0, 0x0300);
}

// A field the manual leaves reserved must read zero, so that what is
// disassembled assembles back to the same code.
void test_reserved_field() {
    UNKN(0x0FF0, 0x0000);  // SETF with bit 4 set
    UNKN(0x0FE1, 0x0820);  // LDSR
    UNKN(0x0FE1, 0x0840);  // STSR
    UNKN(0x0FE1, 0x8080);  // SHR
    UNKN(0x0FE0, 0x0100);  // TRAP
    UNKN(0x07E1, 0x0120);  // HALT
    UNKN(0x07E0, 0x0141);  // RETI
    if (!v850e())
        return;
    UNKN(0x0FE1, 0x12C4);  // DIV
    UNKN(0x0FE1, 0x1360);  // the undefined slot after BSW
    UNKN(0x0FE1, 0x1340);  // BSW with reg1
    UNKN(0x07E0, 0x01E0);  // SASF row with bits 22-21
    UNKN(0x0FE0, 0x0144);  // CTRET
}

// A reserved system register leaves the result undefined, and LDSR may not
// write ECR (Table 2-1).
void test_system_register() {
    ERRT("LDSR", "R1, 4",  ILLEGAL_REGISTER, "4",  0x27E1, 0x0020);
    ERRT("LDSR", "R1, 6",  ILLEGAL_REGISTER, "6",  0x37E1, 0x0020);
    ERRT("LDSR", "R1, 31", ILLEGAL_REGISTER, "31", 0xFFE1, 0x0020);
    ERRT("STSR", "6",      ILLEGAL_REGISTER, "6",  0x0FE6, 0x0040);
    ERRT("STSR", "15",     ILLEGAL_REGISTER, "15", 0x0FEF, 0x0040);
    ERRT("STSR", "21",     ILLEGAL_REGISTER, "21", 0x0FF5, 0x0040);
}

// An instruction whose later halfwords the memory does not hold is a
// truncated instruction rather than an illegal one.
void test_no_memory() {
    NMEM("", "", "", 0x1621);
    NMEM("", "", "", 0x07E0);
    if (!v850e())
        return;
    NMEM("MOV",     "",           "", 0x062F, 0x5678);
    NMEM("PREPARE", "{R31}, 4, ", "", 0x0788, 0x002B);
    NMEM("PREPARE", "{R31}, 7, ", "", 0x078E, 0x003B, 0x5678);
}

void run_tests(const char *cpu) {
    disassembler.setCpu(cpu);
    RUN_TEST(test_cpu);
    RUN_TEST(test_load_store);
    RUN_TEST(test_arithmetic);
    RUN_TEST(test_saturated);
    RUN_TEST(test_logical);
    RUN_TEST(test_branch);
    RUN_TEST(test_bit_manipulation);
    RUN_TEST(test_special);
    RUN_TEST(test_v850e);
    RUN_TEST(test_sp_alias);
    RUN_TEST(test_canonical_imm);
    RUN_TEST(test_illegal);
    RUN_TEST(test_reserved_field);
    RUN_TEST(test_system_register);
    RUN_TEST(test_no_memory);
}

// Local Variables:
// mode: c++
// c-basic-offset: 4
// tab-width: 4
// End:
// vim: set ft=cpp et ts=4 sw=4:
