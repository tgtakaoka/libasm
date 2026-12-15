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

#ifndef __LIBASM_DIS_FLOW_H__
#define __LIBASM_DIS_FLOW_H__

#include <cstdint>

namespace libasm {
namespace tracer {

/** How an instruction passes control on. */
enum Flow : uint8_t {
    F_NEXT = 0,    // falls through (every instruction not in a flow table)
    F_JUMP = 1,    // unconditional jump
    F_BRANCH = 2,  // conditional jump, falls through
    F_CALL = 3,    // call, returns to the next instruction
    F_RETURN = 4,  // unconditional return
    F_RETCC = 5,   // conditional return, falls through
    F_HALT = 6,    // stops; no fall through
};

/** Where a jump, branch or call goes. */
enum Target : uint8_t {
    T_NONE = 0,      // nowhere known: indirect
    T_ADDR = 1,      // the last program address operand of the instruction, plus |base|
    T_OPCODE = 2,    // (opcode unit 0 & vary[0]) * |arg| + |base|, e.g. RST n
    T_VECTOR = 3,    // the pointer stored at |base|, e.g. SWI
    T_POINTER = 4,   // the pointer stored at the last program address operand
    T_SKIP = 5,      // |base| units past this instruction, or past the next one when 0
    T_OPVECTOR = 6,  // the pointer stored at (opcode unit 0 & vary[0]) * |arg| + |base|
    T_FAR = 7,       // the 8086 far pointer after the opcode, in real mode
    T_OPERAND = 8,   // the pointer |base| units into the instruction, an immediate
};

/** Where a CPU starts after a reset. */
enum Reset : uint8_t {
    RESET_NONE = 0,
    RESET_ORIGIN = 1,   // at |addr|
    RESET_VECTOR = 2,   // at the pointer of |size| bytes stored at |addr|
    RESET_SEGMENT = 3,  // at the Z8001 segmented address stored at |addr|
    RESET_CDP1802 = 4,  // at |addr|, where RET or DIS takes the next byte as X and P
};

/**
 * A reset location. A negative |addr| counts from the end of the address
 * space; a |size| of 0 is 2, or 4 when addresses are longer than 16 bits.
 */
struct FlowReset {
    Reset kind;
    int32_t addr;
    uint8_t size;
};

/**
 * One flow-changing instruction pattern, in opcode units read with the
 * CPU's endian: the first |len| units match |opc| except the bits in
 * |vary|. An opcode that follows its operand bytes is matched where the
 * operand form puts it, with the operand units in between fully varying.
 */
struct FlowRow {
    uint8_t len;
    Flow flow;
    Target target;
    uint8_t delay;  // instructions in delay slots that run before the transfer
    uint8_t arg;
    uint32_t base;
    uint32_t opc[5];
    uint32_t vary[5];
};

/**
 * An instruction that sets disassembler |option| to |value| for the rest of
 * its path, as FlowRow matches it; when |bits| isn't 0, only if any of them
 * is set in opcode unit |at|. |initial| is the option's value at an entry,
 * and the assembler's |directive| followed by |value| sets the same mode.
 */
struct FlowState {
    uint8_t len;
    uint32_t opc[2];
    uint32_t vary[2];
    uint8_t at;
    uint32_t bits;
    const char *option;
    const char *value;
    const char *initial;
    const char *directive;
};

/** A CPU's flow rows and how its assembler writes data. */
struct FlowTable {
    const char *cpu;           // as Config::cpu_P() names it
    const FlowRow *rows;
    const FlowRow *end;
    const uint32_t *prefixes;  // opcode units skipped before matching
    const uint32_t *prefixesEnd;
    const char *data;          // directive for one address unit of data, "" for a bare value
    const char *pointer;       // directive for one pointer; "NAME WRAP(%s)" wraps the operand
    uint8_t pointerSize;       // bytes of a pointer
    FlowReset resets[2];       // the first one in the image applies
    uint8_t pointerAlign = 1;  // bytes |pointer| aligns its data to
    char labelEnd = ':';       // letter that ends a label definition
    const FlowState *states = nullptr;
    const FlowState *statesEnd = nullptr;
    int8_t codeOffset = 0;     // a vector holds its target minus this
};

/** The flow table for |cpu|, or nullptr. */
const FlowTable *searchFlowTable(const char *cpu);

/** The table in [|begin|, |end|) for |cpu|, or nullptr. */
const FlowTable *searchFlowTable(const FlowTable *begin, const FlowTable *end, const char *cpu);

}  // namespace tracer
}  // namespace libasm

// Rows of 1 to 5 opcode units matched from the start of an instruction.
#define FLOW1(_opc, _vary, _flow, _target) {1, _flow, _target, 0, 0, 0, {_opc}, {_vary}}
#define FLOW2(_opc0, _vary0, _opc1, _vary1, _flow, _target) \
    {2, _flow, _target, 0, 0, 0, {_opc0, _opc1}, {_vary0, _vary1}}
#define FLOW3(_opc0, _vary0, _opc1, _vary1, _opc2, _vary2, _flow, _target) \
    {3, _flow, _target, 0, 0, 0, {_opc0, _opc1, _opc2}, {_vary0, _vary1, _vary2}}
#define FLOW4(_opc0, _vary0, _opc1, _vary1, _opc2, _vary2, _opc3, _vary3, _flow, _target) \
    {4, _flow, _target, 0, 0, 0, {_opc0, _opc1, _opc2, _opc3}, {_vary0, _vary1, _vary2, _vary3}}
#define FLOW5(_opc0, _vary0, _opc1, _vary1, _opc2, _vary2, _opc3, _vary3, _opc4, _vary4, _flow, \
        _target)                                                                             \
    {5, _flow, _target, 0, 0, 0, {_opc0, _opc1, _opc2, _opc3, _opc4}, \
            {_vary0, _vary1, _vary2, _vary3, _vary4}}
// T_ADDR row whose target is |_offset| units past the address operand.
#define FLOWADDR(_opc, _vary, _flow, _offset) {1, _flow, T_ADDR, 0, 0, _offset, {_opc}, {_vary}}
// T_OPCODE row: target is (unit & |_vary|) * |_scale| + |_base|.
#define FLOWOP(_opc, _vary, _flow, _scale, _base) \
    {1, _flow, T_OPCODE, 0, _scale, _base, {_opc}, {_vary}}
// T_VECTOR row: target is the pointer at |_vector|.
#define FLOWVEC(_opc, _vary, _flow, _vector) {1, _flow, T_VECTOR, 0, 0, _vector, {_opc}, {_vary}}
// T_OPVECTOR row: target is the pointer at (unit & |_vary|) * |_scale| + |_base|.
#define FLOWOPVEC(_opc, _vary, _flow, _scale, _base) \
    {1, _flow, T_OPVECTOR, 0, _scale, _base, {_opc}, {_vary}}
// T_OPERAND row: target is the pointer |_units| into the instruction.
#define FLOWOPR(_opc, _vary, _flow, _units) \
    {1, _flow, T_OPERAND, 0, 0, _units, {_opc}, {_vary}}
// Row with |_delay| delay slots.
#define FLOWD(_opc, _vary, _flow, _target, _delay) \
    {1, _flow, _target, _delay, 0, 0, {_opc}, {_vary}}
// T_SKIP row: goes |_units| past this instruction, or past the next one when 0.
#define FLOWSKIP(_opc, _vary, _flow, _units) {1, _flow, T_SKIP, 0, 0, _units, {_opc}, {_vary}}

#define FLOW_ROWS(_rows) _rows, _rows + sizeof(_rows) / sizeof(_rows[0])
#define FLOW_NO_PREFIX nullptr, nullptr

#define RESET_AT(_addr) {RESET_ORIGIN, _addr, 0}
#define RESET_VIA(_addr, _size) {RESET_VECTOR, _addr, _size}

#endif

// Local Variables:
// mode: c++
// c-basic-offset: 4
// tab-width: 4
// End:
// vim: set ft=cpp et ts=4 sw=4:
