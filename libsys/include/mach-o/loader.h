/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/* The Mach-O object file format: the header and the load commands
 * (NeXTSTEP SDK). */
#ifndef _MACHO_LOADER_H_
#define _MACHO_LOADER_H_

#include <mach/machine.h>

typedef int vm_prot_t;

/* The header at the start of a Mach-O file. */
struct mach_header {
    unsigned long magic;
    cpu_type_t cputype;
    cpu_subtype_t cpusubtype;
    unsigned long filetype;
    unsigned long ncmds;
    unsigned long sizeofcmds;
    unsigned long flags;
};

#define MH_MAGIC 0xfeedface
#define MH_CIGAM 0xcefaedfe

#define MH_OBJECT     0x1
#define MH_EXECUTE    0x2
#define MH_FVMLIB     0x3
#define MH_CORE       0x4
#define MH_PRELOAD    0x5
#define MH_DYLIB      0x6
#define MH_DYLINKER   0x7
#define MH_BUNDLE     0x8

#define MH_NOUNDEFS 0x1
#define MH_INCRLINK 0x2
#define MH_DYLDLINK 0x4
#define MH_BINDATLOAD 0x8
#define MH_PREBOUND 0x10

/* The start of each load command. */
struct load_command {
    unsigned long cmd;
    unsigned long cmdsize;
};

#define LC_SEGMENT     0x1
#define LC_SYMTAB      0x2
#define LC_SYMSEG      0x3
#define LC_THREAD      0x4
#define LC_UNIXTHREAD  0x5
#define LC_LOADFVMLIB  0x6
#define LC_IDFVMLIB    0x7
#define LC_IDENT       0x8
#define LC_FVMFILE     0x9
#define LC_PREPAGE     0xa
#define LC_DYSYMTAB    0xb
#define LC_LOAD_DYLIB  0xc
#define LC_ID_DYLIB    0xd
#define LC_LOAD_DYLINKER 0xe
#define LC_ID_DYLINKER 0xf
#define LC_PREBOUND_DYLIB 0x10

/* A string in a load command: its offset from the start of the
 * command. */
union lc_str {
    unsigned long offset;
    char *ptr;
};

/* A segment: a part of the file that goes into memory. */
struct segment_command {
    unsigned long cmd;
    unsigned long cmdsize;
    char segname[16];
    unsigned long vmaddr;
    unsigned long vmsize;
    unsigned long fileoff;
    unsigned long filesize;
    vm_prot_t maxprot;
    vm_prot_t initprot;
    unsigned long nsects;
    unsigned long flags;
};

#define SG_HIGHVM  0x1
#define SG_FVMLIB  0x2
#define SG_NORELOC 0x4

/* A section of a segment. */
struct section {
    char sectname[16];
    char segname[16];
    unsigned long addr;
    unsigned long size;
    unsigned long offset;
    unsigned long align;
    unsigned long reloff;
    unsigned long nreloc;
    unsigned long flags;
    unsigned long reserved1;
    unsigned long reserved2;
};

#define SECTION_TYPE       0x000000ff
#define SECTION_ATTRIBUTES 0xffffff00
#define S_REGULAR          0x0
#define S_ZEROFILL         0x1
#define S_CSTRING_LITERALS 0x2
#define S_4BYTE_LITERALS   0x3
#define S_8BYTE_LITERALS   0x4
#define S_LITERAL_POINTERS 0x5
#define S_ATTR_RELOC       0x00000100

#define SEG_PAGEZERO "__PAGEZERO"
#define SEG_TEXT     "__TEXT"
#define SECT_TEXT    "__text"
#define SECT_FVMLIB_INIT0 "__fvmlib_init0"
#define SECT_FVMLIB_INIT1 "__fvmlib_init1"
#define SEG_DATA     "__DATA"
#define SECT_DATA    "__data"
#define SECT_BSS     "__bss"
#define SECT_COMMON  "__common"
#define SEG_OBJC     "__OBJC"
#define SECT_OBJC_SYMBOLS "__symbol_table"
#define SECT_OBJC_MODULES "__module_info"
#define SECT_OBJC_STRINGS "__selector_strs"
#define SECT_OBJC_REFS    "__selector_refs"
#define SEG_ICON     "__ICON"
#define SECT_ICON_HEADER "__header"
#define SECT_ICON_TIFF   "__tiff"
#define SEG_LINKEDIT "__LINKEDIT"
#define SEG_UNIXSTACK "__UNIXSTACK"

/* A fixed virtual memory shared library. */
struct fvmlib {
    union lc_str name;
    unsigned long minor_version;
    unsigned long header_addr;
};

/* LC_IDFVMLIB and LC_LOADFVMLIB. */
struct fvmlib_command {
    unsigned long cmd;
    unsigned long cmdsize;
    struct fvmlib fvmlib;
};

/* LC_THREAD and LC_UNIXTHREAD: the flavor, count and state of each
 * thread state follow. */
struct thread_command {
    unsigned long cmd;
    unsigned long cmdsize;
};

/* LC_SYMTAB: the symbol table and the string table. */
struct symtab_command {
    unsigned long cmd;
    unsigned long cmdsize;
    unsigned long symoff;
    unsigned long nsyms;
    unsigned long stroff;
    unsigned long strsize;
};

/* LC_SYMSEG: the old GNU symbol segment. */
struct symseg_command {
    unsigned long cmd;
    unsigned long cmdsize;
    unsigned long offset;
    unsigned long size;
};

/* LC_IDENT: identification strings follow. */
struct ident_command {
    unsigned long cmd;
    unsigned long cmdsize;
};

/* LC_FVMFILE: a file to put in the address space. */
struct fvmfile_command {
    unsigned long cmd;
    unsigned long cmdsize;
    union lc_str name;
    unsigned long header_addr;
};

#endif /* _MACHO_LOADER_H_ */
