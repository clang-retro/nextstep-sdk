/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/* The Application Kit error codes, the top-level error handler and the error reporters. */
#ifndef APPKIT_ERROR_H
#define APPKIT_ERROR_H

#include <objc/error.h>

#define NX_APPKIT_ERROR_BASE 3000 /* the first Application Kit error */
#define NX_APPKITERRBASE 3000
#define NX_APP_ERROR_BASE 10000000 /* the first application error */
#define NX_APPBASE 10000000

/* The Application Kit error codes. */
typedef enum _NXAppkitErrorTokens {
    NX_longLine = NX_APPKIT_ERROR_BASE, /* a text line is too long */
    NX_nullSel,                         /* the text selection is empty */
    NX_wordTablesWrite,                 /* cannot write the word tables */
    NX_wordTablesRead,                  /* cannot read the word tables */
    NX_textBadRead,                     /* cannot read the text */
    NX_textBadWrite,                    /* cannot write the text */
    NX_powerOff,                        /* the power goes off */
    NX_pasteboardComm,                  /* cannot speak to the pasteboard server */
    NX_mallocError,                     /* no memory */
    NX_printingComm,                    /* cannot speak to the print server */
    NX_abortModal,                      /* stops a modal panel */
    NX_abortPrinting,                   /* stops printing */
    NX_illegalSelector,                 /* the selector is not correct */
    NX_appkitVMError,                   /* a virtual memory call failed */
    NX_badRtfDirective,
    NX_badRtfFontTable,
    NX_badRtfStyleSheet,
    NX_newerTypedStream,
    NX_tiffError,
    NX_printPackageError,
    NX_badRtfColorTable,
    NX_journalAborted,
    NX_draggingError,
    NX_colorUnknown,     /* the color name or number is not in the list */
    NX_colorBadIO,       /* cannot read or write a color list */
    NX_colorNotEditable, /* the color list cannot be changed */
    NX_badBitmapParams,  /* the bitmap parameters do not agree */
    NX_windowServerComm, /* cannot speak to the window server */
    NX_unavailableFont,  /* there is no default font */
    NX_PPDIncludeNotFound,
    NX_PPDParseError,
    NX_PPDIncludeStackOverflow,
    NX_PPDIncludeStackUnderflow,
    NX_rtfPropOverflow
} NXAppkitErrorTokens;

/* Handles an exception that no handler catches. */
typedef void NXTopLevelErrorHandler(NXHandler *errorState);
extern NXTopLevelErrorHandler *_NXTopLevelErrorHandler;
#define NXSetTopLevelErrorHandler(proc) (_NXTopLevelErrorHandler = (proc))
#define NXTopLevelErrorHandler() (_NXTopLevelErrorHandler)

/* The default top-level handler: it reports the error with NXReportError. */
extern NXTopLevelErrorHandler NXDefaultTopLevelErrorHandler;

/* Writes a report of an error. */
typedef void NXErrorReporter(NXHandler *errorState);

#ifdef __cplusplus
extern "C" {
#endif

/* Calls the reporter of the error code, or writes a general report. */
extern void NXReportError(NXHandler *errorState);

/* Registers a reporter for the error codes min to max. */
extern void NXRegisterErrorReporter(int min, int max, NXErrorReporter *proc);

/* Removes the reporter that has the error code in its range. */
extern void NXRemoveErrorReporter(int code);

#ifdef __cplusplus
}
#endif

#endif /* APPKIT_ERROR_H */
