/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/*
 * The profiling functions. The kernel call profil counts the program
 * counter in a histogram. moncount counts the calls (arcs) from one
 * address to a function. monoutput writes the data in the 4.3BSD gmon.out
 * format:
 *
 *   header      low pc, high pc, size of the header and the histogram
 *   histogram   one unsigned short for each 4 bytes of text
 *   arcs        from pc, self pc, count (one for each arc)
 */
#include <fcntl.h>
#include <mach-o/getsect.h>
#include <monitor.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

int profil(char *buf, int size, int offset, int scale);

/* The gmon.out header. */
struct gmon_hdr {
    char *lowpc;
    char *highpc;
    int ncnt;
};

/* One arc of the call graph. */
struct gmon_arc {
    char *frompc;
    char *selfpc;
    long count;
};

/* The maximum number of text ranges (monstartup and monaddition). */
#define NRANGES 8

static struct {
    char *lowpc, *highpc;
} ranges[NRANGES];
static int nranges;

static char *lowpc, *highpc;
static unsigned short *hist;
static int histsize;  /* bytes */
static int profiling; /* not 0 while profil counts */
static struct gmon_arc *arcs;
static int narcs, maxarcs;

/* The data of the prof interface (monitor). */
static char *mon_buf;
static int mon_bufsiz;

/* Return 1 if pc is in one of the text ranges. */
static int
in_ranges(char *pc)
{
    int i;
    for (i = 0; i < nranges; i++)
        if (pc >= ranges[i].lowpc && pc < ranges[i].highpc)
            return 1;
    return 0;
}

/* Start to count the program counter from lowpc to highpc, and the calls
 * in this range. Stop the old profiling. */
void
monstartup(char *low, char *high)
{
    long text;
    if (hist) {
        moncontrol(0);
        free(hist);
        free(arcs);
        hist = NULL;
        arcs = NULL;
    }
    if (!low || high <= low)
        return;
    lowpc = low;
    highpc = high;
    nranges = 1;
    ranges[0].lowpc = low;
    ranges[0].highpc = high;
    text = high - low;
    histsize = (int)((text / 4 + 1) * sizeof(unsigned short));
    hist = calloc(1, histsize);
    maxarcs = (int)(text / 16 > 64 ? text / 16 : 64);
    arcs = calloc(maxarcs, sizeof *arcs);
    narcs = 0;
    if (!hist || !arcs) {
        free(hist);
        free(arcs);
        hist = NULL;
        arcs = NULL;
        return;
    }
    moncontrol(1);
}

/* Add the text range from lowpc to highpc for the call counts. The
 * histogram does not count this range. */
void
monaddition(char *low, char *high)
{
    if (nranges < NRANGES && low && high > low) {
        ranges[nranges].lowpc = low;
        ranges[nranges].highpc = high;
        nranges++;
    }
}

/* Start (mode not 0) or stop (mode 0) the count of the program
 * counter. */
void
moncontrol(int mode)
{
    if (mode && hist) {
        /* Scale 0x8000: one counter for each 4 bytes of text. */
        profil((char *)hist, histsize, (int)(long)lowpc, 0x8000);
        profiling = 1;
    } else {
        profil(NULL, 0, 0, 0);
        profiling = 0;
    }
}

/* Count one call from frompc to the function at selfpc. */
void
moncount(char *frompc, char *selfpc)
{
    int i;
    if (!arcs || !in_ranges(selfpc))
        return;
    for (i = 0; i < narcs; i++)
        if (arcs[i].frompc == frompc && arcs[i].selfpc == selfpc) {
            arcs[i].count++;
            return;
        }
    if (narcs < maxarcs) {
        arcs[narcs].frompc = frompc;
        arcs[narcs].selfpc = selfpc;
        arcs[narcs].count = 1;
        narcs++;
    }
}

/* Set all the counts to 0. */
void
monreset(void)
{
    if (hist)
        memset(hist, 0, histsize);
    narcs = 0;
}

/* Write the counts to the file filename in the gmon.out format. */
void
monoutput(const char *filename)
{
    struct gmon_hdr h;
    int fd, was = profiling;
    if (!hist)
        return;
    moncontrol(0);
    fd = open(filename, O_WRONLY | O_CREAT | O_TRUNC, 0666);
    if (fd >= 0) {
        h.lowpc = lowpc;
        h.highpc = highpc;
        h.ncnt = (int)sizeof h + histsize;
        write(fd, &h, sizeof h);
        write(fd, hist, histsize);
        if (narcs)
            write(fd, arcs, narcs * sizeof *arcs);
        close(fd);
    }
    if (was)
        moncontrol(1);
}

/* Start to profile all of the text of the program (the __TEXT
 * segment). */
void
moninit(void)
{
    const struct segment_command *s = getsegbyname("__TEXT");
    if (s)
        monstartup((char *)(long)s->vmaddr, (char *)(long)(s->vmaddr + s->vmsize));
}

/* The prof interface. Start to count the program counter from lowpc to
 * highpc in buf (bufsiz shorts). buf starts with a header and cntsiz
 * call counters. If lowpc is null, stop and write buf to mon.out. */
void
monitor(char *low, char *high, char *buf, int bufsiz, int cntsiz)
{
    struct gmon_hdr *h;
    int hdr, scale;
    long text;
    if (!low) {
        int fd;
        profil(NULL, 0, 0, 0);
        if (!mon_buf)
            return;
        fd = open("mon.out", O_WRONLY | O_CREAT | O_TRUNC, 0666);
        if (fd >= 0) {
            write(fd, mon_buf, mon_bufsiz);
            close(fd);
        }
        mon_buf = NULL;
        return;
    }
    hdr = (int)sizeof *h + cntsiz * (int)(2 * sizeof(long));
    bufsiz *= (int)sizeof(short);
    if (!buf || bufsiz <= hdr || high <= low)
        return;
    memset(buf, 0, bufsiz);
    h = (struct gmon_hdr *)buf;
    h->lowpc = low;
    h->highpc = high;
    h->ncnt = cntsiz;
    mon_buf = buf;
    mon_bufsiz = bufsiz;
    /* The scale maps the text on the histogram: 0x10000 gives one
     * counter for each 2 bytes of text. */
    text = high - low;
    if ((long)(bufsiz - hdr) >= text)
        scale = 0x10000;
    else
        scale = (int)(((long long)(bufsiz - hdr) << 16) / text);
    profil(buf + hdr, bufsiz - hdr, (int)(long)low, scale);
}
