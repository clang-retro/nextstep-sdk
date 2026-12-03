#!/usr/bin/env python3
# SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
# Copyright (c) 2026 clang-retro contributors
"""Makes the Display PostScript wrap headers and functions.

Usage: tools/gen-dpsclient.py [--check]

The tool reads tools/dpsops.txt and writes the headers to
libsys/include/dpsclient and the functions to libsys/lib/dpsclient.
With --check, the tool writes nothing and fails if a file is not
up to date.
"""
import os
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SPEC = os.path.join(ROOT, 'tools', 'dpsops.txt')
INC = os.path.join(ROOT, 'libsys', 'include', 'dpsclient')
LIB = os.path.join(ROOT, 'libsys', 'lib', 'dpsclient')
LICENSE = ('/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */\n'
           '/* Copyright (c) 2026 clang-retro contributors */\n')
NOTE = '/* Made by tools/gen-dpsclient.py from tools/dpsops.txt. Do not edit. */\n'

C_TYPES = {
    'f': 'float {}', 'i': 'int {}', 'b': 'int {}', 's': 'const char *{}',
    'n': 'const char *{}', 'F': 'const float {}[]', 'I': 'const int {}[]',
    'C': 'const char {}[]', 'M': 'const float {}[]', '#': 'int {}',
    'f*': 'float *{}', 'i*': 'int *{}', 'b*': 'int *{}', 's*': 'char *{}',
    'C*': 'char {}[]', 'F*': 'float {}[]', 'I*': 'int {}[]', 'M*': 'float {}[]',
}
RESULTS = {
    'f*': ('dps_tFloat', '-1'), 'i*': ('dps_tInt', '-1'), 'b*': ('dps_tBoolean', '-1'),
    's*': ('dps_tChar', '0x7fffffff'), 'C*': ('dps_tChar', None),
    'F*': ('dps_tFloat', None), 'I*': ('dps_tInt', None), 'M*': ('dps_tFloat', '6'),
}


class Param:
    """One parameter of an operator."""

    def __init__(self, text):
        parts = text.split(':')
        self.kind, self.name = parts[0], parts[1]
        self.count = parts[2] if len(parts) > 2 else None
        if self.kind not in C_TYPES:
            raise ValueError('unknown kind ' + text)

    def is_result(self):
        """Returns True if the parameter is a result."""
        return self.kind.endswith('*')

    def c_decl(self):
        """Returns the C declaration of the parameter."""
        return C_TYPES[self.kind].format(self.name)


class Op:
    """One operator: its name, its parameters and its body."""

    def __init__(self, line):
        body = None
        if ' = ' in line:
            line, body = line.split(' = ', 1)
        words = line.split()
        self.name = words[0]
        self.params = [Param(w) for w in words[1:]]
        if body is None:
            body = [('$' + p.name) for p in self.params
                    if p.kind != '#' and not p.is_result()]
            body.append(self.name)
            body += [('$' + p.name) for p in reversed(self.params) if p.is_result()]
        else:
            body = body.split()
        self.body = body

    def results(self):
        """Returns the result parameters, in C order."""
        return [p for p in self.params if p.is_result()]

    def c_params(self, with_ctxt):
        """Returns the C parameter list."""
        decls = [p.c_decl() for p in self.params]
        if with_ctxt:
            decls.insert(0, 'DPSContext ctxt')
        return ', '.join(decls) if decls else 'void'

    def summary(self):
        """Returns a short description for the comment of a function."""
        sent = ' '.join(w[1:] if w.startswith('$') and not self.param(w[1:]).is_result()
                        else w for w in self.body if not (w.startswith('$') and
                                                          self.param(w[1:]).is_result()))
        res = [p.name for p in self.results()]
        text = 'Sends "%s"' % sent if sent else 'Sends nothing'
        if res:
            text += ' and gets ' + (', '.join(res[:-1]) + ' and ' + res[-1]
                                    if len(res) > 1 else res[0])
        return text

    def param(self, name):
        """Returns the parameter with the name."""
        for p in self.params:
            if p.name == name:
                return p
        raise ValueError('%s: no parameter %s' % (self.name, name))


def read_spec():
    """Reads the operator list. Returns a list of (file, [Op])."""
    groups = []
    for line in open(SPEC):
        line = line.strip()
        if not line or line.startswith('#'):
            continue
        if line.startswith('@'):
            groups.append((line[1:].strip(), []))
        else:
            groups[-1][1].append(Op(line))
    return groups


def header(fname, ops, dps, imports):
    """Returns the text of a wrap header."""
    guard = fname.upper().replace('.', '_')
    out = [LICENSE, NOTE]
    what = 'with an explicit context' if dps else 'for the current context'
    out.append('/* The %s wraps %s. */\n' % ('DPS' if dps else 'PS', what))
    out.append('#ifndef %s\n#define %s\n\n' % (guard, guard))
    for i in imports:
        out.append('#include <dpsclient/%s>\n' % i)
    out.append('\n#ifdef __cplusplus\nextern "C" {\n#endif\n\n')
    prefix = 'DPS' if dps else 'PS'
    for op in ops:
        out.append('/* %s. */\n' % op.summary())
        out.append('extern void %s%s(%s);\n\n' % (prefix, op.name, op.c_params(dps)))
    out.append('#ifdef __cplusplus\n}\n#endif\n\n#endif /* %s */\n' % guard)
    return ''.join(out)


def body_code(op):
    """Returns the C statements that build the sequence of op."""
    lines = []
    results = op.results()
    tags = dict((p.name, i) for i, p in enumerate(results))
    for w in op.body:
        if w.startswith('$'):
            p = op.param(w[1:])
            k = p.kind
            if p.is_result():
                rtype, count = RESULTS[k]
                if count is None:
                    count = p.count
                lines.append('_DPSWrapResult(&wrap_, res_, %d, %s, %s, %s);'
                             % (tags[p.name], rtype, count, p.name))
            elif k == 'f':
                lines.append('_DPSWrapReal(&wrap_, %s);' % p.name)
            elif k in ('i', '#'):
                lines.append('_DPSWrapInt(&wrap_, %s);' % p.name)
            elif k == 'b':
                lines.append('_DPSWrapBool(&wrap_, %s);' % p.name)
            elif k == 's':
                lines.append('_DPSWrapCString(&wrap_, %s);' % p.name)
            elif k == 'n':
                lines.append('_DPSWrapLitName(&wrap_, %s);' % p.name)
            elif k == 'C':
                lines.append('_DPSWrapString(&wrap_, %s, %s);' % (p.name, p.count))
            elif k == 'F':
                lines.append('_DPSWrapFloatArray(&wrap_, %s, %s);' % (p.name, p.count))
            elif k == 'I':
                lines.append('_DPSWrapIntArray(&wrap_, %s, %s);' % (p.name, p.count))
            elif k == 'M':
                lines.append('_DPSWrapFloatArray(&wrap_, %s, 6);' % p.name)
        elif w.lstrip('-').isdigit():
            lines.append('_DPSWrapInt(&wrap_, %s);' % w)
        else:
            lines.append('_DPSWrapName(&wrap_, "%s");' % w)
    return lines


def source(ops, dps, hnames):
    """Returns the text of a wrap source file."""
    out = [LICENSE, NOTE]
    if dps:
        out.append('#include "dpsprivate.h"\n')
    for h in hnames:
        out.append('#include <dpsclient/%s>\n' % h)
    out.append('\n')
    for op in ops:
        args = ', '.join(p.name for p in op.params)
        if dps:
            out.append('/* %s. */\nvoid\nDPS%s(%s)\n{\n' % (op.summary(), op.name,
                                                         op.c_params(True)))
            out.append('    _DPSWrap wrap_;\n')
            n = len(op.results())
            if n:
                out.append('    DPSResultsRec res_[%d];\n' % n)
            out.append('    if (!_DPSWrapBegin(&wrap_, ctxt))\n        return;\n')
            for line in body_code(op):
                out.append('    %s\n' % line)
            out.append('    _DPSWrapEnd(&wrap_, %s, %d);\n}\n\n' % ('res_' if n else 'NULL', n))
        else:
            out.append('/* %s to the current context. */\nvoid\nPS%s(%s)\n{\n'
                       % (op.summary(), op.name, op.c_params(False)))
            out.append('    DPS%s(DPSGetCurrentContext()%s);\n}\n\n'
                       % (op.name, ', ' + args if args else ''))
    return ''.join(out)


def outputs():
    """Returns a dictionary from path to text."""
    files = {}
    for fname, ops in read_spec():
        base = fname[:-2]
        dname = ('d' if fname.startswith('ps') else 'dps') + fname
        first = fname == 'psops.h'
        files[os.path.join(INC, fname)] = header(
            fname, ops, False, ['dpsclient.h'] if first else ['psops.h'])
        files[os.path.join(INC, dname)] = header(
            dname, ops, True, ['dpsclient.h'] if first else ['dpsops.h'])
        files[os.path.join(LIB, base + '.c')] = source(ops, False, [fname, dname])
        files[os.path.join(LIB, dname[:-2] + '.c')] = source(ops, True, [dname])
    return files


def main():
    """Writes the files, or checks them with --check."""
    check = '--check' in sys.argv[1:]
    bad = 0
    for path, text in sorted(outputs().items()):
        old = open(path).read() if os.path.exists(path) else None
        if old == text:
            continue
        if check:
            print('not up to date: ' + os.path.relpath(path, ROOT))
            bad = 1
        else:
            with open(path, 'w') as f:
                f.write(text)
            print('wrote ' + os.path.relpath(path, ROOT))
    return bad


if __name__ == '__main__':
    sys.exit(main())
