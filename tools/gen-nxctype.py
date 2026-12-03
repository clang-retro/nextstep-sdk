#!/usr/bin/env python3
# SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
# Copyright (c) 2026 clang-retro contributors
"""Makes the character tables of the NeXTSTEP character set.

Usage: tools/gen-nxctype.py [--check]

The tool writes libsys/lib/appkit/nxctypetab.c: the type of each
character, the case conversion, the ASCII text of each character and
the default string order table (NXDefaultStringOrderTable) and the
character categories of the English and C word tables.
The tool uses the Unicode character database of Python. With --check,
the tool writes nothing and fails if the file is not up to date.
"""
import os
import sys
import unicodedata

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
OUT = os.path.join(ROOT, 'libsys', 'lib', 'appkit', 'nxctypetab.c')

# The Unicode code point of the NeXTSTEP characters 0x80 to 0xFD.
# 0xFE and 0xFF are not defined.
UPPER_HALF = [
    0x00A0, 0x00C0, 0x00C1, 0x00C2, 0x00C3, 0x00C4, 0x00C5, 0x00C7,
    0x00C8, 0x00C9, 0x00CA, 0x00CB, 0x00CC, 0x00CD, 0x00CE, 0x00CF,
    0x00D0, 0x00D1, 0x00D2, 0x00D3, 0x00D4, 0x00D5, 0x00D6, 0x00D9,
    0x00DA, 0x00DB, 0x00DC, 0x00DD, 0x00DE, 0x00B5, 0x00D7, 0x00F7,
    0x00A9, 0x00A1, 0x00A2, 0x00A3, 0x2044, 0x00A5, 0x0192, 0x00A7,
    0x00A4, 0x2019, 0x201C, 0x00AB, 0x2039, 0x203A, 0xFB01, 0xFB02,
    0x00AE, 0x2013, 0x2020, 0x2021, 0x00B7, 0x00A6, 0x00B6, 0x2022,
    0x201A, 0x201E, 0x201D, 0x00BB, 0x2026, 0x2030, 0x00AC, 0x00BF,
    0x00B9, 0x02CB, 0x00B4, 0x02C6, 0x02DC, 0x00AF, 0x02D8, 0x02D9,
    0x00A8, 0x00B2, 0x02DA, 0x00B8, 0x00B3, 0x02DD, 0x02DB, 0x02C7,
    0x2014, 0x00B1, 0x00BC, 0x00BD, 0x00BE, 0x00E0, 0x00E1, 0x00E2,
    0x00E3, 0x00E4, 0x00E5, 0x00E7, 0x00E8, 0x00E9, 0x00EA, 0x00EB,
    0x00EC, 0x00C6, 0x00ED, 0x00AA, 0x00EE, 0x00EF, 0x00F0, 0x00F1,
    0x0141, 0x00D8, 0x0152, 0x00BA, 0x00F2, 0x00F3, 0x00F4, 0x00F5,
    0x00F6, 0x00E6, 0x00F9, 0x00FA, 0x00FB, 0x0131, 0x00FC, 0x00FD,
    0x0142, 0x00F8, 0x0153, 0x00DF, 0x00FE, 0x00FF,
]

# ASCII text for the characters that have no ASCII decomposition.
ASCII_EXTRA = {
    0x00A0: ' ', 0x00D7: 'x', 0x00F7: '/', 0x00A9: '(C)', 0x00A1: '!',
    0x00A2: 'c', 0x00A3: 'L', 0x2044: '/', 0x00A5: 'Y', 0x0192: 'f',
    0x00A7: 'S', 0x00A4: '$', 0x2019: "'", 0x201C: '"', 0x00AB: '<<',
    0x2039: '<', 0x203A: '>', 0x00AE: '(R)', 0x2013: '-', 0x2020: '+',
    0x2021: '+', 0x00B7: '.', 0x00A6: '|', 0x00B6: 'P', 0x2022: '*',
    0x201A: ',', 0x201E: ',,', 0x201D: '"', 0x00BB: '>>', 0x2026: '...',
    0x2030: '%o', 0x00AC: '!', 0x00BF: '?', 0x02CB: '`', 0x00B4: "'",
    0x02C6: '^', 0x02DC: '~', 0x00AF: '-', 0x02D8: '', 0x02D9: '',
    0x00A8: '"', 0x02DA: '', 0x00B8: ',', 0x02DD: '"', 0x02DB: '',
    0x02C7: '', 0x2014: '--', 0x00B1: '+-', 0x00BC: '1/4', 0x00BD: '1/2',
    0x00BE: '3/4', 0x00C6: 'AE', 0x00E6: 'ae', 0x00D0: 'D', 0x00F0: 'd',
    0x00DE: 'TH', 0x00FE: 'th', 0x0141: 'L', 0x0142: 'l', 0x00D8: 'O',
    0x00F8: 'o', 0x0152: 'OE', 0x0153: 'oe', 0x00DF: 'ss', 0x0131: 'i',
    0x00B5: 'u', 0x00AA: 'a', 0x00BA: 'o', 0x00B9: '1', 0x00B2: '2',
    0x00B3: '3', 0xFB01: 'fi', 0xFB02: 'fl',
}

U, L, N, S, P, C, X, B = 0o1, 0o2, 0o4, 0o10, 0o20, 0o40, 0o100, 0o200


def code_point(c):
    """Returns the Unicode code point of character c, or None."""
    if c < 0x80:
        return c
    if c - 0x80 < len(UPPER_HALF):
        return UPPER_HALF[c - 0x80]
    return None


def char_type(c):
    """Returns the type bits of character c."""
    u = code_point(c)
    if u is None:
        return 0
    if c < 0x80:
        t = 0
        ch = chr(c)
        if ch.isupper():
            t |= U
        if ch.islower():
            t |= L
        if ch.isdigit():
            t |= N
        if ch in ' \t\n\r\v\f':
            t |= S
        if ch in ' \t':
            t |= B
        if 32 < c < 127 and not ch.isalnum():
            t |= P
        if c < 32 or c == 127:
            t |= C
        if ch in '0123456789abcdefABCDEF':
            t |= X
        return t
    cat = unicodedata.category(chr(u))
    if u == 0x00A0:
        return S | B
    if cat == 'Lu':
        return U
    if cat == 'Ll':
        return L
    if cat.startswith('L'):
        return L
    return P


def other_case(c):
    """Returns the character of the other case, or c."""
    u = code_point(c)
    if u is None:
        return c
    ch = chr(u)
    other = ch.lower() if ch.isupper() else ch.upper() if ch.islower() else ch
    if len(other) != 1:
        return c
    for d in range(256):
        if code_point(d) == ord(other):
            return d
    return c


def to_ascii(c):
    """Returns the ASCII text of character c."""
    u = code_point(c)
    if u is None:
        return ''
    if u < 0x80:
        return chr(u)
    if u in ASCII_EXTRA:
        return ASCII_EXTRA[u]
    s = ''.join(x for x in unicodedata.normalize('NFKD', chr(u)) if ord(x) < 0x80)
    if not s:
        raise ValueError('no ASCII text for U+%04X' % u)
    return s


def c_string(s):
    """Returns s as a C string literal."""
    out = ''
    for ch in s:
        if ch in '\\"':
            out += '\\' + ch
        elif ord(ch) < 32 or ord(ch) >= 127:
            out += '\\%03o' % ord(ch)
        else:
            out += ch
    return '"' + out + '"'


def order_keys(c):
    """Returns the sort keys of character c: (group, base, case). Groups:
    0 control or not defined, 1 space, 2 symbol, 3 digit, 4 letter. An
    accented letter has the base of its letter, so it sorts with it."""
    u = code_point(c)
    t = char_type(c)
    if u is None or t & C:
        return (0, c, 0)
    if t & S:
        return (1, c, 0)
    a = to_ascii(c)
    if t & (U | L) and a and a[0].isalpha():
        return (4, ord(a[0].lower()), 0 if t & U else 1)
    if a and len(a) == 1 and a.isdigit():
        return (3, ord(a), 0)
    return (2, c, 0)


def dense_ranks(keys):
    """Returns the rank (from 1) of each key in the sorted set of keys."""
    order = {k: i + 1 for i, k in enumerate(sorted(set(keys)))}
    return [order[k] for k in keys]


def order_tables():
    """Returns the four rows of the default string order table: primary,
    secondary, primaryCI and secondaryCI."""
    keys = [order_keys(c) for c in range(256)]
    primary = dense_ranks(keys)
    primary_ci = dense_ranks([k[:2] for k in keys])

    def secondary(group):
        """Give the characters of each group a rank in the order of their
        codes, from 0."""
        out = [0] * 256
        seen = {}
        for c in range(256):
            g = group(c)
            out[c] = seen.get(g, 0)
            seen[g] = out[c] + 1
        return out

    def fold(c):
        """The character with the case of a lowercase letter."""
        return other_case(c) if keys[c][0] == 4 and char_type(c) & U else c

    second = secondary(lambda c: primary[c])
    second_ci = [second[fold(c)] if primary_ci[fold(c)] == primary_ci[c] else second[c]
                 for c in range(256)]
    return primary, second, primary_ci, second_ci


def word_category(c, lang):
    """Returns the word table category of character c. English: 0 space,
    1 newline, 2 letter or digit, 3 hyphen or dash, 4 other symbol, 5
    apostrophe. C: 0 space, 1 newline, 2 identifier character, 3 other
    symbol."""
    u = code_point(c)
    if u in (0x20, 0x09, 0xA0):
        return 0
    if u == 0x0A:
        return 1
    if u is not None and (char_type(c) & (U | L | N) or (lang == 'c' and u == 0x5F)):
        return 2
    if lang == 'c':
        return 3
    if u in (0x2D, 0x2013, 0x2014):
        return 3
    if u in (0x27, 0x2019):
        return 5
    return 4


def text():
    """Returns the text of the file."""
    out = ['/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */\n',
           '/* Copyright (c) 2026 clang-retro contributors */\n',
           '/* Made by tools/gen-nxctype.py. Do not edit. */\n',
           '/* The character tables of the NeXTSTEP character set. */\n\n',
           '#include <appkit/Text.h>\n\n',
           '/* The type bits of each character (_U, _L, _N, _S, _P, _C, _X, _B). */\n',
           'unsigned char _NX_CTypeTable_[256] = {\n']
    for i in range(0, 256, 8):
        out.append('    ' + ', '.join('0%03o' % char_type(c) for c in range(i, i + 8)) + ',\n')
    out.append('};\n\n/* The character of the other case of each character. */\n')
    out.append('unsigned char _NX_ULTable_[256] = {\n')
    for i in range(0, 256, 8):
        out.append('    ' + ', '.join('0x%02x' % other_case(c) for c in range(i, i + 8)) + ',\n')
    out.append('};\n\n/* The ASCII text of each character. */\n')
    out.append('const char *const _NXAsciiTable[256] = {\n')
    for c in range(256):
        out.append('    %s,\n' % c_string(to_ascii(c)))
    out.append('};\n\n/* The default string order: the primary rank, the secondary rank,\n'
               ' * and both again with no case. */\n')
    for lang, name in (('english', '_NXEnglishCharCats'), ('c', '_NXCCharCats')):
        out.append('/* The word table categories of the %s word tables. */\n' %
                   ('English' if lang == 'english' else 'C'))
        out.append('const unsigned char %s[256] = {\n' % name)
        for i in range(0, 256, 16):
            out.append('    ' + ', '.join('%d' % word_category(c, lang)
                                          for c in range(i, i + 16)) + ',\n')
        out.append('};\n\n')
    out.append('NXStringOrderTable _NXDefaultOrderTable = {\n')
    for row in order_tables():
        out.append('    {\n')
        for i in range(0, 256, 12):
            out.append('        ' + ', '.join('%d' % v for v in row[i:i + 12]) + ',\n')
        out.append('    },\n')
    out.append('};\n')
    return ''.join(out)


def main():
    """Writes the file, or checks it with --check."""
    new = text()
    old = open(OUT).read() if os.path.exists(OUT) else None
    if old == new:
        return 0
    if '--check' in sys.argv[1:]:
        print('not up to date: ' + os.path.relpath(OUT, ROOT))
        return 1
    with open(OUT, 'w') as f:
        f.write(new)
    print('wrote ' + os.path.relpath(OUT, ROOT))
    return 0


if __name__ == '__main__':
    sys.exit(main())
