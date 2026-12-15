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
# Check the tracing disassembler on the reference binaries. Each binary is
# traced from every instruction start, so every flow row and every label
# form gets used; the traced source is reassembled and its bytes compared
# with the binary. A test passes when the bytes match, or when they differ
# no more than the untraced disassembly does.
#
#     trace-test.py [-j N] [TEST...]    (default: every test_*.asm here)

import concurrent.futures
import os
import re
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.normpath(os.path.join(HERE, '../..'))
DIS = os.path.join(ROOT, 'cli/dis')
ASM = os.path.join(ROOT, 'cli/asm')
FLOW_CHECK = os.path.join(ROOT, 'test/tracer/flow_check')
OUT = os.path.join(HERE, 'trace')

# Options that make the disassembly reassemble at all.
DIS_OPTS = {t: ['--ptr-suffix=on', '--far-insn=on'] for t in (
    'test_i8086', 'test_i80186', 'test_i80286', 'test_i80386', 'test_i80486',
    'test_real_i80386', 'test_real_i80486', 'test_v30', 'test_v33', 'test_v35')}
# The same as Makefile.asm's ASMOPT_*.
ASM_OPTS = {'test_z8001': ['--no-short-direct'], 'test_i80296': ['--signed-prefix']}
# Source directives that set a disassembler option and must reach the
# reassembly too; "maxmode" only when the source doesn't switch it.
MODES = r'fpu|pmmu|extmode|lwordmode'


def image(path):
    """The bytes of an Intel HEX or Motorola S-record file, by address."""
    mem = {}
    base = 0
    for line in open(path):
        line = line.strip()
        if line.startswith(':'):
            count, addr, kind = int(line[1:3], 16), int(line[3:7], 16), int(line[7:9], 16)
            if kind in (2, 4):
                base = int(line[9:13], 16) << (4 if kind == 2 else 16)
            elif kind == 0:
                for i in range(count):
                    mem[base + addr + i] = line[9 + 2 * i:11 + 2 * i]
        elif line[:2] in ('S1', 'S2', 'S3'):
            width = {'1': 4, '2': 6, '3': 8}[line[1]]
            count = int(line[2:4], 16) - width // 2 - 1
            addr = int(line[4:4 + width], 16)
            for i in range(count):
                mem[addr + i] = line[4 + width + 2 * i:6 + width + 2 * i]
    return mem


def differences(path, reference):
    if not os.path.exists(path):
        return len(reference)
    mem = image(path)
    return sum(1 for a in set(mem) | set(reference) if mem.get(a) != reference.get(a))


def assemble(source, extra, ext, out, asm_opts):
    """Reassemble |source| with |extra| directives after its cpu line; returns error count."""
    lines = open(source).read().splitlines(True)
    with open(source, 'w') as f:
        f.write(''.join(lines[:1] + [l + '\n' for l in extra] + lines[1:]))
    fmt = '-H16' if ext == 'hex' else '-S16'
    run = subprocess.run([ASM, '-n', fmt] + asm_opts + ['-o', out, source],
                         capture_output=True, text=True)
    return sum(1 for l in (run.stdout + run.stderr).splitlines() if 'error' in l.lower())


def check(test):
    src = open(os.path.join(HERE, test + '.asm')).read()
    cpu = re.search(r'^\s*\.?cpu\s+(\S+)', src, re.M | re.I).group(1)
    binary = next(os.path.join(HERE, f'{test}.{e}') for e in ('hex', 's19', 's28', 's37')
                  if os.path.exists(os.path.join(HERE, f'{test}.{e}')))
    ext = binary.rsplit('.', 1)[1]
    opts = [f'--{m.group(1)}={m.group(2)}' for m in re.finditer(
        r'^\s*\.?option\s+"?([\w-]+)"?\s*,\s*"?([\w-]+)"?', src, re.M | re.I)]
    opts += [f'--{m.group(1).lower()}={m.group(2)}' for m in re.finditer(
        rf'^\s*\.?({MODES})\s+(\S+)', src, re.M | re.I)]
    extra = [l for l in src.splitlines() if re.match(rf'^\s*\.?(option|{MODES})\s', l, re.I)]
    maxmode = re.findall(r'^\s*\.?maxmode\s+(\S+)', src, re.M | re.I)
    if len(maxmode) == 1:
        opts.append(f'--maximum-mode={maxmode[0]}')
        extra += [l for l in src.splitlines() if re.match(r'^\s*\.?maxmode\s', l, re.I)]
    opts = list({o.split('=')[0]: o for o in opts}.values()) + DIS_OPTS.get(test, [])
    out = os.path.join(OUT, test)
    os.makedirs(out, exist_ok=True)
    reference = image(binary)

    starts = subprocess.run([FLOW_CHECK, '-C', cpu, '--starts'] + opts + [binary],
                            capture_output=True, text=True).stdout
    hints = os.path.join(out, 'hints')
    open(hints, 'w').write(starts)
    traced = os.path.join(out, 'traced.asm')
    subprocess.run([DIS, '-C', cpu] + opts + ['--hints=' + hints, '-o', traced, '-l',
                   os.path.join(out, 'traced.lst'), binary], capture_output=True, text=True)
    plain = os.path.join(out, 'plain.asm')
    subprocess.run([DIS, '-C', cpu] + opts + ['-o', plain, binary], capture_output=True, text=True)

    asm_opts = ASM_OPTS.get(test, [])
    errors = assemble(traced, extra, ext, os.path.join(out, f'traced.{ext}'), asm_opts)
    base_errors = assemble(plain, extra, ext, os.path.join(out, f'plain.{ext}'), asm_opts)
    diff = differences(os.path.join(out, f'traced.{ext}'), reference)
    base = differences(os.path.join(out, f'plain.{ext}'), reference)
    if diff == 0 and errors == 0:
        result = 'PASS'
    elif diff <= base and errors <= base_errors:
        result = 'PASS (as untraced)'
    else:
        result = 'FAIL'
    count = len(starts.splitlines())
    return test, (f'{test:22s} {cpu:12s} starts={count:5d} asmerr={errors:3d}/{base_errors:<3d} '
                  f'diff={diff:5d}/{base:<5d} {result}'), result == 'FAIL'


def main(args):
    jobs = os.cpu_count() or 1
    if args[:1] == ['-j']:
        jobs, args = int(args[1]), args[2:]
    tests = args or sorted(f[:-4] for f in os.listdir(HERE) if re.match(r'test_.*\.asm$', f))
    with concurrent.futures.ThreadPoolExecutor(jobs) as pool:
        results = sorted(pool.map(check, tests))
    for _, line, _ in results:
        print(line)
    failed = [test for test, _, fail in results if fail]
    print(f'{len(results) - len(failed)}/{len(results)} passed'
          + (': FAIL ' + ' '.join(failed) if failed else ''))
    return 1 if failed else 0


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
