/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/* The sizes of the standard paper names, in points. */
#include <appkit/PageLayout.h>
#include <ctype.h>

/* One paper name and its size. */
static const struct {
    const char *name;
    NXSize size;
} papers[] = {
    {"Letter", {612, 792}},    {"LetterSmall", {612, 792}}, {"Legal", {612, 1008}},
    {"Tabloid", {792, 1224}},  {"Ledger", {1224, 792}},     {"Statement", {396, 612}},
    {"Executive", {540, 720}}, {"Folio", {612, 936}},       {"Quarto", {610, 780}},
    {"10x14", {720, 1008}},    {"A3", {842, 1191}},         {"A4", {595, 842}},
    {"A4Small", {595, 842}},   {"A5", {420, 595}},          {"B4", {729, 1032}},
    {"B5", {516, 729}},        {"Envelope", {297, 684}},
};

/* Return 1 if a and b are the same, with no difference of case. */
static int
same(const char *a, const char *b)
{
    for (; *a && *b; a++, b++)
        if (tolower((unsigned char)*a) != tolower((unsigned char)*b))
            return 0;
    return *a == *b;
}

/* Get the size of a paper, or NULL. */
const NXSize *
NXFindPaperSize(const char *paperName)
{
    unsigned i;

    if (!paperName)
        return NULL;
    for (i = 0; i < sizeof(papers) / sizeof(papers[0]); i++)
        if (same(paperName, papers[i].name))
            return &papers[i].size;
    return NULL;
}
