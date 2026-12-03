/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/* Error reporters, the top-level error handler and NXLogError. */
#include <appkit/errors.h>
#include <appkit/nextstd.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>

extern char **NXArgv;

/* A registered reporter for a range of error codes. */
typedef struct reporter {
    struct reporter *next;
    int min, max;
    NXErrorReporter *proc;
} reporter;

static reporter *reporters;

NXTopLevelErrorHandler *_NXTopLevelErrorHandler = NXDefaultTopLevelErrorHandler;

/* The names of the Application Kit errors, from NX_APPKIT_ERROR_BASE. */
static const char *const appkit_names[] = {
    "NX_longLine",
    "NX_nullSel",
    "NX_wordTablesWrite",
    "NX_wordTablesRead",
    "NX_textBadRead",
    "NX_textBadWrite",
    "NX_powerOff",
    "NX_pasteboardComm",
    "NX_mallocError",
    "NX_printingComm",
    "NX_abortModal",
    "NX_abortPrinting",
    "NX_illegalSelector",
    "NX_appkitVMError",
    "NX_badRtfDirective",
    "NX_badRtfFontTable",
    "NX_badRtfStyleSheet",
    "NX_newerTypedStream",
    "NX_tiffError",
    "NX_printPackageError",
    "NX_badRtfColorTable",
    "NX_journalAborted",
    "NX_draggingError",
    "NX_colorUnknown",
    "NX_colorBadIO",
    "NX_colorNotEditable",
    "NX_badBitmapParams",
    "NX_windowServerComm",
    "NX_unavailableFont",
    "NX_PPDIncludeNotFound",
    "NX_PPDParseError",
    "NX_PPDIncludeStackOverflow",
    "NX_PPDIncludeStackUnderflow",
    "NX_rtfPropOverflow",
};

/* Registers a reporter for the error codes min to max. */
void
NXRegisterErrorReporter(int min, int max, NXErrorReporter *proc)
{
    reporter *r = malloc(sizeof(*r));
    if (!r)
        return;
    r->min = min;
    r->max = max;
    r->proc = proc;
    r->next = reporters;
    reporters = r;
}

/* Removes the reporter that has code in its range. */
void
NXRemoveErrorReporter(int code)
{
    reporter **pp;
    for (pp = &reporters; *pp; pp = &(*pp)->next)
        if (code >= (*pp)->min && code <= (*pp)->max) {
            reporter *dead = *pp;
            *pp = dead->next;
            free(dead);
            return;
        }
}

/*
 * Calls the last registered reporter for the error code. If there is
 * no reporter, writes the error code (and the name of an Application
 * Kit error) with NXLogError.
 */
void
NXReportError(NXHandler *errorState)
{
    reporter *r;
    int code = errorState->code;
    for (r = reporters; r; r = r->next)
        if (code >= r->min && code <= r->max) {
            if (r->proc)
                r->proc(errorState);
            return;
        }
    if (code >= NX_APPKIT_ERROR_BASE &&
        code < NX_APPKIT_ERROR_BASE + (int)(sizeof(appkit_names) / sizeof(appkit_names[0])))
        NXLogError("Application Kit error: %s\n", appkit_names[code - NX_APPKIT_ERROR_BASE]);
    else
        NXLogError("Unknown error code %d\n", code);
}

/* The default top-level handler: it reports the error. */
void
NXDefaultTopLevelErrorHandler(NXHandler *errorState)
{
    if (errorState->code == NX_abortModal || errorState->code == NX_abortPrinting)
        return;
    NXReportError(errorState);
}

/* Writes a message to the standard error, after the program name. */
void
NXLogError(const char *format, ...)
{
    va_list ap;
    const char *name = NXArgv && NXArgv[0] ? NXArgv[0] : "";
    const char *slash = strrchr(name, '/');
    if (slash)
        name = slash + 1;
    if (*name)
        fprintf(stderr, "%s: ", name);
    va_start(ap, format);
    vfprintf(stderr, format, ap);
    va_end(ap);
    fflush(stderr);
}
