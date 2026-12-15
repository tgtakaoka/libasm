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

// Checks flow tables against binaries: prints, for each mnemonic, how its
// flow row classifies it, or the start of every instruction as trace hints.

#include <cstdio>
#include <cstring>
#include <map>
#include <set>
#include <string>
#include <vector>

#include "bin_decoder.h"
#include "bin_memory.h"
#include "dis_am29000.h"
#include "dis_c166.h"
#include "dis_cdp1802.h"
#include "dis_cp1600.h"
#include "dis_f3850.h"
#include "dis_h16.h"
#include "dis_h8300.h"
#include "dis_h8500.h"
#include "dis_i8048.h"
#include "dis_i8051.h"
#include "dis_i8080.h"
#include "dis_i8086.h"
#include "dis_i8096.h"
#include "dis_i960.h"
#include "dis_ins8060.h"
#include "dis_ins8070.h"
#include "dis_mc6800.h"
#include "dis_mc68000.h"
#include "dis_mc6805.h"
#include "dis_mc6809.h"
#include "dis_mc68hc12.h"
#include "dis_mc68hc16.h"
#include "dis_mn1610.h"
#include "dis_mos6502.h"
#include "dis_ns32000.h"
#include "dis_pdp11.h"
#include "dis_pdp8.h"
#include "dis_scn2650.h"
#include "dis_superh.h"
#include "dis_tlcs90.h"
#include "dis_tlcs900.h"
#include "dis_tms320.h"
#include "dis_tms320f.h"
#include "dis_tms370.h"
#include "dis_tms7000.h"
#include "dis_tms9900.h"
#include "dis_tracer.h"
#include "dis_v850.h"
#include "dis_z280.h"
#include "dis_z380.h"
#include "dis_z8.h"
#include "dis_z80.h"
#include "dis_z8000.h"
#include "file_reader.h"

using namespace libasm;
using namespace libasm::driver;
using namespace libasm::tracer;

namespace {

cdp1802::DisCdp1802 dis1802;
cp1600::DisCp1600 dis1600;
f3850::DisF3850 dis3850;
h16::DisH16 dish16;
h8300::DisH8300 dish8300;
h8500::DisH8500 dish8500;
i8048::DisI8048 dis8048;
i8051::DisI8051 dis8051;
i8080::DisI8080 dis8080;
i8086::DisI8086 dis8086;
i8096::DisI8096 dis8096;
ins8060::DisIns8060 dis8060;
ins8070::DisIns8070 dis8070;
mc68000::DisMc68000 dis68000;
mc6800::DisMc6800 dis6800;
mc6805::DisMc6805 dis6805;
mc6809::DisMc6809 dis6809;
mc68hc12::DisMc68HC12 dis6812;
mc68hc16::DisMc68HC16 dis6816;
mn1610::DisMn1610 dis1610;
mos6502::DisMos6502 dis6502;
ns32000::DisNs32000 dis32000;
pdp11::DisPdp11 dispdp11;
pdp8::DisPdp8 dispdp8;
scn2650::DisScn2650 dis2650;
superh::DisSuperH dissuperh;
tlcs90::DisTlcs90 dis90;
tlcs900::DisTlcs900 dis900;
tms320::DisTms320 dis320;
tms320f::DisTms320f dis320f;
am29000::DisAm29000 dis29000;
i960::DisI960 disi960;
c166::DisC166 dis166;
tms370::DisTms370 dis370;
tms7000::DisTms7000 dis7000;
tms9900::DisTms9900 dis9900;
v850::DisV850 disv850;
z280::DisZ280 disz280;
z380::DisZ380 disz380;
z8000::DisZ8000 disz8000;
z80::DisZ80 disz80;
z8::DisZ8 disz8;

Disassembler *const DISASSEMBLERS[] = {
        &dis1802,
        &dis1600,
        &dis3850,
        &dish16,
        &dish8300,
        &dish8500,
        &dis8048,
        &dis8051,
        &dis8080,
        &dis8086,
        &dis8096,
        &dis8060,
        &dis8070,
        &dis68000,
        &dis6800,
        &dis6805,
        &dis6809,
        &dis6812,
        &dis6816,
        &dis1610,
        &dis6502,
        &dis32000,
        &dispdp11,
        &dispdp8,
        &dis2650,
        &dissuperh,
        &dis90,
        &dis900,
        &dis320,
        &dis320f,
        &dis29000,
        &disi960,
        &dis166,
        &dis370,
        &dis7000,
        &dis9900,
        &disv850,
        &disz280,
        &disz380,
        &disz8000,
        &disz80,
        &disz8,
};

/** Collects the address operands the disassembler prints. */
struct Collector final : SymbolTable {
    Collector(std::vector<uint32_t> *program, int *others) : _program(program), _others(others) {}
    const char *lookupAddress(const Value &val, uint8_t space) const override {
        if (val.isSigned())
            return nullptr;
        if (space == SPACE_PROGRAM) {
            _program->push_back(val.getUnsigned());
        } else {
            ++*_others;
        }
        return nullptr;
    }
    bool hasSymbol(const StrScanner &) const override { return false; }
    const Value *lookupSymbol(const StrScanner &) const override { return nullptr; }
    const Functor *lookupFunction(const StrScanner &) const override { return nullptr; }

private:
    std::vector<uint32_t> *const _program;
    int *const _others;
};

constexpr const char *FLOWS[] = {"NEXT", "JUMP", "BRANCH", "CALL", "RETURN", "RETCC", "HALT"};
constexpr const char *TARGETS[] = {"none", "addr", "opcode", "vector", "pointer", "skip"};

Disassembler *searchCpu(const char *cpu) {
    for (auto dis : DISASSEMBLERS) {
        if (dis->setCpu(cpu))
            return dis;
    }
    return nullptr;
}

/** Print every CPU name, its canonical name and whether it has a flow table. */
int listCpus() {
    auto missing = 0;
    for (auto dis : DISASSEMBLERS) {
        const std::string list = dis->config().listCpu_P();
        for (size_t pos = 0; pos < list.size();) {
            auto comma = list.find(',', pos);
            if (comma == std::string::npos)
                comma = list.size();
            auto name = list.substr(pos, comma - pos);
            name.erase(0, name.find_first_not_of(' '));
            pos = comma + 1;
            dis->setCpu(name.c_str());
            const auto cpu = dis->config().cpu_P();
            const auto known = searchFlowTable(cpu) != nullptr;
            if (!known)
                missing++;
            printf("%-12s %-12s %s\n", name.c_str(), cpu, known ? "ok" : "MISSING");
        }
    }
    return missing ? 1 : 0;
}

int usage() {
    fprintf(stderr,
            "usage: flow_check --cpus\n"
            "       flow_check -C <CPU> [--starts] [--<name>=<value>...] <input>\n"
            "  --cpus     : list CPUs and whether each has a flow table\n"
            "  --starts   : print an entry hint for every instruction start\n"
            "  otherwise  : print how flow rows classify each mnemonic\n");
    return 2;
}

}  // namespace

int main(int argc, const char **argv) {
    const char *cpu = nullptr;
    const char *input = nullptr;
    auto starts = false;
    std::vector<std::pair<std::string, std::string>> options;
    for (auto i = 1; i < argc; i++) {
        const std::string arg = argv[i];
        if (arg == "--cpus")
            return listCpus();
        if (arg == "--starts") {
            starts = true;
        } else if (arg == "-C" && i + 1 < argc) {
            cpu = argv[++i];
        } else if (arg.compare(0, 2, "--") == 0) {
            const auto equal = arg.find('=');
            options.emplace_back(arg.substr(2, equal - 2),
                    equal == std::string::npos ? "on" : arg.substr(equal + 1));
        } else {
            input = argv[i];
        }
    }
    if (cpu == nullptr || input == nullptr)
        return usage();
    const auto dis = searchCpu(cpu);
    if (dis == nullptr) {
        fprintf(stderr, "unknown CPU %s\n", cpu);
        return 2;
    }
    for (const auto &option : options)
        dis->setOption(option.first.c_str(), option.second.c_str());
    const auto flow = searchFlowTable(dis->config().cpu_P());
    if (flow == nullptr) {
        fprintf(stderr, "no flow table for %s\n", dis->config().cpu_P());
        return 2;
    }
    cli::FileReader reader(input);
    BinMemory memory;
    if (!reader.open() || BinDecoder::decode(reader, memory) < 0) {
        fprintf(stderr, "can't read %s\n", input);
        return 2;
    }
    DisTracer tracer(*dis, *flow, memory);
    const auto unit = dis->config().addressUnit();
    // mnemonic -> class -> count, and an example of each.
    std::map<std::string, std::map<std::string, int>> classes;
    std::map<std::string, std::string> examples;
    auto total = 0;
    for (auto block = memory.begin(); block != nullptr; block = block->next()) {
        const auto base = block->base();
        for (uint32_t offset = 0; offset < block->size();) {
            std::vector<uint32_t> program;
            auto others = 0;
            Collector collector(&program, &others);
            Insn insn((base + offset) / unit);
            BinReader::ByteReader bytes{
                    base + offset, block->size() - offset, block->data() + offset};
            char operands[256];
            dis->decode(bytes, insn, operands, sizeof(operands), &collector);
            const std::string text = operands;
            if (insn.isOK() && insn.hasContinue())
                dis->decode(bytes, insn, operands, sizeof(operands), &collector);
            if (insn.length() == 0)
                break;
            offset += insn.length();
            if (!insn.isOK())
                continue;
            if (starts) {
                printf("entry 0x%X\n", insn.address());
                continue;
            }
            total++;
            const auto row = tracer.search(insn);
            std::string cls;
            if (row) {
                cls = std::string(FLOWS[row->flow]) + "/" + TARGETS[row->target];
                if (row->delay)
                    cls += "/d" + std::to_string(row->delay);
                if (row->target == T_ADDR && program.empty())
                    cls += " !NOADDR";
            } else {
                cls = program.empty() ? "-" : "-/addr";
            }
            if (others)
                cls += " +space";
            const std::string name = insn.name();
            classes[name][cls]++;
            if (examples.find(name + cls) == examples.end()) {
                char line[300];
                snprintf(
                        line, sizeof(line), "%X: %s %s", insn.address(), insn.name(), text.c_str());
                examples[name + cls] = line;
            }
        }
    }
    if (starts)
        return 0;
    // "-" is an instruction that is neither a flow row nor prints an address.
    printf("# %s: %d instructions\n", dis->config().cpu_P(), total);
    for (const auto &mnemonic : classes) {
        for (const auto &cls : mnemonic.second) {
            if (cls.first == "-")
                continue;
            printf("%-10s %-22s %5d  %s\n", mnemonic.first.c_str(), cls.first.c_str(), cls.second,
                    examples[mnemonic.first + cls.first].c_str());
        }
    }
    return 0;
}

// Local Variables:
// mode: c++
// c-basic-offset: 4
// tab-width: 4
// End:
// vim: set ft=cpp et ts=4 sw=4:
