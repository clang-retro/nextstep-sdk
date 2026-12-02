/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/* Change the byte order of Mach-O structures (NeXTSTEP SDK). Each
 * function changes the structures to target_byte_order, from the other
 * byte order. */
#ifndef _MACH_O_SWAP_H_
#define _MACH_O_SWAP_H_

#include <architecture/byte_order.h>
#include <mach-o/fat.h>
#include <mach-o/loader.h>
#include <mach-o/nlist.h>
#include <mach-o/ranlib.h>
#include <mach-o/reloc.h>
#include <mach/m68k/thread_status.h>
#include <mach/i386/thread_status.h>

#ifdef __cplusplus
extern "C" {
#endif
void swap_fat_header(struct fat_header *fat_header, enum NXByteOrder target_byte_order);
void swap_fat_arch(struct fat_arch *fat_archs, unsigned long nfat_arch,
                   enum NXByteOrder target_byte_order);
void swap_mach_header(struct mach_header *mh, enum NXByteOrder target_byte_order);
void swap_load_command(struct load_command *lc, enum NXByteOrder target_byte_order);
void swap_segment_command(struct segment_command *sg, enum NXByteOrder target_byte_order);
void swap_section(struct section *s, unsigned long nsects, enum NXByteOrder target_byte_order);
void swap_symtab_command(struct symtab_command *st, enum NXByteOrder target_byte_order);
void swap_symseg_command(struct symseg_command *ss, enum NXByteOrder target_byte_order);
void swap_fvmlib_command(struct fvmlib_command *fl, enum NXByteOrder target_byte_order);
void swap_fvmfile_command(struct fvmfile_command *ff, enum NXByteOrder target_byte_order);
void swap_thread_command(struct thread_command *ut, enum NXByteOrder target_byte_order);
void swap_ident_command(struct ident_command *ident, enum NXByteOrder target_byte_order);
void swap_nlist(struct nlist *symbols, unsigned long nsymbols,
                enum NXByteOrder target_byte_order);
void swap_ranlib(struct ranlib *ranlibs, unsigned long nranlibs,
                 enum NXByteOrder target_byte_order);
void swap_relocation_info(struct relocation_info *relocs, unsigned long nrelocs,
                          enum NXByteOrder target_byte_order);
void swap_m68k_thread_state_regs(struct m68k_thread_state_regs *cpu,
                                 enum NXByteOrder target_byte_order);
void swap_m68k_thread_state_68882(struct m68k_thread_state_68882 *fpu,
                                  enum NXByteOrder target_byte_order);
void swap_m68k_thread_state_user_reg(struct m68k_thread_state_user_reg *user_reg,
                                     enum NXByteOrder target_byte_order);
void swap_i386_thread_state(i386_thread_state_t *cpu, enum NXByteOrder target_byte_order);
void swap_i386_thread_exceptstate(i386_thread_exceptstate_t *exc,
                                  enum NXByteOrder target_byte_order);
void swap_i386_thread_cthreadstate(i386_thread_cthreadstate_t *user,
                                   enum NXByteOrder target_byte_order);
#ifdef __cplusplus
}
#endif

#endif /* _MACH_O_SWAP_H_ */
