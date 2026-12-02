/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/*
 * Checks the NeXT C kits of libsys: exceptions, zones, hash tables and
 * unique strings, streams, the Mach-O helpers and the btree comparators.
 * Prints one line per failure and a summary.
 */
#include <btree/protocols.h>
#include <fcntl.h>
#include <mach-o/arch.h>
#include <mach-o/getsect.h>
#include <mach-o/loader.h>
#include <mach-o/nlist.h>
#include <mach-o/swap.h>
#include <objc/error.h>
#include <objc/hashtable.h>
#include <objc/zone.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <streams/streams.h>
#include <unistd.h>

static int failures, checks;
#define CHECK(c)                                                   \
    do {                                                           \
        ++checks;                                                  \
        if (!(c)) {                                                \
            ++failures;                                            \
            printf("FAIL line %d: %s\n", __LINE__, #c);            \
        }                                                          \
    } while (0)

/* Raises an exception with code 1234 from a nested call. */
static void
raise_it(void)
{
    NX_RAISE(1234, "one", "two");
}

/* Returns the code of the exception that raise_it raises, or -1. */
static int
catch_it(void)
{
    int code = -1;
    NX_DURING
        raise_it();
    NX_HANDLER
        code = NXLocalHandler.code;
    NX_ENDHANDLER
    return code;
}

/* Returns 7 from inside a handler block with NX_VALRETURN. */
static int
valreturn(void)
{
    NX_DURING
        NX_VALRETURN(7);
    NX_HANDLER
    NX_ENDHANDLER
    return 0;
}

/* Checks exceptions: catch, nested handlers, reraise and NX_VALRETURN. */
static void
test_exceptions(void)
{
    volatile int inner = 0, outer = 0;

    CHECK(catch_it() == 1234);
    CHECK(valreturn() == 7);
    /* After NX_VALRETURN, a new exception must go to a live handler. */
    CHECK(catch_it() == 1234);
    NX_DURING
        NX_DURING
            NX_RAISE(55, 0, 0);
        NX_HANDLER
            inner = NXLocalHandler.code;
            NX_RERAISE();
        NX_ENDHANDLER
    NX_HANDLER
        outer = NXLocalHandler.code;
    NX_ENDHANDLER
    CHECK(inner == 55);
    CHECK(outer == 55);
}

/* Checks zones: allocation, the zone of a block and zone destruction. */
static void
test_zones(void)
{
    NXZone *def = NXDefaultMallocZone();
    NXZone *z = NXCreateZone(4096, 4096, 1);
    char *p, *q;

    CHECK(def != NULL);
    CHECK(z != NULL && z != def);
    p = NXZoneMalloc(z, 100);
    q = NXZoneCalloc(z, 10, 10);
    CHECK(p != NULL && q != NULL);
    CHECK(q[0] == 0 && q[99] == 0);
    CHECK(NXZoneFromPtr(p) == z);
    p = NXZoneRealloc(z, p, 1000);
    CHECK(p != NULL && NXZoneFromPtr(p) == z);
    NXZoneFree(z, q);
    NXNameZone(z, "test");
    CHECK(NXMallocCheck() == 0);
    NXDestroyZone(z);
    p = NXZoneMalloc(def, 10);
    CHECK(NXZoneFromPtr(p) == def);
    NXZoneFree(def, p);
}

/* Checks hash tables of strings, of pointers and unique strings. */
static void
test_hashtables(void)
{
    NXHashTable *t = NXCreateHashTable(NXStrPrototype, 0, NULL);
    NXHashState st;
    NXHashTable *c;
    char name[16];
    void *data;
    int i, n;

    for (i = 0; i < 200; i++) {
        snprintf(name, sizeof(name), "key%d", i);
        NXHashInsert(t, NXCopyStringBuffer(name));
    }
    CHECK(NXCountHashTable(t) == 200);
    CHECK(NXHashMember(t, "key150"));
    CHECK(!NXHashMember(t, "key200"));
    CHECK(strcmp(NXHashGet(t, "key7"), "key7") == 0);
    n = 0;
    st = NXInitHashState(t);
    while (NXNextHashState(t, &st, &data))
        n++;
    CHECK(n == 200);
    c = NXCopyHashTable(t);
    CHECK(NXCompareHashTables(t, c));
    free(NXHashRemove(t, "key3"));
    CHECK(NXCountHashTable(t) == 199);
    CHECK(!NXCompareHashTables(t, c));
    NXFreeHashTable(c);

    t = NXCreateHashTable(NXPtrPrototype, 4, NULL);
    NXHashInsert(t, &n);
    NXHashInsertIfAbsent(t, &n);
    CHECK(NXCountHashTable(t) == 1);
    NXEmptyHashTable(t);
    CHECK(NXCountHashTable(t) == 0);
    NXFreeHashTable(t);

    snprintf(name, sizeof(name), "unique");
    CHECK(NXUniqueString(name) == NXUniqueString("unique"));
    CHECK(NXUniqueStringWithLength("uniqueXYZ", 6) == NXUniqueString("unique"));
    CHECK(NXUniqueString("other") != NXUniqueString("unique"));
}

/* Writes a point given as two ints for the %P format of NXPrintf. */
static void
print_point(NXStream *s, void *item, void *data)
{
    const int *p = item;
    NXPrintf(s, "(%d,%d)%s", p[0], p[1], (const char *)data);
}

/* Checks memory and file streams, NXPrintf, NXScanf, seek and tell. */
static void
test_streams(void)
{
    NXStream *s = NXOpenMemory(NULL, 0, NX_READWRITE);
    char *buf, word[32];
    int len, max, a = 0, b = 0, i;
    int pt[2] = {3, 4};

    CHECK(s != NULL);
    NXRegisterPrintfProc('P', print_point, "!");
    NXPrintf(s, "hello %d %s %P", 42, "world", pt);
    NXFlush(s);
    NXGetMemoryBuffer(s, &buf, &len, &max);
    CHECK(len == 21 && memcmp(buf, "hello 42 world (3,4)!", 21) == 0);
    CHECK(NXTell(s) == 21);
    NXSeek(s, 0, NX_FROMSTART);
    CHECK(NXScanf(s, "%31s %d", word, &a) == 2);
    CHECK(strcmp(word, "hello") == 0 && a == 42);
    NXSeek(s, 6, NX_FROMSTART);
    CHECK(NXGetc(s) == '4');
    NXUngetc(s);
    CHECK(NXGetc(s) == '4');
    NXSeek(s, 0, NX_FROMEND);
    for (i = 0; i < 5000; i++)
        NXPutc(s, 'a' + i % 26);
    CHECK(NXTell(s) == 5021);
    CHECK(NXSaveToFile(s, "kittest.tmp") == 0);
    NXCloseMemory(s, NX_FREEBUFFER);

    s = NXMapFile("kittest.tmp", NX_READONLY);
    CHECK(s != NULL);
    if (s) {
        CHECK(NXScanf(s, "hello %d", &b) == 1 && b == 42);
        NXSeek(s, 5020, NX_FROMSTART);
        CHECK(NXGetc(s) == 'a' + 4999 % 26);
        CHECK(NXGetc(s) == -1 && NXAtEOS(s));
        NXCloseMemory(s, NX_FREEBUFFER);
    }

    i = open("kittest.tmp", O_RDONLY);
    s = NXOpenFile(i, NX_READONLY);
    CHECK(s != NULL);
    if (s) {
        CHECK(NXGetc(s) == 'h');
        NXSeek(s, 5000, NX_FROMSTART);
        CHECK(NXTell(s) == 5000);
        CHECK(NXGetc(s) == 'a' + 4979 % 26);
        NXClose(s);
    }
    close(i);
    unlink("kittest.tmp");
}

/* Checks the Mach-O helpers on the program itself. */
static void
test_macho(const char *self)
{
    const NXArchInfo *ai = NXGetArchInfoFromName("m68k");
    const NXArchInfo *local = NXGetLocalArchInfo();
    struct mach_header mh;
    struct nlist nl[3];
    int size = 0;
    char *text;

    CHECK(ai != NULL && ai->cputype == CPU_TYPE_MC680x0);
    CHECK(NXGetArchInfoFromCpuType(CPU_TYPE_I386, CPU_SUBTYPE_MULTIPLE) != NULL);
    CHECK(local != NULL);
#ifdef __m68k__
    CHECK(local && local->cputype == CPU_TYPE_MC680x0);
#else
    CHECK(local && local->cputype == CPU_TYPE_I386);
#endif

    text = getsectdata("__TEXT", "__text", &size);
    CHECK(text != NULL && size > 0);
    CHECK(getsegbyname("__TEXT") != NULL);
    CHECK(getsectbyname("__DATA", "__data") != NULL);

    memset(&mh, 0, sizeof(mh));
    mh.magic = MH_MAGIC;
    mh.ncmds = 5;
    swap_mach_header(&mh, NXHostByteOrder() == NX_BigEndian ? NX_LittleEndian
                                                             : NX_BigEndian);
    CHECK(mh.magic == MH_CIGAM && mh.ncmds == 0x05000000);
    CHECK(NXSwapLong(0x11223344) == 0x44332211);
    CHECK(NXSwapShort(0x1122) == 0x2211);

    memset(nl, 0, sizeof(nl));
    nl[0].n_un.n_name = "_main";
    nl[1].n_un.n_name = "_no_such_symbol";
    CHECK(nlist(self, nl) == 1);
    CHECK(nl[0].n_value != 0 && (nl[0].n_type & N_TYPE) == N_SECT);
    CHECK(nl[1].n_value == 0);
}

/* Checks the btree comparators. */
static void
test_btree(void)
{
    long a = 5, b = 9;
    double x = 1.5, y = -2.0;

    CHECK(IXCompareStrings("abc", 4, "abd", 4, NULL) < 0);
    CHECK(IXCompareMonocaseStrings("ABC", 4, "abc", 4, NULL) == 0);
    CHECK(IXCompareBytes("ab", 2, "abc", 3, NULL) < 0);
    CHECK(IXCompareLongs(&a, sizeof(a), &b, sizeof(b), NULL) < 0);
    CHECK(IXCompareDoubles(&x, sizeof(x), &y, sizeof(y), NULL) > 0);
}

/* Runs the checks and prints the summary. */
int
main(int argc, char **argv)
{
    test_exceptions();
    test_zones();
    test_hashtables();
    test_streams();
    test_macho(argv[0]);
    test_btree();
    printf("kittest: %d of %d checks passed\n", checks - failures, checks);
    (void)argc;
    return failures != 0;
}
