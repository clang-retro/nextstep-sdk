/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/*
 * The low-level interface of the Display PostScript client library.
 * Code that pswrap makes uses this interface: contexts, the table of
 * procedures of a context, binary object sequences, result tables and
 * user names.
 */
#ifndef DPSFRIENDS_H
#define DPSFRIENDS_H

#include <stdarg.h>

/* Token types of a binary object sequence (byte order and real format). */
#define DPS_HI_IEEE 128
#define DPS_LO_IEEE 129
#define DPS_HI_NATIVE 130
#define DPS_LO_NATIVE 131

#ifndef DPS_DEF_TOKENTYPE
#if defined(__BIG_ENDIAN__) || defined(__m68k__) ||                                                \
    (defined(__BYTE_ORDER__) && __BYTE_ORDER__ == __ORDER_BIG_ENDIAN__)
#define DPS_DEF_TOKENTYPE DPS_HI_IEEE
#else
#define DPS_DEF_TOKENTYPE DPS_LO_IEEE
#endif
#endif

/* Object types and the executable attribute of a binary object. */
#define DPS_LITERAL 0
#define DPS_EXEC 0x080
#define DPS_NULL 0
#define DPS_INT 1
#define DPS_REAL 2
#define DPS_NAME 3
#define DPS_BOOL 4
#define DPS_STRING 5
#define DPS_IMMEDIATE 6
#define DPS_ARRAY 9
#define DPS_MARK 10

/* Sizes of the normal header and of the extended header. */
#define DPS_HEADER_SIZE 4
#define DPS_EXT_HEADER_SIZE 8

/* The forms of PostScript language that a context can receive. */
typedef enum { dps_ascii, dps_binObjSeq, dps_encodedTokens } DPSProgramEncoding;

/* How a context receives names: as user name indices or as strings. */
typedef enum { dps_indexed, dps_strings } DPSNameEncoding;

/* The C types of result values and of typed object arrays. */
typedef enum {
    dps_tBoolean,
    dps_tChar,
    dps_tUChar,
    dps_tFloat,
    dps_tDouble,
    dps_tShort,
    dps_tUShort,
    dps_tInt,
    dps_tUInt,
    dps_tLong,
    dps_tULong
} DPSDefinedType;

/* The kind of a context (NeXT addition). */
typedef enum {
    dps_machServer, /* a Mach connection to a window server */
    dps_fdServer,   /* a socket connection to a window server */
    dps_stream      /* an NXStream that receives the PostScript language */
} DPSContextType;

/*
 * One entry of a result table. 'value' points to storage for 'count'
 * values of 'type'. A count of -1 identifies one scalar value.
 */
typedef struct {
    DPSDefinedType type;
    int count;
    char *value;
} DPSResultsRec, *DPSResults;

/* A space: a group of contexts that share virtual memory. */
typedef struct {
    int lastNameIndex;
    struct _t_DPSSpaceProcsRec const *procs;
} DPSSpaceRec, *DPSSpace;

/* The procedures of a space. */
typedef struct _t_DPSSpaceProcsRec {
    void (*DestroySpace)(DPSSpace space);
} DPSSpaceProcsRec, *DPSSpaceProcs;

/*
 * A context. Read the members directly, but use the macros to change
 * them. The library adds private members after the public members.
 */
typedef struct _t_DPSContextRec {
    char *priv; /* for the application; the library does not use it */
    DPSSpace space;
    DPSProgramEncoding programEncoding;
    DPSNameEncoding nameEncoding;
    struct _t_DPSProcsRec const *procs;
    void (*textProc)();
    void (*errorProc)();
    DPSResults resultTable;
    unsigned int resultTableLength;
    struct _t_DPSContextRec *chainParent, *chainChild;
    DPSContextType type; /* NeXT addition */
} DPSContextRec, *DPSContext;

/* The procedures that do the operations of a context. */
typedef struct _t_DPSProcsRec {
    void (*BinObjSeqWrite)(DPSContext ctxt, const void *buf, unsigned int count);
    void (*WriteTypedObjectArray)(DPSContext ctxt, DPSDefinedType type, const void *array,
                                  unsigned int length);
    void (*WriteStringChars)(DPSContext ctxt, const char *buf, unsigned int count);
    void (*WriteData)(DPSContext ctxt, const void *buf, unsigned int count);
    void (*WritePostScript)(DPSContext ctxt, const void *buf, unsigned int count);
    void (*FlushContext)(DPSContext ctxt);
    void (*ResetContext)(DPSContext ctxt);
    void (*UpdateNameMap)(DPSContext ctxt);
    void (*AwaitReturnValues)(DPSContext ctxt);
    void (*Interrupt)(DPSContext ctxt);
    void (*DestroyContext)(DPSContext ctxt);
    void (*WaitContext)(DPSContext ctxt);
    void (*Printf)(DPSContext ctxt, const char *fmt, va_list argList);
    void (*WriteNumString)(DPSContext ctxt, DPSDefinedType type, const void *array,
                           unsigned int count, int scale);
} DPSProcsRec, *DPSProcs;

/* The length of a name object that holds a system name index. */
#define DPSSYSNAME 0x0FFFF

/* A binary object with an integer value. */
typedef struct {
    unsigned char attributedType;
    unsigned char tag;
    unsigned short length;
    long int val;
} DPSBinObjGeneric;

/* A binary object with a real value. */
typedef struct {
    unsigned char attributedType;
    unsigned char tag;
    unsigned short length;
    float realVal;
} DPSBinObjReal;

/* A binary object of any type. Offsets start at the first object. */
typedef struct {
    unsigned char attributedType;
    unsigned char tag;
    unsigned short length;
    union {
        long int integerVal;
        float realVal;
        long int nameVal;
        long int booleanVal;
        long int stringVal;
        long int arrayVal;
    } val;
} DPSBinObjRec, *DPSBinObj;

/* A binary object sequence with the normal (4-byte) header. */
typedef struct {
    unsigned char tokenType;
    unsigned char nTopElements;
    unsigned short length;
    DPSBinObjRec objects[1];
} DPSBinObjSeqRec, *DPSBinObjSeq;

/* A binary object sequence with the extended (8-byte) header. */
typedef struct {
    unsigned char tokenType;
    unsigned char escape; /* 0 identifies the extended header */
    unsigned short nTopElements;
    unsigned long length;
    DPSBinObjRec objects[1];
} DPSExtendedBinObjSeqRec, *DPSExtendedBinObjSeq;

#define DPSAwaitReturnValues(ctxt) (*(ctxt)->procs->AwaitReturnValues)((ctxt))
#define DPSUpdateNameMap(ctxt) (*(ctxt)->procs->UpdateNameMap)((ctxt))
#define DPSBinObjSeqWrite(ctxt, buf, count) (*(ctxt)->procs->BinObjSeqWrite)((ctxt), (buf), (count))
#define DPSPrivCurrentContext() (DPSGetCurrentContext())
#define DPSWriteStringChars(ctxt, buf, count)                                                      \
    (*(ctxt)->procs->WriteStringChars)((ctxt), (buf), (count))
#define DPSWriteTypedObjectArray(ctxt, type, array, length)                                        \
    (*(ctxt)->procs->WriteTypedObjectArray)((ctxt), (type), (array), (length))
#define DPSSetResultTable(ctxt, tbl, len)                                                          \
    (ctxt)->resultTable = (tbl);                                                                   \
    (ctxt)->resultTableLength = (len)
#define DPSWriteNumString(ctxt, type, array, count, scale)                                         \
    (*(ctxt)->procs->WriteNumString)((ctxt), (type), (array), (count), (scale))

#ifdef __cplusplus
extern "C" {
#endif

/* Makes ctxt the current context: the context of the PS wraps. */
extern void DPSSetContext(DPSContext ctxt);

/* Returns the current context, or NULL if there is no current context. */
extern DPSContext DPSGetCurrentContext(void);

/*
 * Gives a user name index to each name in names, and writes it to the
 * location that indices[i] points to. A NULL name is the same as the
 * name before it.
 */
extern void DPSMapNames(DPSContext ctxt, unsigned int nNames, const char *const *names,
                        long int *const *indices);

/* Returns the user name that has the index, or NULL. */
extern const char *DPSNameFromIndex(int index);

#ifdef __cplusplus
}
#endif

#endif /* DPSFRIENDS_H */
