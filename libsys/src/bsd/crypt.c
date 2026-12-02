/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/*
 * DES (FIPS 46) and the functions on it: crypt, setkey and encrypt (the
 * UNIX password functions), and ecb_crypt, cbc_crypt and des_setparity
 * (the Sun DES functions). This is a plain table implementation. It is
 * slow, but small.
 */
#include <des_crypt.h>
#include <errno.h>
#include <stdint.h>
#include <string.h>

/* The initial permutation. */
static const unsigned char IP[64] = {58, 50, 42, 34, 26, 18, 10, 2, 60, 52, 44, 36, 28, 20, 12, 4,
                                     62, 54, 46, 38, 30, 22, 14, 6, 64, 56, 48, 40, 32, 24, 16, 8,
                                     57, 49, 41, 33, 25, 17, 9,  1, 59, 51, 43, 35, 27, 19, 11, 3,
                                     61, 53, 45, 37, 29, 21, 13, 5, 63, 55, 47, 39, 31, 23, 15, 7};

/* The final permutation (the inverse of IP). */
static const unsigned char FP[64] = {40, 8, 48, 16, 56, 24, 64, 32, 39, 7, 47, 15, 55, 23, 63, 31,
                                     38, 6, 46, 14, 54, 22, 62, 30, 37, 5, 45, 13, 53, 21, 61, 29,
                                     36, 4, 44, 12, 52, 20, 60, 28, 35, 3, 43, 11, 51, 19, 59, 27,
                                     34, 2, 42, 10, 50, 18, 58, 26, 33, 1, 41, 9,  49, 17, 57, 25};

/* The expansion of 32 bits to 48 bits. */
static const unsigned char E0[48] = {32, 1,  2,  3,  4,  5,  4,  5,  6,  7,  8,  9,  8,  9,  10, 11,
                                     12, 13, 12, 13, 14, 15, 16, 17, 16, 17, 18, 19, 20, 21, 20, 21,
                                     22, 23, 24, 25, 24, 25, 26, 27, 28, 29, 28, 29, 30, 31, 32, 1};

/* The permutation after the S-boxes. */
static const unsigned char P[32] = {16, 7, 20, 21, 29, 12, 28, 17, 1,  15, 23, 26, 5,  18, 31, 10,
                                    2,  8, 24, 14, 32, 27, 3,  9,  19, 13, 30, 6,  22, 11, 4,  25};

/* The key permutation PC-1. */
static const unsigned char PC1[56] = {57, 49, 41, 33, 25, 17, 9,  1,  58, 50, 42, 34, 26, 18,
                                      10, 2,  59, 51, 43, 35, 27, 19, 11, 3,  60, 52, 44, 36,
                                      63, 55, 47, 39, 31, 23, 15, 7,  62, 54, 46, 38, 30, 22,
                                      14, 6,  61, 53, 45, 37, 29, 21, 13, 5,  28, 20, 12, 4};

/* The key permutation PC-2. */
static const unsigned char PC2[48] = {
    14, 17, 11, 24, 1,  5,  3,  28, 15, 6,  21, 10, 23, 19, 12, 4,  26, 8,  16, 7,  27, 20, 13, 2,
    41, 52, 31, 37, 47, 55, 30, 40, 51, 45, 33, 48, 44, 49, 39, 56, 34, 53, 46, 42, 50, 36, 29, 32};

/* The left shifts of the key halves for each round. */
static const unsigned char shifts[16] = {1, 1, 2, 2, 2, 2, 2, 2, 1, 2, 2, 2, 2, 2, 2, 1};

/* The eight S-boxes. */
static const unsigned char S[8][64] = {
    {14, 4,  13, 1, 2,  15, 11, 8, 3, 10, 6, 12, 5,  9,  0,  7,  0,  15, 7,  4,  14, 2,
     13, 1,  10, 6, 12, 11, 9,  5, 3, 8,  4, 1,  14, 8,  13, 6,  2,  11, 15, 12, 9,  7,
     3,  10, 5,  0, 15, 12, 8,  2, 4, 9,  1, 7,  5,  11, 3,  14, 10, 0,  6,  13},
    {15, 1,  8,  14, 6,  11, 3,  4, 9,  7,  2, 13, 12, 0,  5,  10, 3,  13, 4,  7, 15, 2,
     8,  14, 12, 0,  1,  10, 6,  9, 11, 5,  0, 14, 7,  11, 10, 4,  13, 1,  5,  8, 12, 6,
     9,  3,  2,  15, 13, 8,  10, 1, 3,  15, 4, 2,  11, 6,  7,  12, 0,  5,  14, 9},
    {10, 0,  9,  14, 6, 3,  15, 5,  1,  13, 12, 7, 11, 4,  2,  8,  13, 7, 0,  9, 3, 4,
     6,  10, 2,  8,  5, 14, 12, 11, 15, 1,  13, 6, 4,  9,  8,  15, 3,  0, 11, 1, 2, 12,
     5,  10, 14, 7,  1, 10, 13, 0,  6,  9,  8,  7, 4,  15, 14, 3,  11, 5, 2,  12},
    {7, 13, 14, 3, 0, 6,  9, 10, 1,  2, 8,  5, 11, 12, 4,  15, 13, 8,  11, 5, 6, 15,
     0, 3,  4,  7, 2, 12, 1, 10, 14, 9, 10, 6, 9,  0,  12, 11, 7,  13, 15, 1, 3, 14,
     5, 2,  8,  4, 3, 15, 0, 6,  10, 1, 13, 8, 9,  4,  5,  11, 12, 7,  2,  14},
    {2,  12, 4, 1,  7,  10, 11, 6, 8, 5,  3, 15, 13, 0,  14, 9,  14, 11, 2,  12, 4,  7,
     13, 1,  5, 0,  15, 10, 3,  9, 8, 6,  4, 2,  1,  11, 10, 13, 7,  8,  15, 9,  12, 5,
     6,  3,  0, 14, 11, 8,  12, 7, 1, 14, 2, 13, 6,  15, 0,  9,  10, 4,  5,  3},
    {12, 1,  10, 15, 9,  2,  6, 8,  0, 13, 3,  4,  14, 7,  5, 11, 10, 15, 4, 2, 7, 12,
     9,  5,  6,  1,  13, 14, 0, 11, 3, 8,  9,  14, 15, 5,  2, 8,  12, 3,  7, 0, 4, 10,
     1,  13, 11, 6,  4,  3,  2, 12, 9, 5,  15, 10, 11, 14, 1, 7,  6,  0,  8, 13},
    {4, 11, 2,  14, 15, 0,  8,  13, 3, 12, 9,  7, 5,  10, 6,  1,  13, 0,  11, 7,  4, 9,
     1, 10, 14, 3,  5,  12, 2,  15, 8, 6,  1,  4, 11, 13, 12, 3,  7,  14, 10, 15, 6, 8,
     0, 5,  9,  2,  6,  11, 13, 8,  1, 4,  10, 7, 9,  5,  0,  15, 14, 2,  3,  12},
    {13, 2, 8,  4, 6, 15, 11, 1,  10, 9,  3, 14, 5,  0,  12, 7,  1,  15, 13, 8, 10, 3,
     7,  4, 12, 5, 6, 11, 0,  14, 9,  2,  7, 11, 4,  1,  9,  12, 14, 2,  0,  6, 10, 13,
     15, 3, 5,  8, 2, 1,  14, 7,  4,  10, 8, 13, 15, 12, 9,  0,  3,  5,  6,  11}};

/* The 16 subkeys of 48 bits (one byte for each bit) and the expansion
 * table that the salt of crypt changes. */
struct des_state {
    unsigned char ks[16][48];
    unsigned char e[48];
};

static struct des_state unix_state;

/* Make the subkeys from the 64 key bits (one byte for each bit). */
static void
make_keys(struct des_state *st, const unsigned char *key)
{
    unsigned char cd[56];
    int i, j, k;

    for (i = 0; i < 56; i++)
        cd[i] = key[PC1[i] - 1];
    for (i = 0; i < 16; i++) {
        for (k = 0; k < shifts[i]; k++) {
            unsigned char c = cd[0], d = cd[28];

            memmove(cd, cd + 1, 27);
            cd[27] = c;
            memmove(cd + 28, cd + 29, 27);
            cd[55] = d;
        }
        for (j = 0; j < 48; j++)
            st->ks[i][j] = cd[PC2[j] - 1];
    }
}

/* Encrypt (decrypt nonzero: decrypt) the 64 bits of block (one byte for
 * each bit) in place. */
static void
des_block(const struct des_state *st, unsigned char *block, int decrypt)
{
    unsigned char lr[64], er[48], f[32], t[32];
    unsigned char *l = lr, *r = lr + 32;
    int i, j, round;

    for (i = 0; i < 64; i++)
        lr[i] = block[IP[i] - 1];
    for (round = 0; round < 16; round++) {
        const unsigned char *k = st->ks[decrypt ? 15 - round : round];

        for (i = 0; i < 48; i++)
            er[i] = r[st->e[i] - 1] ^ k[i];
        for (j = 0; j < 8; j++) {
            const unsigned char *b = er + 6 * j;
            int row = (b[0] << 1) | b[5];
            int col = (b[1] << 3) | (b[2] << 2) | (b[3] << 1) | b[4];
            int v = S[j][16 * row + col];

            f[4 * j] = (v >> 3) & 1;
            f[4 * j + 1] = (v >> 2) & 1;
            f[4 * j + 2] = (v >> 1) & 1;
            f[4 * j + 3] = v & 1;
        }
        for (i = 0; i < 32; i++)
            t[i] = l[i] ^ f[P[i] - 1];
        memcpy(l, r, 32);
        memcpy(r, t, 32);
    }
    /* The last round has no exchange of the halves. */
    memcpy(t, l, 32);
    memcpy(l, r, 32);
    memcpy(r, t, 32);
    for (i = 0; i < 64; i++)
        block[i] = lr[FP[i] - 1];
}

/* Set the key of encrypt from 64 bytes of 0 and 1 (the parity bits are
 * not used). */
void
setkey(const char *key)
{
    unsigned char k[64];
    int i;

    for (i = 0; i < 64; i++)
        k[i] = key[i] & 1;
    memcpy(unix_state.e, E0, sizeof(E0));
    make_keys(&unix_state, k);
}

/* Encrypt (edflag 0) or decrypt (edflag nonzero) the 64 bytes of 0 and 1
 * at block in place, with the key of setkey. */
void
encrypt(char *block, int edflag)
{
    unsigned char b[64];
    int i;

    if (unix_state.e[0] == 0)
        memcpy(unix_state.e, E0, sizeof(E0));
    for (i = 0; i < 64; i++)
        b[i] = block[i] & 1;
    des_block(&unix_state, b, edflag != 0);
    for (i = 0; i < 64; i++)
        block[i] = (char)b[i];
}

/* Return the value 0 to 63 of a salt character. */
static int
salt_value(int c)
{
    if (c >= 'a')
        return (c - 'a' + 38) & 63;
    if (c >= 'A')
        return (c - 'A' + 12) & 63;
    return (c - '.') & 63;
}

/* The characters of the output of crypt. */
static const char itoa64[] = "./0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz";

/* Return the UNIX password hash of key with the two salt characters: the
 * salt and 11 characters of 25 encryptions of zero. The result is in a
 * static buffer. */
char *
crypt(const char *key, const char *salt)
{
    static char out[14];
    struct des_state st;
    unsigned char k[64], block[64];
    int i, j, c;

    memset(k, 0, sizeof(k));
    for (i = 0; i < 8 && key[i]; i++)
        for (j = 0; j < 7; j++)
            k[8 * i + j] = (key[i] >> (6 - j)) & 1;
    make_keys(&st, k);
    memcpy(st.e, E0, sizeof(E0));
    for (i = 0; i < 2; i++) {
        c = salt[i] ? salt[i] : 'A';
        if (salt[0] == 0)
            c = 'A';
        out[i] = (char)c;
        c = salt_value(c);
        for (j = 0; j < 6; j++)
            if ((c >> j) & 1) {
                unsigned char t = st.e[6 * i + j];

                st.e[6 * i + j] = st.e[6 * i + j + 24];
                st.e[6 * i + j + 24] = t;
            }
    }
    memset(block, 0, sizeof(block));
    for (i = 0; i < 25; i++)
        des_block(&st, block, 0);
    for (i = 0; i < 11; i++) {
        c = 0;
        for (j = 0; j < 6; j++) {
            int bit = 6 * i + j;

            c = (c << 1) | (bit < 64 ? block[bit] : 0);
        }
        out[2 + i] = itoa64[c];
    }
    out[13] = 0;
    return out;
}

/* The Sun DES functions (des_crypt.h). */

/* Make the subkeys of the 8-byte key. */
static void
key_state(struct des_state *st, const char *key)
{
    unsigned char k[64];
    int i;

    for (i = 0; i < 64; i++)
        k[i] = ((unsigned char)key[i / 8] >> (7 - i % 8)) & 1;
    memcpy(st->e, E0, sizeof(E0));
    make_keys(st, k);
}

/* Encrypt or decrypt the 8 bytes at p in place. */
static void
crypt8(const struct des_state *st, unsigned char *p, int decrypt)
{
    unsigned char b[64];
    int i;

    for (i = 0; i < 64; i++)
        b[i] = (p[i / 8] >> (7 - i % 8)) & 1;
    des_block(st, b, decrypt);
    memset(p, 0, 8);
    for (i = 0; i < 64; i++)
        p[i / 8] |= (unsigned char)(b[i] << (7 - i % 8));
}

/* Encrypt or decrypt (mode DES_ENCRYPT or DES_DECRYPT, with DES_HW or
 * DES_SW) len bytes of buf in place, one block of 8 bytes at a time.
 * Return DESERR_NONE, or DESERR_NOHWDEVICE if DES_HW was asked for (the
 * software did the work), or DESERR_BADPARAM. */
int
ecb_crypt(char *key, char *buf, unsigned len, unsigned mode)
{
    struct des_state st;
    unsigned i;

    if (len % 8 || len > DES_MAXDATA)
        return DESERR_BADPARAM;
    key_state(&st, key);
    for (i = 0; i < len; i += 8)
        crypt8(&st, (unsigned char *)buf + i, mode & DES_DIRMASK);
    return (mode & DES_DEVMASK) == DES_HW ? DESERR_NOHWDEVICE : DESERR_NONE;
}

/* Encrypt or decrypt len bytes of buf in place in cipher block chaining
 * mode with the 8-byte initial vector ivec. ivec gets the vector for the
 * next call. The return value is as for ecb_crypt. */
int
cbc_crypt(char *key, char *buf, unsigned len, unsigned mode, char *ivec)
{
    struct des_state st;
    unsigned char iv[8], save[8];
    unsigned char *p = (unsigned char *)buf;
    unsigned i, j;
    int decrypt = mode & DES_DIRMASK;

    if (len % 8 || len > DES_MAXDATA)
        return DESERR_BADPARAM;
    key_state(&st, key);
    memcpy(iv, ivec, 8);
    for (i = 0; i < len; i += 8, p += 8) {
        if (decrypt) {
            memcpy(save, p, 8);
            crypt8(&st, p, 1);
            for (j = 0; j < 8; j++)
                p[j] ^= iv[j];
            memcpy(iv, save, 8);
        } else {
            for (j = 0; j < 8; j++)
                p[j] ^= iv[j];
            crypt8(&st, p, 0);
            memcpy(iv, p, 8);
        }
    }
    memcpy(ivec, iv, 8);
    return (mode & DES_DEVMASK) == DES_HW ? DESERR_NOHWDEVICE : DESERR_NONE;
}

/* Set the low bit of each byte of the 8-byte key for odd parity. */
void
des_setparity(char *key)
{
    int i, j, n;

    for (i = 0; i < 8; i++) {
        unsigned char c = (unsigned char)key[i] & 0xfe;

        for (n = 0, j = 1; j < 8; j++)
            n += (c >> j) & 1;
        key[i] = (char)(c | ((n & 1) ? 0 : 1));
    }
}
