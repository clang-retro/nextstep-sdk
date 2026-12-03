/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/* Alert panels for a program with no window server: the text goes to the
 * standard error, and the user types the number of a button. */
#include <appkit/Panel.h>
#import <objc/NXBundle.h>
#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

/* Show the alert and get the answer. */
static int
run_alert(const char *title, const char *msg, const char *b1, const char *b2, const char *b3,
          va_list ap)
{
    const char *buttons[3];
    const int results[3] = {NX_ALERTDEFAULT, NX_ALERTALTERNATE, NX_ALERTOTHER};
    char line[64];
    int i, n = 0;

    buttons[0] = b1 ? b1 : "OK";
    buttons[1] = b2;
    buttons[2] = b3;
    fprintf(stderr, "%s: ", title ? title : "Alert");
    if (msg)
        vfprintf(stderr, msg, ap);
    fputc('\n', stderr);
    for (i = 0; i < 3; i++)
        if (buttons[i])
            n = i + 1;
    if (n == 1 || !isatty(0)) {
        fprintf(stderr, "[%s]\n", buttons[0]);
        return NX_ALERTDEFAULT;
    }
    for (;;) {
        for (i = 0; i < 3; i++)
            if (buttons[i])
                fprintf(stderr, "  %d. %s%s\n", i + 1, buttons[i], i == 0 ? " (default)" : "");
        fputs("? ", stderr);
        if (!fgets(line, sizeof(line), stdin))
            return NX_ALERTDEFAULT;
        if (line[0] == '\n')
            return NX_ALERTDEFAULT;
        i = line[0] - '1';
        if (i >= 0 && i < 3 && buttons[i] && (line[1] == '\n' || line[1] == '\0'))
            return results[i];
    }
}

/* Show an alert and return the button that the user chose. */
int
NXRunAlertPanel(const char *title, const char *msg, const char *defaultButton,
                const char *alternateButton, const char *otherButton, ...)
{
    va_list ap;
    int r;

    va_start(ap, otherButton);
    r = run_alert(title, msg, defaultButton, alternateButton, otherButton, ap);
    va_end(ap);
    return r;
}

/* Look up s in the string table of the main bundle. */
static const char *
local(const char *table, const char *s)
{
    return s ? NXLoadLocalizedStringFromTableInBundle(table, nil, s, s) : NULL;
}

/* Show an alert with strings from a string table. */
int
NXRunLocalizedAlertPanel(const char *table, const char *title, const char *msg,
                         const char *defaultButton, const char *alternateButton,
                         const char *otherButton, ...)
{
    va_list ap;
    int r;

    va_start(ap, otherButton);
    r = run_alert(local(table, title), local(table, msg), local(table, defaultButton),
                  local(table, alternateButton), local(table, otherButton), ap);
    va_end(ap);
    return r;
}
