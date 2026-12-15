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

#include "dis_cdp1802.h"
#include "dis_driver.h"
#include "dis_i8080.h"
#include "dis_i8086.h"
#include "dis_ins8070.h"
#include "dis_mc68000.h"
#include "dis_mc6805.h"
#include "dis_mc6809.h"
#include "dis_mos6502.h"
#include "dis_pdp8.h"
#include "dis_superh.h"
#include "dis_tlcs90.h"
#include "dis_tlcs900.h"
#include "dis_tms320f.h"
#include "dis_tms9900.h"
#include "dis_z8.h"
#include "dis_z8000.h"
#include "dis_tracer.h"
#include "stored_printer.h"
#include "test_driver_helper.h"
#include "test_memory.h"
#include "test_reader.h"

namespace libasm {
namespace driver {
namespace test {

using tracer::DisTracer;
using tracer::searchFlowTable;

void set_up() {}

void tear_down() {}

#define TRACE(_contents, _lines, _errors)                         \
    do {                                                          \
        TestReader contents("contents");                          \
        contents.add(_contents);                                  \
        TestReader lines("lines");                                \
        lines.add(_lines);                                        \
        TestReader errors("errors");                              \
        errors.add(_errors);                                      \
        StoredPrinter out, list, err;                             \
        tracer.trace(err);                                        \
        driver.disassemble(memory, "test.bin", out, list, err, &tracer); \
        for (size_t lineno = 1; lineno <= out.size(); lineno++)   \
            EQ("content", contents.readLine(), out.line(lineno)); \
        EQ("content eor", nullptr, contents.readLine());          \
        for (size_t lineno = 1; lineno <= list.size(); lineno++)  \
            EQ("line", lines.readLine(), list.line(lineno));      \
        EQ("line eor", nullptr, lines.readLine());                \
        for (size_t lineno = 1; lineno <= err.size(); lineno++)   \
            EQ("error", errors.readLine(), err.line(lineno));     \
        EQ("error eor", nullptr, errors.readLine());              \
    } while (0)

// Trace |_memory| with |_hints| and compare the source, without a list.
#define SOURCE(_name, _dis, _cpu, _memory, _hints, _contents)                             \
    do {                                                                                  \
        DisDriver driver{&_dis};                                                          \
        driver.setCpu(_cpu);                                                              \
        DisTracer tracer(_dis, *searchFlowTable(driver.current()->config().cpu_P()), _memory);\
        TestReader hints("hints");                                                        \
        hints.add(_hints);                                                                \
        StoredPrinter out, list, err;                                                     \
        EQ(_name, true, tracer.readHints(hints, err));                                    \
        EQ(_name, 0, tracer.trace(err));                                                  \
        driver.disassemble(_memory, "test.bin", out, list, err, &tracer);                 \
        TestReader contents("contents");                                                  \
        contents.add(_contents);                                                          \
        for (size_t lineno = 1; lineno <= out.size(); lineno++)                           \
            EQ(_name, contents.readLine(), out.line(lineno));                             \
        EQ(_name, nullptr, contents.readLine());                                          \
        EQ(_name, 0, err.size());                                                         \
    } while (0)

void fill(TestMemory &memory, uint32_t addr, std::initializer_list<uint8_t> bytes) {
    auto writer = memory.writer8(addr);
    for (const auto byte : bytes)
        writer.add(byte);
}

void test_i8080() {
    i8080::DisI8080 dis8080;
    DisDriver driver{&dis8080};
    driver.setCpu("8080");
    TestMemory memory;
    auto writer = memory.writer8(0x100);
    const uint8_t program[] = {
            0x31, 0x00, 0x02,  // LXI SP,0200H
            0xCD, 0x0C, 0x01,  // CALL 010CH
            0xC3, 0x10, 0x01,  // JMP 0110H
            0x48, 0x49, 0x00,  // "HI",0
            0x21, 0x09, 0x01,  // LXI H,0109H
            0xC9,              // RET
            0xCF,              // RST 1
            0x76,              // HLT
            0x00, 0x00,        // unreached
            0x16, 0x01,        // DW 0116H
            0xC9,              // RET
    };
    for (const auto byte : program)
        writer.add(byte);
    DisTracer tracer(dis8080, *searchFlowTable("8080"), memory);
    TestReader hints("hints");
    hints.add("entry 0x100 START\n"
              "ptr 0x10D        ; operand of LXI H\n"
              "codeptr 0x114\n");
    StoredPrinter err;
    EQ("hints", true, tracer.readHints(hints, err));

    TRACE(R"(      cpu   8080
      org   0100H
START:
      lxi   sp, 0200H
      call  L010C
      jmp   L0110
L0109:
      db    48H, 49H, 00H
L010C:
      lxi   h, L0109
      ret
L0110:
      rst   1
      hlt
      db    00H, 00H
      dw    L0116
L0116:
      ret
)",
            R"(       0 :                            cpu   8080
     100 :                            org   0100H
     100 :                    START:
     100 : 31 00 02                   lxi   sp, 0200H
     103 : CD 0C 01                   call  L010C
     106 : C3 10 01                   jmp   L0110
     109 :                    L0109:
     109 : 48 49 00                   db    48H, 49H, 00H
     10C :                    L010C:
     10C : 21 09 01                   lxi   h, L0109
     10F : C9                         ret
     110 :                    L0110:
     110 : CF                         rst   1
     111 : 76                         hlt
     112 : 00 00                      db    00H, 00H
     114 : 16 01                      dw    L0116
     116 :                    L0116:
     116 : C9                         ret
)",
            "");
}

void test_errors() {
    i8080::DisI8080 dis8080;
    DisDriver driver{&dis8080};
    driver.setCpu("8080");
    TestMemory memory;
    auto writer = memory.writer8(0x100);
    const uint8_t program[] = {
            0xC3, 0x01, 0x01,  // JMP 0101H
    };
    for (const auto byte : program)
        writer.add(byte);
    DisTracer tracer(dis8080, *searchFlowTable("8080"), memory);
    tracer.setLabelPrefix("X_");
    tracer.addEntry(0x100);

    TRACE(R"(      cpu   8080
      org   0100H
X_0100:
      jmp   X_0100+1
)",
            R"(       0 :                            cpu   8080
     100 :                            org   0100H
     100 :                    X_0100:
     100 : C3 01 01                   jmp   X_0100+1
)",
            "trace: 0x0101: path runs into an instruction\n");

    // Each fault is reported once, however many paths reach it.
    TestMemory memory2;
    auto writer2 = memory2.writer8(0x100);
    const uint8_t program2[] = {
            0xC2, 0x04, 0x01,  // JNZ 0104H
            0xCA, 0x04, 0x01,  // JZ 0104H, into itself
            0xC9,              // RET
    };
    for (const auto byte : program2)
        writer2.add(byte);
    DisTracer tracer2(dis8080, *searchFlowTable("8080"), memory2);
    tracer2.addEntry(0x100);
    StoredPrinter err2;
    EQ("once", 1, tracer2.trace(err2));
    EQ("once", 1, err2.size());
    EQ("once", "trace: 0x0104: path runs into an instruction", err2.line(1));

    TestReader hints("hints");
    hints.add("entry 0x100\n"
              "jump 0x100\n");
    StoredPrinter err;
    EQ("bad hint", false, tracer.readHints(hints, err));
    EQ("bad hint", "hints:2: invalid hint: jump 0x100", err.line(1));
}

void test_skip() {
    i8080::DisI8080 dis8080;
    DisDriver driver{&dis8080};
    driver.setCpu("8080");
    TestMemory memory;
    auto writer = memory.writer8(0x100);
    const uint8_t program[] = {
            0xCA, 0x06, 0x01,  // JZ 0106H
            0x3E, 0x01,        // MVI A,1
            0x01,              // DB 01H: LXI B skips MVI A,2
            0x3E, 0x02,        // MVI A,2
            0xC9,              // RET
    };
    for (const auto byte : program)
        writer.add(byte);
    const auto skipListing = R"(       0 :                            cpu   8080
     100 :                            org   0100H
     100 :                    L0100:
     100 : CA 06 01                   jz    L0106
     103 : 3E 01                      mvi   a, 1
     105 : 01                         db    01H
     106 :                    L0106:
     106 : 3E 02                      mvi   a, 2
     108 : C9                         ret
)";
    const auto skipContents = R"(      cpu   8080
      org   0100H
L0100:
      jz    L0106
      mvi   a, 1
      db    01H
L0106:
      mvi   a, 2
      ret
)";
    {
        // The skip opcode is traced first, then the skipped instruction.
        DisTracer tracer(dis8080, *searchFlowTable("8080"), memory);
        tracer.addEntry(0x100);
        TRACE(skipContents, skipListing, "");
    }
    {
        // The skipped instruction is traced first, then the skip opcode.
        DisTracer tracer(dis8080, *searchFlowTable("8080"), memory);
        tracer.addEntry(0x106);
        tracer.addEntry(0x100);
        TRACE(skipContents, skipListing, "");
    }

    mc6809::DisMc6809 dis6809;
    DisDriver driver6809{&dis6809};
    driver6809.setCpu("6809");
    TestMemory memory6809;
    auto writer6809 = memory6809.writer8(0x1000);
    const uint8_t program6809[] = {
            0x27, 0x01,  // BEQ $1003
            0x21,        // FCB $21: BRN skips CLRA
            0x4F,        // CLRA
            0x39,        // RTS
    };
    for (const auto byte : program6809)
        writer6809.add(byte);
    DisTracer tracer(dis6809, *searchFlowTable("6809"), memory6809);
    tracer.addEntry(0x1000);
    StoredPrinter out, list, err;
    tracer.trace(err);
    driver6809.disassemble(memory6809, "test.bin", out, list, err, &tracer);
    EQ("brn", "      fcb   $21", out.line(5));
    EQ("brn", "L1003:", out.line(6));
    EQ("brn", "      clra", out.line(7));
    EQ("brn", 0, err.size());

    z8::DisZ8 disz8;
    DisDriver driverz8{&disz8};
    driverz8.setCpu("Z8");
    TestMemory memoryz8;
    auto writerz8 = memoryz8.writer8(0xB000);
    const uint8_t programz8[] = {
            0x6B, 0x01,        // JR Z,%B003
            0x0D,              // DB %0D: JP F,%B00C skips CLR
            0xB0, 0x0C,        // CLR %0C
            0xAF,              // RET
            0x00, 0x00, 0x00,  // unreached
            0x00, 0x00, 0x00,
            0x00,              // %B00C, which no label names
    };
    for (const auto byte : programz8)
        writerz8.add(byte);
    DisTracer tracerz8(disz8, *searchFlowTable("Z8"), memoryz8);
    tracerz8.addEntry(0xB000);
    StoredPrinter outz8, listz8, errz8;
    tracerz8.trace(errz8);
    driverz8.disassemble(memoryz8, "test.bin", outz8, listz8, errz8, &tracerz8);
    EQ("jp f", "      db    %0D", outz8.line(5));
    EQ("jp f", "LB003:", outz8.line(6));
    EQ("jp f", "      db    %00, %00, %00, %00, %00, %00, %00", outz8.line(9));
    EQ("jp f", 9, outz8.size());
    EQ("jp f", 0, errz8.size());
}

void test_code_offset() {
    ins8070::DisIns8070 dis8070;
    DisDriver driver{&dis8070};
    driver.setCpu("8070");
    TestMemory memory;
    auto code = memory.writer8(0x0001);
    code.add(0x10);  // CALL 0
    code.add(0x07);  // inline argument
    code.add(0x5C);  // RET
    auto vector = memory.writer8(0x0020);
    vector.add(0x3F);  // DW 0040H-1
    vector.add(0x00);
    auto sub = memory.writer8(0x0040);
    sub.add(0x5C);  // RET
    DisTracer tracer(dis8070, *searchFlowTable("8070"), memory);
    tracer.addEntry(0x0001);
    tracer.addInline(0x0040, 1);

    TRACE(R"(      cpu   8070
      org   X'0001
L0001:
      call  0
      .byte X'07
      ret
      org   X'0020
      .dbyte    L0040-1
      org   X'0040
L0040:
      ret
)",
            R"(       0 :                            cpu   8070
       1 :                            org   X'0001
       1 :                    L0001:
       1 : 10                         call  0
       2 : 07                         .byte X'07
       3 : 5C                         ret
      20 :                            org   X'0020
      20 : 3F 00                      .dbyte    L0040-1
      40 :                            org   X'0040
      40 :                    L0040:
      40 : 5C                         ret
)",
            "");

    mos6502::DisMos6502 dis6502;
    DisDriver driver6502{&dis6502};
    driver6502.setCpu("6502");
    TestMemory memory6502;
    auto writer = memory6502.writer8(0x1000);
    const uint8_t program[] = {
            0x60,        // RTS
            0x02, 0x10,  // .word $1003-1, for an RTS dispatch
            0x60,        // RTS
    };
    for (const auto byte : program)
        writer.add(byte);
    DisTracer tracer6502(dis6502, *searchFlowTable("6502"), memory6502);
    TestReader hints("hints");
    hints.add("entry 0x1000\n"
              "codeptr 0x1001 1 1\n");
    StoredPrinter err;
    EQ("hints", true, tracer6502.readHints(hints, err));
    StoredPrinter out, list;
    tracer6502.trace(err);
    driver6502.disassemble(memory6502, "test.bin", out, list, err, &tracer6502);
    EQ("rts table", "      fdb   L1003-1", out.line(5));
    EQ("rts table", "L1003:", out.line(6));
    EQ("rts table", "      rts", out.line(7));
    EQ("rts table", 0, err.size());
}

void test_mc68000() {
    mc68000::DisMc68000 dis68000;
    DisDriver driver{&dis68000};
    driver.setCpu("68000");
    TestMemory memory;
    auto writer = memory.writer16(0x1000, ENDIAN_BIG);
    const uint16_t program[] = {
            0x6100, 0x0008,  // BSR.W $00100A
            0x6006,          // BRA $00100C
            0x4142, 0x4300,  // "ABC",0
            0x4E75,          // RTS
            0x4EF9, 0x0000, 0x1000,  // JMP $001000
    };
    for (const auto word : program)
        writer.add(word);
    DisTracer tracer(dis68000, *searchFlowTable("68000"), memory);
    tracer.addEntry(0x1000);

    TRACE(R"(      cpu         68000
      org         $001000
L001000:
      bsr.w       L00100A
      bra         L00100C
      dc.b        $41, $42, $43, $00
L00100A:
      rts
L00100C:
      jmp         (L001000).l
)",
            R"(       0 :                            cpu         68000
    1000 :                            org         $001000
    1000 :                    L001000:
    1000 : 6100 0008                  bsr.w       L00100A
    1004 : 6006                       bra         L00100C
    1006 : 4142 4300                  dc.b        $41, $42, $43, $00
    100A :                    L00100A:
    100A : 4E75                       rts
    100C :                    L00100C:
    100C : 4EF9 0000 1000             jmp         (L001000).l
)",
            "");
}

// An instruction shown as data to keep its page bit is still followed.
void test_pdp8_page_bit() {
    pdp8::DisPdp8 dispdp8;
    TestMemory memory;
    auto writer = memory.writer16(020 * 2, ENDIAN_BIG);
    const uint16_t program[] = {
            04223,  // JMS 0023
            05225,  // JMP 0025
            01234,
            00000,  // subroutine
            05623,  // JMP I 0023
            07402,  // HLT
    };
    for (const auto word : program)
        writer.add(word);
    SOURCE("page bit", dispdp8, "6100", memory, "entry 020\n", R"(      cpu   6100
      org   0020
L0020,
      4223
      5225
      001234
L0023,
      000000
L0024,
      5623
L0025,
      hlt
)");
}

void test_cdp1802() {
    cdp1802::DisCdp1802 dis1802;
    DisDriver driver{&dis1802};
    driver.setCpu("1802");
    TestMemory memory;
    auto writer = memory.writer8(0);
    const uint8_t program[] = {
            0xC0, 0x00, 0x04,  // LBR 0004H
            0xEE,              // unreached
            0xF8, 0x01,        // LDI 1
            0xCE,              // LSZ: may skip two bytes
            0x55, 0x66,        // STR 5; OUT 6
            0x38,              // SKP: skips one byte
            0x77,              // skipped
            0xC8,              // LSKP: skips two bytes
            0x88, 0x99,        // skipped
            0x00,              // IDL
            0x30, 0x04,        // BR 04H
            0x00, 0x04,        // DC A(0004H)
    };
    for (const auto byte : program)
        writer.add(byte);
    DisTracer tracer(dis1802, *searchFlowTable("1802"), memory);
    tracer.addEntry(0);
    tracer.addPointer(0x11, false);

    TRACE(R"(      cpu   1802
      org   X'0000'
L0000:
      lbr   L0004
      dc    X'EE'
L0004:
      ldi   1
      lsz
      str   5
      out   6
L0009:
      skp
      dc    X'77'
L000B:
      lskp
      dc    X'88', X'99'
L000E:
      idl
      br    L0004
      dc    A(L0004)
)",
            R"(       0 :                            cpu   1802
       0 :                            org   X'0000'
       0 :                    L0000:
       0 : C0 00 04                   lbr   L0004
       3 : EE                         dc    X'EE'
       4 :                    L0004:
       4 : F8 01                      ldi   1
       6 : CE                         lsz
       7 : 55                         str   5
       8 : 66                         out   6
       9 :                    L0009:
       9 : 38                         skp
       A : 77                         dc    X'77'
       B :                    L000B:
       B : C8                         lskp
       C : 88 99                      dc    X'88', X'99'
       E :                    L000E:
       E : 00                         idl
       F : 30 04                      br    L0004
      11 : 00 04                      dc    A(L0004)
)",
            "");
}

void test_tms320f() {
    tms320f::DisTms320f dis320f;
    DisDriver driver{&dis320f};
    driver.setCpu("320C30");
    TestMemory memory;
    auto writer = memory.writer32(0x100 * 4, ENDIAN_LITTLE);
    const uint32_t program[] = {
            0x61000105,  // BRD 105H: three delay slots
            0x08600001,  // LDI 1, R0
            0x08610002,  // LDI 2, R1
            0x08620003,  // LDI 3, R2
            0x12345678,  // unreached
            0x60000100,  // BR 100H
    };
    for (const auto word : program)
        writer.add(word);
    DisTracer tracer(dis320f, *searchFlowTable("320C30"), memory);

    TRACE(R"(      cpu      320c30
      org      000100H
L000100:
      brd      L000105
      ldi      1, r0
      ldi      2, r1
      ldi      3, r2
      .word    12345678H
L000105:
      br       L000100
)",
            R"(       0 :                            cpu      320c30
     100 :                            org      000100H
     100 :                    L000100:
     100 : 61000105                   brd      L000105
     101 : 08600001                   ldi      1, r0
     102 : 08610002                   ldi      2, r1
     103 : 08620003                   ldi      3, r2
     104 : 12345678                   .word    12345678H
     105 :                    L000105:
     105 : 60000100                   br       L000100
)",
            "");
}

void test_pdp8() {
    pdp8::DisPdp8 dispdp8;
    DisDriver driver{&dispdp8};
    driver.setCpu("6100");
    TestMemory memory;
    auto sub = memory.writer16(020 * 2, ENDIAN_BIG);
    const uint16_t subroutine[] = {
            00000,  // return address
            01030,  // TAD 0030
            05420,  // JMP I 0020
    };
    for (const auto word : subroutine)
        sub.add(word);
    memory.writer16(030 * 2, ENDIAN_BIG).add(00001);
    auto writer = memory.writer16(0200 * 2, ENDIAN_BIG);
    const uint16_t program[] = {
            04020,  // JMS 0020: runs from 0021
            06031,  // IOT 03 1
            05201,  // JMP 0201
            07640,  // unreached
    };
    for (const auto word : program)
        writer.add(word);
    DisTracer tracer(dispdp8, *searchFlowTable("6100"), memory);
    tracer.addEntry(0200);

    TRACE(R"(      cpu   6100
      org   0020
L0020,
      000000
L0021,
      tad   L0030
      jmp   i L0020
      org   0030
L0030,
      000001
      org   0200
L0200,
      jms   L0020
L0201,
      iot   03 1
      jmp   L0201
      007640
)",
            R"(       0 :                            cpu   6100
      20 :                            org   0020
      20 :                    L0020,
      20 : 0000                       000000
      21 :                    L0021,
      21 : 1030                       tad   L0030
      22 : 5420                       jmp   i L0020
      30 :                            org   0030
      30 :                    L0030,
      30 : 0001                       000001
     200 :                            org   0200
     200 :                    L0200,
     200 : 4020                       jms   L0020
     201 :                    L0201,
     201 : 6031                       iot   03 1
     202 : 5201                       jmp   L0201
     203 : 7640                       007640
)",
            "");
}

void test_w65c816() {
    mos6502::DisMos6502 dis6502;
    DisDriver driver{&dis6502};
    driver.setCpu("65816");
    TestMemory memory;
    auto writer = memory.writer8(0x1000);
    const uint8_t program[] = {
            0xC2, 0x30,        // REP #$30
            0xA9, 0x34, 0x12,  // LDA #$1234
            0x20, 0x0F, 0x10,  // JSR $100F
            0x78, 0x56,        // inline argument
            0xE2, 0x20,        // SEP #$20
            0xA9, 0x12,        // LDA #$12
            0xDB,              // STP
            0x60,              // RTS
    };
    for (const auto byte : program)
        writer.add(byte);
    DisTracer tracer(dis6502, *searchFlowTable("65816"), memory);
    tracer.addEntry(0x1000, "START");
    tracer.addInline(0x100F, 2);

    TRACE(R"(      cpu   65816
      org   $001000
START:
      rep   #$30
      longa on
      longi on
      lda   #$1234
      jsr   >L00100F
      fcb   $78, $56
      sep   #32
      longa off
      lda   #18
      stp
L00100F:
      longa on
      rts
)",
            R"(       0 :                            cpu   65816
    1000 :                            org   $001000
    1000 :                    START:
    1000 : C2 30                      rep   #$30
    1002 :                            longa on
    1002 :                            longi on
    1002 : A9 34 12                   lda   #$1234
    1005 : 20 0F 10                   jsr   >L00100F
    1008 : 78 56                      fcb   $78, $56
    100A : E2 20                      sep   #32
    100C :                            longa off
    100C : A9 12                      lda   #18
    100E : DB                         stp
    100F :                    L00100F:
    100F :                            longa on
    100F : 60                         rts
)",
            "");
}

void test_reset() {
    // An origin.
    i8080::DisI8080 dis8080;
    TestMemory m8080;
    fill(m8080, 0x0000, {0xC3, 0x10, 0x00});  // JMP 0010H
    fill(m8080, 0x0010, {0x76});              // HLT
    SOURCE("8080", dis8080, "8080", m8080, "", R"(      cpu   8080
      org   0000H
L0000:
      jmp   L0010
      org   0010H
L0010:
      hlt
)");
    // No reset address in memory: the first address.
    TestMemory m8080b;
    fill(m8080b, 0x0100, {0x76});
    SOURCE("first", dis8080, "8080", m8080b, "", R"(      cpu   8080
      org   0100H
L0100:
      hlt
)");
    // An entry goes without the reset.
    SOURCE("entry", dis8080, "8080", m8080, "entry 0x10\n", R"(      cpu   8080
      org   0000H
      db    0C3H, 10H, 00H
      org   0010H
L0010:
      hlt
)");

    // A vector.
    mos6502::DisMos6502 dis6502;
    TestMemory m6502;
    fill(m6502, 0xFFF0, {0x00, 0x60});              // RTS at $FFF1
    fill(m6502, 0xFFFA, {0xFF, 0xFF, 0xF1, 0xFF});  // NMI, RESET
    SOURCE("6502", dis6502, "6502", m6502, "", R"(      cpu   6502
      org   $FFF0
      fcb   $00
LFFF1:
      rts
      org   $FFFA
      fcb   $FF, $FF
      fdb   LFFF1
)");
    // An unprogrammed vector.
    TestMemory m6502b;
    fill(m6502b, 0xFFFA, {0x60, 0x60, 0xFF, 0xFF, 0xFF, 0xFF});
    SOURCE("erased", dis6502, "6502", m6502b, "", R"(      cpu   6502
      org   $FFFA
LFFFA:
      rts
      fcb   $60, $FF, $FF, $FF, $FF
)");

    // A vector at the top of the address space, as long as pc-bits makes it.
    mc6805::DisMc6805 dis6805;
    TestMemory m6805;
    fill(m6805, 0x1FF0, {0x81});        // RTS
    fill(m6805, 0x1FFE, {0x1F, 0xF0});  // RESET
    SOURCE("6805", dis6805, "6805", m6805, "", R"(      cpu   6805
      org   $1FF0
L1FF0:
      rts
      org   $1FFE
      fdb   L1FF0
)");

    // A far jump in real mode.
    i8086::DisI8086 dis8086;
    TestMemory m8086;
    fill(m8086, 0xFE05B, {0xF4});                          // HLT
    fill(m8086, 0xFFFF0, {0xEA, 0x5B, 0xE0, 0x00, 0xF0});  // JMP F000:E05B
    SOURCE("8086", dis8086, "8086", m8086, "", R"(      cpu     8086
      org     0FE05BH
LFE05B:
      hlt
      org     0FFFF0H
LFFFF0:
      jmp     0F000H:0E05BH
)");

    // A vector with a segment, which the pointer directive can't write.
    z8000::DisZ8000 disz8000;
    TestMemory mz8001;
    fill(mz8001, 0x000002, {0xC0, 0x00, 0x81, 0x00, 0x00, 0x10});
    fill(mz8001, 0x010010, {0x9E, 0x08});  // RET
    SOURCE("z8001", disz8000, "z8001", mz8001, "", R"(      cpu    z8001
      org    %000002
      byte   %C0, %00, %81, %00, %00, %10
      org    %010010
L010010:
      ret
)");

    // Z8002 code on a Z8001, whose vector is zero where the Z8002's is.
    TestMemory mz8002;
    fill(mz8002, 0x0002, {0x40, 0x00, 0x00, 0x00, 0x00, 0x10});
    fill(mz8002, 0x0010, {0x9E, 0x08});  // RET
    SOURCE("z8002", disz8000, "z8002", mz8002, "", R"(      cpu    z8002
      org    %0002
      byte   %40, %00, %00, %00
      word   L0010
      org    %0010
L0010:
      ret
)");

    // DIS takes the next byte as X and P.
    cdp1802::DisCdp1802 dis1802;
    TestMemory m1802;
    fill(m1802, 0x0000, {0x71, 0x00, 0x00});  // DIS; DC 0; IDL
    SOURCE("1802", dis1802, "1802", m1802, "", R"(      cpu   1802
      org   X'0000'
L0000:
      dis
      dc    X'00'
L0002:
      idl
)");
}

void test_tms99105() {
    tms9900::DisTms9900 dis9900;
    TestMemory memory;
    fill(memory, 0x0000, {
                 0xF0, 0x00, 0x00, 0x04,    // WP, PC
                 0x00, 0xBA, 0x00, 0x0A,    // BLSK R10,>000A
                 0x04, 0x5B,                // RT
                 0x04, 0x5B});              // RT
    SOURCE("blsk", dis9900, "99105", memory, "", R"(      cpu   99105
      org   >0000
      byte  >F0, >00
      data  L0004
L0004:
      blsk  r10, L000A
      b     *r11
L000A:
      b     *r11
)");
}

void test_align() {
    // The assembler aligns .data.l, so a pointer elsewhere is bytes.
    superh::DisSuperH dissh;
    TestMemory memory;
    fill(memory, 0x1000, {
                 0x00, 0x0B, 0x00, 0x09,    // RTS; NOP
                 0x00, 0x00, 0x10, 0x00,    // pointer
                 0x00, 0x00,                // alignment
                 0x00, 0x00, 0x10, 0x00});  // pointer
    SOURCE("superh", dissh, "sh-2", memory, "entry 0x1000 SUB\nptr 0x1004\nptr 0x100A\n",
            R"(      cpu    sh-2
      org    H'00001000
SUB:
      rts
      nop
      .data.l    SUB
      .data.b    H'00, H'00, H'00, H'00, H'10, H'00
)");
}

void test_never() {
    tlcs90::DisTlcs90 dis90;
    TestMemory m90;
    fill(m90, 0x0000, {
                 0xC0, 0x01,              // JR F
                 0xEB, 0x09, 0x00, 0xC0,  // JP F,0009H
                 0xEB, 0x09, 0x00, 0xD0,  // CALL F,0009H
                 0x1E});                  // RET
    SOURCE("tlcs90", dis90, "tlcs90", m90, "", R"(      cpu   tlcs90
      org   0000H
L0000:
      jr    f, L0002+1
L0002:
      jp    f, L0006+3
L0006:
      call  f, L0006+3
      ret
)");

    tlcs900::DisTlcs900 dis900;
    TestMemory m900;
    fill(m900, 0x8000, {
                 0x60, 0x01,              // JR F
                 0x70, 0x01, 0x00,        // JRL F
                 0xF1, 0x0E, 0x80, 0xD0,  // JP F,(800EH)
                 0xF1, 0x0E, 0x80, 0xE0,  // CALL F,(800EH)
                 0x0E, 0x00});            // RET
    SOURCE("tlcs900", dis900, "tlcs900", m900, "", R"(      cpu    tlcs900
      org    8000H
L8000:
      jr     f, L8002+1
L8002:
      jrl    f, L8005+1
L8005:
      jp     f, (L800E)
      call   f, (L800E)
      ret
L800E:
      db     00H
)");
}

void run_tests() {
    RUN_TEST(test_i8080);
    RUN_TEST(test_errors);
    RUN_TEST(test_skip);
    RUN_TEST(test_code_offset);
    RUN_TEST(test_mc68000);
    RUN_TEST(test_pdp8_page_bit);
    RUN_TEST(test_cdp1802);
    RUN_TEST(test_tms320f);
    RUN_TEST(test_pdp8);
    RUN_TEST(test_w65c816);
    RUN_TEST(test_reset);
    RUN_TEST(test_tms99105);
    RUN_TEST(test_align);
    RUN_TEST(test_never);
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
