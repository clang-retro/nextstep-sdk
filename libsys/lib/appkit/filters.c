/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/* The character filters of the Text object. */
#include <appkit/Text.h>
#include <dpsclient/event.h>

/* The arrow keys in the symbol character set. */
#define SYM_LEFT 0xAC
#define SYM_UP 0xAD
#define SYM_RIGHT 0xAE
#define SYM_DOWN 0xAF

/* Filter one character. If fields is YES, Return, Tab and Shift-Tab give
 * movement codes. */
static unsigned short
filter(unsigned short c, int flags, unsigned short charSet, BOOL fields)
{
    if (flags & NX_COMMANDMASK)
        return NX_ILLEGAL;
    if (charSet == NX_SYMBOLSET) {
        switch (c) {
        case SYM_LEFT:
            return NX_LEFT;
        case SYM_RIGHT:
            return NX_RIGHT;
        case SYM_UP:
            return NX_UP;
        case SYM_DOWN:
            return NX_DOWN;
        }
        return c;
    }
    switch (c) {
    case NX_CR:
    case '\n':
        return fields ? NX_RETURN : c;
    case '\t':
        if (!fields)
            return c;
        return (flags & NX_SHIFTMASK) ? NX_BACKTAB : NX_TAB;
    case NX_BTAB:
        return fields ? NX_BACKTAB : c;
    case NX_BACKSPACE:
    case NX_DELETE:
        return c;
    }
    if (c < 0x20)
        return NX_ILLEGAL;
    return c;
}

/* The filter of a text field. */
unsigned short
NXFieldFilter(unsigned short theChar, int flags, unsigned short charSet)
{
    return filter(theChar, flags, charSet, YES);
}

/* The filter of a text editor. */
unsigned short
NXEditorFilter(unsigned short theChar, int flags, unsigned short charSet)
{
    return filter(theChar, flags, charSet, NO);
}
