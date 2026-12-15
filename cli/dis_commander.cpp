/*
 * Copyright 2020 Tadashi G. Takaoka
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

#include "dis_commander.h"

#include <algorithm>
#include <cstring>
#include <string>

#include "bin_decoder.h"
#include "dis_tracer.h"
#include "file_printer.h"
#include "file_reader.h"

namespace libasm {
namespace cli {

using namespace libasm::driver;
using namespace libasm::tracer;

DisCommander::DisCommander(std::initializer_list<Disassembler *> disassemblers)
    : _driver(disassemblers) {}

int DisCommander::disassemble() {
    if (_verbose)
        fprintf(stderr, "libasm disassembler (version " LIBASM_VERSION_STRING ")\n");
    if (defaultDisassembler() == nullptr && _cpu == nullptr) {
        fprintf(stderr, "No target CPU specified\n");
        return 1;
    }
    if (_cpu && _driver.setCpu(_cpu) == nullptr) {
        fprintf(stderr, "Unknown target CPU %s\n", _cpu);
        return 1;
    }
    for (auto &opt : _options) {
        const auto error = _driver.setOption(opt.first.c_str(), opt.second.c_str());
        if (error && error != UNKNOWN_OPTION) {
            fprintf(stderr, "invalid option value --%s=%s\n", opt.first.c_str(),
                    opt.second.c_str());
            return 1;
        }
    }

    FileReader input(_input_name);
    if (!input.open()) {
        fprintf(stderr, "Can't open input file %s\n", _input_name);
        return 1;
    }
    BinMemory memory;
    if (readBinary(memory, input) < 0)
        return 1;
    input.close();

    const auto unit = _driver.current()->config().addressUnit();
    const auto mem_start = memory.startAddress() / unit;
    const auto mem_end = memory.endAddress() / unit;
    if (_dis_start > mem_end || _dis_end < mem_start) {
        fprintf(stderr, "Input file has address range: 0x%04X,0x%04X\n", mem_start, mem_end);
        fprintf(stderr, "-A range has no intersection: 0x%04X,0x%04X\n", _dis_start, _dis_end);
        return 1;
    }
    if (_range_start) {
        const auto start = _dis_start * unit;
        const auto end = _range_end ? _dis_end * unit : memory.endAddress();
        memory.setRange(start, end);
    }

    FilePrinter output;
    if (_output_name) {
        if (!output.open(_output_name)) {
            fprintf(stderr, "Can't open output file %s\n", _output_name);
            return 1;
        }
        if (_verbose)
            fprintf(stderr, "%s: Opened for output\n", output.name().c_str());
    }
    FilePrinter listout;
    if (_list_name) {
        if (!listout.open(_list_name)) {
            fprintf(stderr, "Can't open list file %s\n", _list_name);
            return 1;
        }
        if (_verbose)
            fprintf(stderr, "%s: Opened for listing\n", listout.name().c_str());
    }

    _driver.setUpperHex(_upper_hex);
    _driver.setUppercase(_uppercase);

    if (!_trace) {
        _driver.disassemble(memory, _input_name, output, listout, FilePrinter::STDERR);
        return 0;
    }
    auto &dis = *_driver.current();
    const auto flow = searchFlowTable(dis.config().cpu_P());
    if (flow == nullptr) {
        fprintf(stderr, "Can't trace %s\n", dis.config().cpu_P());
        return 1;
    }
    DisTracer tracer(dis, *flow, memory);
    for (auto &opt : _options)
        tracer.setOption(opt.first.c_str(), opt.second.c_str());
    if (_label_prefix)
        tracer.setLabelPrefix(_label_prefix);
    if (_hints_name) {
        FileReader hints(_hints_name);
        if (!hints.open()) {
            fprintf(stderr, "Can't open hints file %s\n", _hints_name);
            return 1;
        }
        if (!tracer.readHints(hints, FilePrinter::STDERR))
            return 1;
    }
    for (const auto entry : _entries) {
        if (!tracer.inside(entry)) {
            fprintf(stderr, "--entry address is outside of input: 0x%04X\n", entry);
            return 1;
        }
        tracer.addEntry(entry);
    }
    if (_trace_reset && !tracer.addReset())
        fprintf(stderr, "%s: No reset address found\n", _input_name);
    const auto errors = tracer.trace(FilePrinter::STDERR);
    _driver.disassemble(memory, _input_name, output, listout, FilePrinter::STDERR, &tracer);
    return errors ? 1 : 0;
}

int DisCommander::readBinary(BinMemory &memory, TextReader &input) {
    const auto filename = input.name().c_str();
    const auto unit = static_cast<uint8_t>(_driver.current()->config().addressUnit());
    const auto size = BinDecoder::decode(input, memory);
    if (size < 0) {
        fprintf(stderr, "%s:%d: Unrecognizable binary format\n", filename, input.lineno());
        return size;
    }
    if (_verbose) {
        for (auto block = memory.begin(); block != nullptr; block = block->next()) {
            const auto start = block->base() / unit;
            const auto size = block->size();
            const auto end = (block->base() + size - 1) / unit;
            fprintf(stderr, "%s: Read %4u bytes 0x%04X-0x%04X\n", filename, size, start, end);
        }
    }
    return size;
}

Disassembler *DisCommander::defaultDisassembler() {
    Disassembler *dis = nullptr;
    const auto *prefix = strstr(_prog_name, PROG_PREFIX);
    if (prefix) {
        const char *cpu = prefix + strlen(PROG_PREFIX);
        dis = _driver.restrictCpu(cpu);
    }
    return dis;
}

int DisCommander::usage() {
    if (defaultDisassembler() == nullptr && _cpu && _driver.restrictCpu(_cpu) == nullptr)
        fprintf(stderr, "Unknown CPU specified\n");
    const auto cpuList = _driver.listCpu();
    const auto cpuOption = cpuList.size() == 1 ? "" : " -C <CPU>";
    std::string list;
    const auto cpuSep = "\n     ";
    std::string buf;
    for (auto &cpu : cpuList) {
        if (buf.size())
            buf += " ";
        if (buf.size() + cpu.size() < 70) {
            buf += cpu;
        } else {
            list += cpuSep;
            list += buf;
            buf = cpu;
        }
    }
    if (list.size() + buf.size() < 70) {
        list += ": " + buf;
    } else {
        list += cpuSep + buf;
    }
    fprintf(stderr,
            R"(libasm disassembler (version %s)
usage: %s%s [-o <output>] [-l <list>] <input>
  -C <CPU>         : target CPU%s
  -o <output>      : output file
  -l <list>        : list file
  <input>          : file can be Motorola S-Record or Intel HEX format
  -A start[,end]   : disassemble start address and optional end address
  -T               : trace code from reset address
  --entry=<addr>   : trace code from entry address, can be repeated
  --hints=<file>   : trace code with hints file
  --prefix=<label> : label prefix for traced addresses, default L
  -r               : use program counter relative notation
  -h               : use lower case letter for hexadecimal
  -u               : use upper case letter for output
  -v               : print progress verbosely
)",
            LIBASM_VERSION_STRING, _prog_name, cpuOption, list.c_str());
    bool longOptions = false;
    for (const auto *dis : _driver)
        longOptions |= (dis->commonOptions().head() || dis->options().head());
    if (longOptions) {
        fprintf(stderr,
                "  --<name>=<value> : extra options (<type> [, <CPU>])\n");
        const auto dis = *_driver.begin();
        for (const auto *opt = dis->commonOptions().head(); opt; opt = opt->next()) {
            if (opt->isPrivate())
                continue;
            fprintf(stderr, "  --%-15s: %s (%s)\n", opt->name_P(), opt->description_P(),
                    Options::nameof(opt->spec()));
        }
        // Group options by (name, description): a name shared across CPUs with
        // differing descriptions is listed once per distinct description, each
        // with the CPUs that use it, rather than collapsing to the first text.
        std::map<std::pair<std::string, std::string>, std::string> cpus;
        std::map<std::pair<std::string, std::string>, OptionBase::OptionSpec> specs;
        for (const auto *dir : _driver) {
            for (const auto *opt = dir->options().head(); opt; opt = opt->next()) {
                if (opt->isPrivate())
                    continue;
                const std::pair<std::string, std::string> key{
                        opt->name_P(), opt->description_P()};
                if (cpus.find(key) == cpus.end()) {
                    cpus[key] = dir->config().cpu_P();
                    specs[key] = opt->spec();
                } else {
                    cpus[key] += ", ";
                    cpus[key] += dir->config().cpu_P();
                }
            }
        }
        for (const auto &opt : cpus) {
            const auto &name = opt.first.first;
            const auto &desc = opt.first.second;
            fprintf(stderr, "  --%-15s: %s (%s: %s)\n", name.c_str(), desc.c_str(),
                    Options::nameof(specs[opt.first]), opt.second.c_str());
        }
    }
    return 2;
}

static const char *basename(const char *str, char sep_char = '/') {
    const auto sep = strrchr(str, sep_char);
    return sep ? sep + 1 : str;
}

static bool hasOption(const Disassembler *dis, const char *name) {
    return dis->commonOptions().search(name) || dis->options().search(name);
}

// Match |opt| with --<name>=<value> or --<name> <value>; a missing |value| is "".
static bool longOption(const char *name, const char *opt, int &i, int argc, const char **argv,
        const char *&value) {
    const auto len = strlen(name);
    if (strncmp(opt, name, len) != 0 || (opt[len] && opt[len] != '='))
        return false;
    if (opt[len]) {
        value = opt + len + 1;
    } else {
        value = ++i < argc ? argv[i] : "";
    }
    return true;
}

void DisCommander::parseOptionValue(const char *option) {
    const auto equ = strchr(option, '=');
    if (equ) {
        // --<name>=<value>
        _options.emplace(std::string(option, equ), std::string(equ + 1));
    } else if (strncmp(option, "no-", 3) == 0) {
        // --no-<name>
        _options.emplace(option + 3, "false");
    } else {
        // --<name>
        _options.emplace(option, "true");
    }
}

int DisCommander::parseArgs(int argc, const char **argv) {
    _prog_name = basename(argv[0]);
    _input_name = nullptr;
    _output_name = nullptr;
    _list_name = nullptr;
    _cpu = nullptr;
    _hints_name = nullptr;
    _trace = _trace_reset = false;
    _entries.clear();
    _label_prefix = nullptr;
    _upper_hex = true;
    _uppercase = false;
    _verbose = false;
    _range_start = _range_end = false;
    _dis_start = 0;
    _dis_end = UINT32_MAX;
    for (auto i = 1; i < argc; i++) {
        const auto *opt = argv[i];
        if (*opt == '-') {
            switch (*++opt) {
            case 'o':
                if (++i >= argc) {
                    fprintf(stderr, "-o requires output file name\n");
                    return 1;
                }
                _output_name = argv[i];
                break;
            case 'l':
                if (++i >= argc) {
                    fprintf(stderr, "-l requires listing file name\n");
                    return 1;
                }
                _list_name = argv[i];
                break;
            case 'C': {
                if (++i >= argc) {
                    fprintf(stderr, "-C requires CPU name\n");
                    return 1;
                }
                _cpu = argv[i];
                break;
            }
            case 'T':
                _trace = _trace_reset = true;
                break;
            case 'r':
                _options.emplace("relative", "on");
                break;
            case 'h':
                _upper_hex = false;
                break;
            case 'u':
                _uppercase = true;
                break;
            case 'v':
                _verbose = true;
                break;
            case 'A':
                if (++i >= argc) {
                    fprintf(stderr, "-A requires start[,end] address\n");
                    return 1;
                } else {
                    char *end_start;
                    _dis_start = strtoul(argv[i], &end_start, 0);
                    if (end_start == argv[i]) {
                    format_error:
                        fprintf(stderr, "invalid address format for -A: %s\n", argv[i]);
                        return 1;
                    }
                    _range_start = true;
                    if (*end_start == 0)
                        break;
                    if (*end_start++ != ',') {
                    form_error:
                        fprintf(stderr, "address must be start[,end] form: %s\n", argv[i]);
                        return 1;
                    }
                    char *end_end;
                    _dis_end = strtoul(end_start, &end_end, 0);
                    if (end_end == end_start)
                        goto format_error;
                    if (*end_end)
                        goto form_error;
                    if (_dis_end < _dis_start) {
                        fprintf(stderr, "end address must be less than start: %s\n", argv[i]);
                        return 1;
                    }
                    _range_end = true;
                }
                break;
            case '-': {
                const char *value;
                ++opt;
                if (longOption("entry", opt, i, argc, argv, value)) {
                    char *end;
                    _entries.push_back(strtoul(value, &end, 0));
                    if (end == value || *end) {
                        fprintf(stderr, "invalid address format for --entry: %s\n", value);
                        return 1;
                    }
                    _trace = true;
                } else if (longOption("hints", opt, i, argc, argv, value)) {
                    if (*value == 0) {
                        fprintf(stderr, "--hints requires hints file name\n");
                        return 1;
                    }
                    _hints_name = value;
                    _trace = true;
                } else if (longOption("prefix", opt, i, argc, argv, value)) {
                    if (*value == 0) {
                        fprintf(stderr, "--prefix requires label prefix\n");
                        return 1;
                    }
                    _label_prefix = value;
                } else {
                    parseOptionValue(opt);
                }
                break;
            }
            default:
                fprintf(stderr, "unknown option: %s\n", opt);
                return 1;
            }
        } else {
            if (_input_name) {
                fprintf(stderr, "multiple input files specified: %s and %s\n", _input_name, opt);
                return 1;
            }
            _input_name = opt;
        }
    }
    if (_input_name == nullptr) {
        fprintf(stderr, "no input file\n");
        return 1;
    }
    if (_output_name && strcmp(_output_name, _input_name) == 0) {
        fprintf(stderr, "output file overwrite input file\n");
        return 2;
    }
    if (_list_name && strcmp(_list_name, _input_name) == 0) {
        fprintf(stderr, "listing file overwrite input file\n");
        return 2;
    }
    auto *cpu = defaultDisassembler();
    if (_cpu)
        cpu = _driver.setCpu(_cpu);
    for (auto &option : _options) {
        const auto name = option.first.c_str();
        auto valid = false;
        if (cpu) {
            valid = hasOption(cpu, name);
        } else {
            for (const auto *dis : _driver)
                valid |= hasOption(dis, name);
        }
        if (!valid) {
            fprintf(stderr, "unknown option --%s=%s\n", name, option.second.c_str());
            return 1;
        }
    }
    return 0;
}

}  // namespace cli
}  // namespace libasm

// Local Variables:
// mode: c++
// c-basic-offset: 4
// tab-width: 4
// End:
// vim: set ft=cpp et ts=4 sw=4:
