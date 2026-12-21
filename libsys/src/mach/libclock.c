/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/*
 * The thread support of picolibc on NeXTSTEP: its locks (the
 * __retarget_lock functions) and the errno of each thread. picolibc is
 * built with -Dsingle-thread=false and -Derrno-function=__nx_errno.
 * build-sysroot.sh removes picolibc's own lock functions, which do
 * nothing, from libc.a.
 */
#include <mach/cthreads.h>
#include <stdlib.h>
#include <sys/lock.h>

/* A lock of picolibc: a lock word, the owner and the lock count. Each
 * lock can be locked again by its owner (as a recursive lock). */
struct __lock {
    spin_lock_t word;
    cthread_t owner;
    unsigned count;
};

/* The static lock of picolibc (malloc, stdio, atexit and the
 * environment). */
struct __lock __lock___libc_recursive_mutex;

/* Make a new free lock in *lock. Without memory, *lock is null and the
 * lock functions do nothing. */
void
__retarget_lock_init(_LOCK_T *lock)
{
    *lock = calloc(1, sizeof(struct __lock));
}

/* Make a new free recursive lock in *lock. */
void
__retarget_lock_init_recursive(_LOCK_T *lock)
{
    __retarget_lock_init(lock);
}

/* Release the lock. */
void
__retarget_lock_close(_LOCK_T lock)
{
    free(lock);
}

/* Release the recursive lock. */
void
__retarget_lock_close_recursive(_LOCK_T lock)
{
    __retarget_lock_close(lock);
}

/* Get the lock. The owner can get it again. */
void
__retarget_lock_acquire(_LOCK_T lock)
{
    cthread_t self;

    if (!lock)
        return;
    self = cthread_self();
    if (lock->word && lock->owner == self) {
        lock->count++;
        return;
    }
    spin_lock(&lock->word);
    lock->owner = self;
    lock->count = 1;
}

/* Get the recursive lock. */
void
__retarget_lock_acquire_recursive(_LOCK_T lock)
{
    __retarget_lock_acquire(lock);
}

/* Release the lock one time. */
void
__retarget_lock_release(_LOCK_T lock)
{
    if (!lock || --lock->count > 0)
        return;
    lock->owner = NULL;
    spin_unlock(&lock->word);
}

/* Release the recursive lock one time. */
void
__retarget_lock_release_recursive(_LOCK_T lock)
{
    __retarget_lock_release(lock);
}

/* Return the address of the errno of this thread: the err field of its
 * C thread record. */
int *
__nx_errno(void)
{
    return &cthread_self()->err;
}
