/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/* C threads: threads, mutexes and conditions on Mach threads (NeXTSTEP
 * SDK). */
#ifndef _MACH_CTHREADS_H_
#define _MACH_CTHREADS_H_

#include <mach/mach.h>
#include <stdlib.h>

typedef void *any_t;
typedef any_t (*cthread_fn_t)(any_t arg);

/* A lock word. 0 is unlocked. */
typedef volatile int spin_lock_t;
#define SPIN_LOCK_INITIALIZER 0

/* A queue of waiting threads. */
struct cthread_queue {
    struct cthread_queue_item *head, *tail;
};
#define QUEUE_INITIALIZER {0, 0}

/* One C thread. */
typedef struct cthread {
    struct cthread *next; /* in the list of all C threads */
    thread_t id;          /* the Mach thread */
    cthread_fn_t func;
    any_t arg;
    any_t result;
    const char *name;
    any_t data;
    int err;                  /* the errno of the thread */
    volatile int state;       /* CTHREAD_RUNNING, _DONE or _DETACHED bits */
    vm_address_t stack_base;  /* 0 for the first thread */
    vm_size_t stack_size;
    port_t reply;             /* the MIG reply port, or PORT_NULL */
    struct cthread *free_next; /* in the list of records for reuse */
} *cthread_t;
typedef cthread_t ur_cthread_t;

#define NO_CTHREAD ((cthread_t)0)

#ifdef __cplusplus
extern "C" {
#endif
extern vm_offset_t cthread_stack_mask;

vm_offset_t cthread_init(void);
cthread_t cthread_fork(cthread_fn_t func, any_t arg);
void cthread_detach(cthread_t t);
any_t cthread_join(cthread_t t);
void cthread_yield(void);
__attribute__((noreturn)) void cthread_exit(any_t result);
kern_return_t cthread_abort(cthread_t t);
const char *cthread_name(cthread_t t);
void cthread_set_name(cthread_t t, const char *name);
int cthread_count(void);
int cthread_limit(void);
void cthread_set_limit(int n);
kern_return_t cthread_priority(cthread_t t, int priority, boolean_t set_max);
kern_return_t cthread_max_priority(cthread_t t, processor_set_t pset, int max_priority);
int cthread_errno(void);
void cthread_set_errno_self(int e);
vm_offset_t cthread_sp(void);
ur_cthread_t ur_cthread_self(void);

void spin_lock(spin_lock_t *p);
void spin_unlock(spin_lock_t *p);
int __nx_spin_try_lock(spin_lock_t *p);
#ifdef __cplusplus
}
#endif

#define cthread_self()            ((cthread_t)ur_cthread_self())
#define cthread_thread(t)         ((t)->id)
#define cthread_set_data(t, x)    ((t)->data = (any_t)(x))
#define cthread_data(t)           ((t)->data)
#define spin_try_lock(p)          __nx_spin_try_lock(p)
#define spin_lock_init(p)         (*(p) = 0)

/* A mutex. */
typedef struct mutex {
    spin_lock_t lock;
    const char *name;
} *mutex_t;

#define MUTEX_INITIALIZER {0, 0}
#define MUTEX_NAMED_INITIALIZER(name) {0, name}

#ifdef __cplusplus
extern "C" {
#endif
int mutex_try_lock(mutex_t m);
void mutex_wait_lock(mutex_t m);
#ifdef __cplusplus
}
#endif

#define mutex_alloc()           ((mutex_t)calloc(1, sizeof(struct mutex)))
#define mutex_init(m)           ((m)->lock = 0, (m)->name = 0)
#define mutex_set_name(m, x)    ((m)->name = (x))
#define mutex_name(m)           ((m)->name != 0 ? (m)->name : "?")
#define mutex_clear(m)          mutex_init(m)
#define mutex_free(m)           free((void *)(m))
#define mutex_lock(m)                                                       \
    do {                                                                    \
        if (!mutex_try_lock(m))                                             \
            mutex_wait_lock(m);                                             \
    } while (0)
#define mutex_unlock(m)         spin_unlock(&(m)->lock)

/* A condition. */
typedef struct condition {
    spin_lock_t lock;
    struct cthread_queue queue;
    const char *name;
} *condition_t;

#define CONDITION_INITIALIZER {0, QUEUE_INITIALIZER, 0}
#define CONDITION_NAMED_INITIALIZER(name) {0, QUEUE_INITIALIZER, name}

#ifdef __cplusplus
extern "C" {
#endif
void cond_signal(condition_t c);
void cond_broadcast(condition_t c);
void condition_wait(condition_t c, mutex_t m);
#ifdef __cplusplus
}
#endif

#define condition_alloc()        ((condition_t)calloc(1, sizeof(struct condition)))
#define condition_init(c)        ((c)->lock = 0, (c)->queue.head = 0, (c)->queue.tail = 0, (c)->name = 0)
#define condition_set_name(c, x) ((c)->name = (x))
#define condition_name(c)        ((c)->name != 0 ? (c)->name : "?")
#define condition_clear(c)       condition_init(c)
#define condition_free(c)        free((void *)(c))
#define condition_signal(c)                                                 \
    do {                                                                    \
        if ((c)->queue.head)                                                \
            cond_signal(c);                                                 \
    } while (0)
#define condition_broadcast(c)                                              \
    do {                                                                    \
        if ((c)->queue.head)                                                \
            cond_broadcast(c);                                              \
    } while (0)

#endif /* _MACH_CTHREADS_H_ */
