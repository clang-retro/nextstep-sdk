/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/* DES encryption of data blocks (NeXTSTEP SDK). */
#ifndef _DES_CRYPT_H_
#define _DES_CRYPT_H_

#define DES_MAXDATA 8192 /* largest number of bytes in one call */

#define DES_DIRMASK 0x1
#define DES_ENCRYPT 0x0
#define DES_DECRYPT 0x1

#define DES_DEVMASK 0x2
#define DES_HW 0x0 /* use a hardware device */
#define DES_SW 0x2 /* use the software */

#define DESERR_NONE 0       /* success */
#define DESERR_NOHWDEVICE 1 /* success, but the software did the work */
#define DESERR_HWERROR 2    /* failure of the hardware */
#define DESERR_BADPARAM 3   /* incorrect parameter */

#define DES_FAILED(err) ((err) > DESERR_NOHWDEVICE)

#ifdef __cplusplus
extern "C" {
#endif
int cbc_crypt(char *key, char *buf, unsigned len, unsigned mode, char *ivec);
int ecb_crypt(char *key, char *buf, unsigned len, unsigned mode);
void des_setparity(char *key);
#ifdef __cplusplus
}
#endif

#endif /* _DES_CRYPT_H_ */
