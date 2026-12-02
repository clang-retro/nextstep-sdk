/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/*
 * random, srandom, initstate and setstate: the 4.3BSD random number
 * generator. The generator is an additive feedback generator: each
 * result is the sum of two earlier values of a table of deg words, sep
 * places apart. A state of less than 32 bytes uses a linear congruential
 * generator. The first word of a state keeps the type and the position,
 * so setstate can continue the sequence of a state.
 *
 * build-sysroot.sh removes picolibc's random and srandom from libc.a.
 */
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>

/* The degree and the separation of each type. */
static const int degrees[5] = {0, 7, 15, 31, 63};
static const int seps[5] = {0, 3, 1, 3, 1};

#define MAX_TYPES 5

/* The default state: type 3 (degree 31), as srandom(1) makes it. */
static uint32_t default_table[32];

static uint32_t *state = default_table + 1;
static int rand_type = 3;
static int rand_deg = 31;
static int rand_sep = 3;
static int front = 3; /* index of the front value */
static int rear;      /* index of the rear value */
static int seeded;

/* Keep the type and the position in the word before the table. */
static void
save_position(void)
{
    if (rand_type == 0)
        state[-1] = 0;
    else
        state[-1] = (uint32_t)(MAX_TYPES * rear + rand_type);
}

/* Return the next value of the linear congruential generator. */
static uint32_t
lcg(uint32_t x)
{
    return x * 1103515245U + 12345U;
}

/* Start the sequence of the current state with seed x. */
void
srandom(unsigned int x)
{
    int i;

    seeded = 1;
    state[0] = x;
    if (rand_type == 0)
        return;
    for (i = 1; i < rand_deg; i++)
        state[i] = lcg(state[i - 1]);
    front = rand_sep;
    rear = 0;
    for (i = 0; i < 10 * rand_deg; i++)
        (void)random();
    save_position();
}

/* Return a random number from 0 to 2**31 - 1. */
long
random(void)
{
    uint32_t r;

    if (!seeded)
        srandom(1);
    if (rand_type == 0) {
        state[0] = lcg(state[0]) & 0x7fffffffU;
        return (long)state[0];
    }
    state[front] += state[rear];
    r = (state[front] >> 1) & 0x7fffffffU;
    if (++front >= rand_deg)
        front = 0;
    if (++rear >= rand_deg)
        rear = 0;
    save_position();
    return (long)r;
}

/* Use the n bytes at arg as the state, start it with seed, and return the
 * old state. n must be 8 or more; a larger state gives a better
 * sequence. */
char *
initstate(unsigned int seed, char *arg, size_t n)
{
    char *old = (char *)(state - 1);
    int type;

    if (n < 8)
        return NULL;
    save_position();
    if (n < 32)
        type = 0;
    else if (n < 64)
        type = 1;
    else if (n < 128)
        type = 2;
    else if (n < 256)
        type = 3;
    else
        type = 4;
    rand_type = type;
    rand_deg = degrees[type];
    rand_sep = seps[type];
    state = (uint32_t *)(void *)arg + 1;
    srandom(seed);
    return old;
}

/* Continue the sequence of the state at arg (from initstate). Return the
 * old state, or NULL if arg is not a valid state. */
char *
setstate(char *arg)
{
    uint32_t *s = (uint32_t *)(void *)arg;
    char *old = (char *)(state - 1);
    int type = (int)(s[0] % MAX_TYPES);
    int r = (int)(s[0] / MAX_TYPES);

    if (type >= MAX_TYPES || (type > 0 && r >= degrees[type]))
        return NULL;
    save_position();
    rand_type = type;
    rand_deg = degrees[type];
    rand_sep = seps[type];
    state = s + 1;
    if (type > 0) {
        rear = r;
        front = (r + rand_sep) % rand_deg;
    }
    seeded = 1;
    return old;
}
