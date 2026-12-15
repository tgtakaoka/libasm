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

#include "dis_flow.h"

#include <strings.h>

namespace libasm {
namespace tracer {

namespace am29000 {
const FlowTable *searchFlow(const char *cpu);
}
namespace c166 {
const FlowTable *searchFlow(const char *cpu);
}
namespace cdp1802 {
const FlowTable *searchFlow(const char *cpu);
}
namespace cp1600 {
const FlowTable *searchFlow(const char *cpu);
}
namespace f3850 {
const FlowTable *searchFlow(const char *cpu);
}
namespace h16 {
const FlowTable *searchFlow(const char *cpu);
}
namespace h8300 {
const FlowTable *searchFlow(const char *cpu);
}
namespace h8500 {
const FlowTable *searchFlow(const char *cpu);
}
namespace i8048 {
const FlowTable *searchFlow(const char *cpu);
}
namespace i8051 {
const FlowTable *searchFlow(const char *cpu);
}
namespace i8080 {
const FlowTable *searchFlow(const char *cpu);
}
namespace i8086 {
const FlowTable *searchFlow(const char *cpu);
}
namespace i8096 {
const FlowTable *searchFlow(const char *cpu);
}
namespace i960 {
const FlowTable *searchFlow(const char *cpu);
}
namespace ins8060 {
const FlowTable *searchFlow(const char *cpu);
}
namespace ins8070 {
const FlowTable *searchFlow(const char *cpu);
}
namespace mc6800 {
const FlowTable *searchFlow(const char *cpu);
}
namespace mc68000 {
const FlowTable *searchFlow(const char *cpu);
}
namespace mc6805 {
const FlowTable *searchFlow(const char *cpu);
}
namespace mc6809 {
const FlowTable *searchFlow(const char *cpu);
}
namespace mc68hc12 {
const FlowTable *searchFlow(const char *cpu);
}
namespace mc68hc16 {
const FlowTable *searchFlow(const char *cpu);
}
namespace mn1610 {
const FlowTable *searchFlow(const char *cpu);
}
namespace mos6502 {
const FlowTable *searchFlow(const char *cpu);
}
namespace ns32000 {
const FlowTable *searchFlow(const char *cpu);
}
namespace pdp11 {
const FlowTable *searchFlow(const char *cpu);
}
namespace pdp8 {
const FlowTable *searchFlow(const char *cpu);
}
namespace scn2650 {
const FlowTable *searchFlow(const char *cpu);
}
namespace superh {
const FlowTable *searchFlow(const char *cpu);
}
namespace tlcs90 {
const FlowTable *searchFlow(const char *cpu);
}
namespace tlcs900 {
const FlowTable *searchFlow(const char *cpu);
}
namespace tms320 {
const FlowTable *searchFlow(const char *cpu);
}
namespace tms320f {
const FlowTable *searchFlow(const char *cpu);
}
namespace tms370 {
const FlowTable *searchFlow(const char *cpu);
}
namespace tms7000 {
const FlowTable *searchFlow(const char *cpu);
}
namespace tms9900 {
const FlowTable *searchFlow(const char *cpu);
}
namespace v850 {
const FlowTable *searchFlow(const char *cpu);
}
namespace z280 {
const FlowTable *searchFlow(const char *cpu);
}
namespace z380 {
const FlowTable *searchFlow(const char *cpu);
}
namespace z8 {
const FlowTable *searchFlow(const char *cpu);
}
namespace z80 {
const FlowTable *searchFlow(const char *cpu);
}
namespace z8000 {
const FlowTable *searchFlow(const char *cpu);
}

namespace {

using SearchFlow = const FlowTable *(*)(const char *cpu);

constexpr SearchFlow ARCHS[] = {
        am29000::searchFlow,
        c166::searchFlow,
        cdp1802::searchFlow,
        cp1600::searchFlow,
        f3850::searchFlow,
        h16::searchFlow,
        h8300::searchFlow,
        h8500::searchFlow,
        i8048::searchFlow,
        i8051::searchFlow,
        i8080::searchFlow,
        i8086::searchFlow,
        i8096::searchFlow,
        i960::searchFlow,
        ins8060::searchFlow,
        ins8070::searchFlow,
        mc6800::searchFlow,
        mc68000::searchFlow,
        mc6805::searchFlow,
        mc6809::searchFlow,
        mc68hc12::searchFlow,
        mc68hc16::searchFlow,
        mn1610::searchFlow,
        mos6502::searchFlow,
        ns32000::searchFlow,
        pdp11::searchFlow,
        pdp8::searchFlow,
        scn2650::searchFlow,
        superh::searchFlow,
        tlcs90::searchFlow,
        tlcs900::searchFlow,
        tms320::searchFlow,
        tms320f::searchFlow,
        tms370::searchFlow,
        tms7000::searchFlow,
        tms9900::searchFlow,
        v850::searchFlow,
        z280::searchFlow,
        z380::searchFlow,
        z8::searchFlow,
        z80::searchFlow,
        z8000::searchFlow,
};

}  // namespace

const FlowTable *searchFlowTable(const FlowTable *begin, const FlowTable *end, const char *cpu) {
    for (auto t = begin; t < end; t++) {
        if (strcasecmp(t->cpu, cpu) == 0)
            return t;
    }
    return nullptr;
}

const FlowTable *searchFlowTable(const char *cpu) {
    for (const auto search : ARCHS) {
        const auto table = search(cpu);
        if (table)
            return table;
    }
    return nullptr;
}

}  // namespace tracer
}  // namespace libasm

// Local Variables:
// mode: c++
// c-basic-offset: 4
// tab-width: 4
// End:
// vim: set ft=cpp et ts=4 sw=4:
