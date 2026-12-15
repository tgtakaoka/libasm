#!/usr/bin/env python3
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
#
# Trace the sample programs of a retro-bionic checkout like real programs:
# from the org-block starts and vectors in their listings, with inline
# argument hints derived from the source. For each sample it prints how much
# of the source's code the trace reached, how many instruction starts lie
# where the source has data (FALSE), and whether the traced source
# reassembles to the same bytes.
#
#     trace-samples.py [-j N] [-o OUT] SAMPLES [NAME...]
#
# SAMPLES is retro-bionic/samples; NAME is like i8080/echo (default: every
# listing there). Run "make cli" in libasm's cli directory first.

import concurrent.futures
import functools
import os
import re
import subprocess
import sys

ROOT = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..'))
DIS = os.path.join(ROOT, 'cli/dis')
ASM = os.path.join(ROOT, 'cli/asm')

DIRECTIVES = set('''
db dw dd dl ds defb defw defs defm fcb fdb fcc rmb fill dc dc.b dc.w dc.l dc.s dc.d dc.x
dcb dcw dcl dsb dsw .byte .word .long .double .quad .ascii .asciz .string .sdata .data .data.b
.data.w .data.l .res .res.b .res.w .res.l .space .blkb .blkw .blkl .float .half .short .int
.dbyte .addr .align .even .odd .rept .zero byte word data text acon da res align even rs bss
space string ascii asciz dfs dsect org decle bidecle dcd fqb zmb rmw'''.split())
CALLS = set('''
call jsr jsr.b jsr.w jsr.l bsr bsr.b bsr.s bsr.w bsr.l lbsr jsl lcall acall calls calla callr
pi scal bl bal jms cal jsrd'''.split())
OCTAL_CPUS = r'\bcpu\s+(t11|j11|pdp11|6100|6120|im6100|hd6120)\b'
# Options that make the x86 disassembly reassemble.
X86_CPUS = r'^(i?80[1-4]?86|v3[035])$'
X86_OPTS = ['--ptr-suffix=on', '--far-insn=on']


def image(path):
    """The bytes of an Intel HEX or Motorola S-record file, by address."""
    mem = {}
    base = 0
    for line in open(path, errors='replace'):
        line = line.strip()
        if line.startswith(':') and len(line) >= 11:
            count, addr, kind = int(line[1:3], 16), int(line[3:7], 16), int(line[7:9], 16)
            if kind in (2, 4):
                base = int(line[9:13], 16) << (4 if kind == 2 else 16)
            elif kind == 0:
                for i in range(count):
                    mem[base + addr + i] = line[9 + 2 * i:11 + 2 * i].upper()
        elif line[:2] in ('S1', 'S2', 'S3'):
            width = {'1': 4, '2': 6, '3': 8}[line[1]]
            count = int(line[2:4], 16) - width // 2 - 1
            addr = int(line[4:4 + width], 16)
            for i in range(count):
                mem[addr + i] = line[4 + width + 2 * i:6 + width + 2 * i].upper()
    return mem


class Listing:
    """What a libasm listing says: code and data lines, labels, org starts."""

    def __init__(self, path):
        text = open(path, errors='replace').read()
        lines = text.splitlines()
        self.radix = 8 if re.search(OCTAL_CPUS, text, re.I) else 16
        self.cpu = None
        self.opts = []
        self.code = {}       # address -> mnemonic
        self.data = {}       # address -> (bytes, operand text)
        self.labels = {}     # lower-case name -> address
        self.orgs = []       # first code address after each org
        self.inlines = {}    # call target -> {(bytes, operand text)} of data after calls
        column = None
        for line in lines:
            m = re.match(r'^((?:\(\d+\))?\s*[0-9A-F]+ : )\s*(;;;|\*\*\*|//)', line)
            if m:
                column = m.start(2)
                break
        if column is None:
            return
        top_cpu = None
        org_pending = False
        prev = None
        for line in lines:
            m = re.match(r'^(\(\d+\))?\s*([0-9A-F]+) : ', line)
            if not m:
                continue
            addr = int(m.group(2), self.radix)
            field, src = line[m.end():column], line[column:]
            words = re.split(r';|\*\*\*', src)[0].split()
            if not words:
                continue
            if not src[:1].isspace():
                name = words[0].rstrip(':,')
                if len(words) == 1 or words[0].endswith(':') or words[0].endswith(','):
                    self.labels[name.lower()] = addr
                if words[0].endswith(':') or len(words) > 1:
                    words = words[1:]
            if not words:
                continue
            mnemonic = words[0].lower()
            if mnemonic in ('cpu', '.cpu'):
                self.cpu = words[1]
                if m.group(1) is None and top_cpu is None:
                    top_cpu = words[1]
            if mnemonic in ('org', '.org', '*'):
                org_pending = True
            if mnemonic.lstrip('.') in ('fpu', 'pmmu'):
                self.opts.append(f'--{mnemonic.lstrip(".")}={words[1]}')
            if not field.strip() or field.strip().startswith('='):
                continue
            size = len(field.replace(' ', '')) // 2
            operand = ' '.join(words[1:])
            if mnemonic in DIRECTIVES:
                self.data[addr] = (size, operand)
                if prev and prev[0] + prev[1] == addr and prev[2] in CALLS:
                    self.inlines.setdefault(prev[3], set()).add((size, operand))
                prev = None
            else:
                prev = (addr, size, mnemonic, words[1].lower() if len(words) > 1 else '')
                if org_pending:
                    self.orgs.append(addr)
                    org_pending = False
                self.code[addr] = mnemonic
        self.cpu = top_cpu or self.cpu
        if self.cpu and re.match(X86_CPUS, self.cpu, re.I):
            self.opts += X86_OPTS

    def hints(self):
        """Entries at org starts, inline hints for calls followed by data, vectors."""
        hints = [f'entry 0x{a:X}' for a in sorted(set(self.orgs + sorted(self.code)[:1]))]
        for target, uses in sorted(self.inlines.items()):
            addr = self.labels.get(target)
            if addr is None or len({size for size, _ in uses}) != 1:
                continue
            code = all(self.labels.get(o.strip().lower()) in self.code for _, o in uses)
            hints.append(f'inline 0x{addr:X} 0x{next(iter(uses))[0]:X}' + (' codeptr' if code else ''))
        for addr, (size, operand) in sorted(self.data.items()):
            target = self.labels.get(operand.strip().lower())
            if target in self.code and size in (2, 4) and ',' not in operand:
                hints.append(f'codeptr 0x{addr:X}')
        return hints


def traced_starts(listing_path, radix):
    """Instruction starts in a dis listing: lines with bytes and a mnemonic."""
    starts = set()
    column = None
    for line in open(listing_path).read().splitlines():
        m = re.match(r'^\s*([0-9A-F]+) : ', line)
        if not m:
            continue
        if column is None:
            cpu = re.search(r'\s{2,}(cpu)\b', line, re.I)
            if cpu:
                column = cpu.start(1)
            continue
        src = line[column:].strip()
        if not src or src[-1] in ':,' or not line[m.end():column].strip():
            continue
        mnemonic = src.split()[0].lower()
        if mnemonic in DIRECTIVES or re.fullmatch(r"[0-9$>][0-9a-fA-FhHxX']*", mnemonic):
            continue
        starts.add(int(m.group(1), radix))
    return starts


def check(samples, out, name):
    base = os.path.join(samples, name)
    binary = next((f'{base}.{e}' for e in ('hex', 's19', 's28', 's37', 'HEX')
                   if os.path.exists(f'{base}.{e}')), None)
    listing = Listing(base + '.lst')
    if binary is None or listing.cpu is None:
        return f'{name:28s} skipped: no ' + ('binary' if binary is None else 'cpu directive')
    work = os.path.join(out, name)
    os.makedirs(work, exist_ok=True)
    hints = os.path.join(work, 'hints')
    open(hints, 'w').write('\n'.join(listing.hints()) + '\n')
    traced = os.path.join(work, 'traced.asm')
    run = subprocess.run([DIS, '-C', listing.cpu] + listing.opts + ['--hints=' + hints, '-o', traced,
                          '-l', os.path.join(work, 'traced.lst'), binary],
                         capture_output=True, text=True)
    if not os.path.exists(traced):
        return f'{name:28s} {listing.cpu:10s} dis failed: {run.stderr.strip()[:80]}'
    errors = sum(1 for e in run.stderr.splitlines() if e.startswith('trace:'))
    starts = traced_starts(os.path.join(work, 'traced.lst'), listing.radix)
    false = sorted(a for a in starts if a not in listing.code)
    missed = sorted(a for a in listing.code if a not in starts)
    lines = open(traced).read().splitlines(True)
    modes = [o.replace('--', '        ').replace('=', ' ') + '\n' for o in listing.opts
             if o not in X86_OPTS]
    open(traced, 'w').write(''.join(lines[:1] + modes + lines[1:]))
    ext = binary.rsplit('.', 1)[1].lower()
    again = os.path.join(work, f'traced.{ext}')
    run = subprocess.run([ASM, '-n', '-H16' if ext == 'hex' else '-S16', '-o', again, traced],
                         capture_output=True, text=True)
    asm_errors = sum(1 for l in (run.stdout + run.stderr).splitlines() if 'error' in l.lower())
    mem, ref = (image(again) if os.path.exists(again) else {}), image(binary)
    diff = sum(1 for a in set(mem) | set(ref) if mem.get(a) != ref.get(a))
    reached = 100.0 * (len(listing.code) - len(missed)) / max(1, len(listing.code))
    return (f'{name:28s} {listing.cpu:10s} code={len(listing.code):5d} reached={reached:5.1f}% '
            f'FALSE={len(false):3d} traceerr={errors:3d} asmerr={asm_errors:3d} '
            + ('SAME' if diff == 0 else f'DIFF({diff})'))


def main(args):
    jobs, out = os.cpu_count() or 1, 'trace-samples'
    while args[:1] in (['-j'], ['-o']):
        if args[0] == '-j':
            jobs = int(args[1])
        else:
            out = args[1]
        args = args[2:]
    if not args:
        print('usage: trace-samples.py [-j N] [-o OUT] SAMPLES [NAME...]', file=sys.stderr)
        return 2
    samples, names = args[0], args[1:]
    if not names:
        names = sorted(os.path.join(d, f[:-4]) for d in os.listdir(samples)
                       if os.path.isdir(os.path.join(samples, d))
                       for f in os.listdir(os.path.join(samples, d)) if f.endswith('.lst'))
    with concurrent.futures.ThreadPoolExecutor(jobs) as pool:
        results = list(pool.map(functools.partial(check, samples, out), names))
    for line in results:
        print(line)
    same = sum(1 for line in results if line.endswith('SAME'))
    false = sum(1 for line in results if 'FALSE=' in line and 'FALSE=  0' not in line)
    print(f'{same}/{len(results)} reassemble to the same bytes, {false} decode data as code')
    return 0


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
