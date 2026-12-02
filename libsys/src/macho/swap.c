/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/*
 * Change the byte order of Mach-O structures. Most structures hold only
 * 32-bit words (and some 16-bit and 8-bit fields), so the change is the
 * same in each direction. The bit fields of a relocation entry have a
 * different layout in each byte order, so swap_relocation_info uses
 * target_byte_order.
 */
#include <mach-o/swap.h>
#include <stdint.h>

/* Swap n 32-bit words at p. */
static void
swap_words(void *p, unsigned long n)
{
    uint32_t *w = p;
    for (unsigned long i = 0; i < n; i++)
        w[i] = __builtin_bswap32(w[i]);
}

/* Swap the fat header. */
void
swap_fat_header(struct fat_header *h, enum NXByteOrder order)
{
    (void)order;
    swap_words(h, 2);
}

/* Swap n fat_arch entries. */
void
swap_fat_arch(struct fat_arch *a, unsigned long n, enum NXByteOrder order)
{
    (void)order;
    swap_words(a, 5 * n);
}

/* Swap the Mach-O header. */
void
swap_mach_header(struct mach_header *mh, enum NXByteOrder order)
{
    (void)order;
    swap_words(mh, 7);
}

/* Swap the two words at the start of a load command. */
void
swap_load_command(struct load_command *lc, enum NXByteOrder order)
{
    (void)order;
    swap_words(lc, 2);
}

/* Swap a segment command (not its sections). */
void
swap_segment_command(struct segment_command *sg, enum NXByteOrder order)
{
    (void)order;
    swap_words(&sg->cmd, 2);
    swap_words(&sg->vmaddr, 8);
}

/* Swap n sections. */
void
swap_section(struct section *s, unsigned long n, enum NXByteOrder order)
{
    (void)order;
    for (unsigned long i = 0; i < n; i++)
        swap_words(&s[i].addr, 9);
}

/* Swap a symbol table command. */
void
swap_symtab_command(struct symtab_command *st, enum NXByteOrder order)
{
    (void)order;
    swap_words(st, 6);
}

/* Swap a symbol segment command. */
void
swap_symseg_command(struct symseg_command *ss, enum NXByteOrder order)
{
    (void)order;
    swap_words(ss, 4);
}

/* Swap a fixed virtual memory library command. */
void
swap_fvmlib_command(struct fvmlib_command *fl, enum NXByteOrder order)
{
    (void)order;
    swap_words(fl, 5);
}

/* Swap a fixed virtual memory file command. */
void
swap_fvmfile_command(struct fvmfile_command *ff, enum NXByteOrder order)
{
    (void)order;
    swap_words(ff, 4);
}

/* Swap a thread command (not its thread states). */
void
swap_thread_command(struct thread_command *ut, enum NXByteOrder order)
{
    (void)order;
    swap_words(ut, 2);
}

/* Swap an identification command. */
void
swap_ident_command(struct ident_command *id, enum NXByteOrder order)
{
    (void)order;
    swap_words(id, 2);
}

/* Swap n symbols. */
void
swap_nlist(struct nlist *sym, unsigned long n, enum NXByteOrder order)
{
    (void)order;
    for (unsigned long i = 0; i < n; i++) {
        sym[i].n_un.n_strx = (long)__builtin_bswap32((uint32_t)sym[i].n_un.n_strx);
        sym[i].n_desc = (short)__builtin_bswap16((uint16_t)sym[i].n_desc);
        sym[i].n_value = __builtin_bswap32((uint32_t)sym[i].n_value);
    }
}

/* Swap n table of contents entries. */
void
swap_ranlib(struct ranlib *r, unsigned long n, enum NXByteOrder order)
{
    (void)order;
    swap_words(r, 2 * n);
}

/* Swap n relocation entries to target byte order. */
void
swap_relocation_info(struct relocation_info *r, unsigned long n, enum NXByteOrder order)
{
    /* The bit fields as numbers in each byte order:
     *   big endian:    symbolnum 31..8, pcrel 7, length 6..5, extern 4,
     *                  type 3..0
     *   little endian: type 31..28, extern 27, length 26..25, pcrel 24,
     *                  symbolnum 23..0
     * A scattered entry has the same bit numbers in both orders. */
    int to_big = order == NX_BigEndian;
    for (unsigned long i = 0; i < n; i++) {
        uint32_t *w = (uint32_t *)&r[i];
        uint32_t a = w[0], b = w[1];
        uint32_t a_src = a; /* the first word in the source order */
        if (to_big == (NXHostByteOrder() == NX_BigEndian))
            a_src = __builtin_bswap32(a);
        w[0] = __builtin_bswap32(a);
        if (a_src & R_SCATTERED) {
            w[1] = __builtin_bswap32(b);
            continue;
        }
        /* Read the fields in the source order. The source is the other
         * byte order than the target. */
        uint32_t v = b;
        if (to_big == (NXHostByteOrder() == NX_BigEndian))
            v = __builtin_bswap32(b);
        uint32_t sym, pcrel, len, ext, type;
        if (to_big) {
            /* The source is little endian. */
            sym = v & 0xffffff;
            pcrel = (v >> 24) & 1;
            len = (v >> 25) & 3;
            ext = (v >> 27) & 1;
            type = (v >> 28) & 15;
            v = sym << 8 | pcrel << 7 | len << 5 | ext << 4 | type;
        } else {
            sym = v >> 8;
            pcrel = (v >> 7) & 1;
            len = (v >> 5) & 3;
            ext = (v >> 4) & 1;
            type = v & 15;
            v = sym | pcrel << 24 | len << 25 | ext << 27 | type << 28;
        }
        /* Store the value in the target order. */
        if (to_big != (NXHostByteOrder() == NX_BigEndian))
            v = __builtin_bswap32(v);
        w[1] = v;
    }
}

/* Swap the 68k integer registers. */
void
swap_m68k_thread_state_regs(struct m68k_thread_state_regs *cpu, enum NXByteOrder order)
{
    (void)order;
    swap_words(cpu->dreg, 16);
    cpu->pad0 = (short)__builtin_bswap16((uint16_t)cpu->pad0);
    cpu->sr = (short)__builtin_bswap16((uint16_t)cpu->sr);
    cpu->pc = (int)__builtin_bswap32((uint32_t)cpu->pc);
}

/* Swap the 68882 registers. */
void
swap_m68k_thread_state_68882(struct m68k_thread_state_68882 *fpu, enum NXByteOrder order)
{
    (void)order;
    swap_words(fpu, sizeof *fpu / 4);
}

/* Swap the 68k user register. */
void
swap_m68k_thread_state_user_reg(struct m68k_thread_state_user_reg *u, enum NXByteOrder order)
{
    (void)order;
    swap_words(u, 1);
}

/* Swap the i386 registers. */
void
swap_i386_thread_state(i386_thread_state_t *cpu, enum NXByteOrder order)
{
    (void)order;
    swap_words(cpu, 16);
}

/* Swap the i386 exception state. */
void
swap_i386_thread_exceptstate(i386_thread_exceptstate_t *e, enum NXByteOrder order)
{
    (void)order;
    swap_words(e, 2);
}

/* Swap the i386 cthreads state. */
void
swap_i386_thread_cthreadstate(i386_thread_cthreadstate_t *u, enum NXByteOrder order)
{
    (void)order;
    swap_words(u, 1);
}
