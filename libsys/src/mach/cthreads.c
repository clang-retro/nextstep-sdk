/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/*
 * C threads on Mach threads. Each new thread gets a stack that is aligned
 * to its size, so ur_cthread_self can find the thread from the stack
 * pointer. A thread that waits for a lock or a condition gives the
 * processor to the other threads with swtch_pri.
 */
#include <errno.h>
#include <mach/cthreads.h>
#include <stdlib.h>
#include <string.h>

/* The size of the stack of each new thread. It must be a power of 2. */
#define STACK_SIZE (128 * 1024)

#define CTHREAD_DONE 1
#define CTHREAD_DETACHED 2

/* One thread that waits on a condition. The item is on the stack of the
 * thread. */
struct cthread_queue_item {
    struct cthread_queue_item *next;
    volatile int woken;
};

vm_offset_t cthread_stack_mask = ~(vm_offset_t)(STACK_SIZE - 1);

static struct cthread first_thread = {.name = "main"};
static cthread_t threads = &first_thread;
/* The records of released threads. ur_cthread_self walks the list of
 * threads without the lock, so a record is never freed, and its next
 * field always points into the list. */
static cthread_t free_records;
static spin_lock_t threads_lock;
static int nthreads = 1;
static int max_threads;

/* Get the lock word p. Give the processor to other threads while it is
 * set. */
void
spin_lock(spin_lock_t *p)
{
    while (!__nx_spin_try_lock(p))
        (void)swtch_pri(0);
}

/* Get the lock of mutex m if it is free. Return 1 if this thread now has
 * the lock, else 0. */
int
mutex_try_lock(mutex_t m)
{
    return __nx_spin_try_lock(&m->lock);
}

/* Wait until the lock of mutex m is free, then get it. */
void
mutex_wait_lock(mutex_t m)
{
    spin_lock(&m->lock);
}

/* Prepare the C threads. The first thread is the thread that runs main.
 * Return 0. */
vm_offset_t
cthread_init(void)
{
    if (first_thread.id == THREAD_NULL)
        first_thread.id = thread_self();
    return 0;
}

/* Return the C thread that runs this code. */
ur_cthread_t
ur_cthread_self(void)
{
    vm_offset_t base = cthread_sp() & cthread_stack_mask;
    cthread_t t;

    for (t = threads; t; t = t->next)
        if (t->stack_base == base)
            return t;
    return &first_thread;
}

/* Give the record t of a thread back for reuse. */
static void
drop_record(cthread_t t)
{
    spin_lock(&threads_lock);
    t->free_next = free_records;
    free_records = t;
    spin_unlock(&threads_lock);
}

/* Release the stack and the record of the finished thread t. The thread
 * is not in the list. A finished thread can still run on its stack, from
 * the point where it sets CTHREAD_DONE to its thread_terminate call. Thus
 * stop it here before its stack is released. The record goes to the
 * records for reuse. */
static void
release(cthread_t t)
{
    (void)thread_terminate(t->id);
    (void)vm_deallocate(task_self_, t->stack_base, t->stack_size);
    drop_record(t);
}

/* Get a record for a new thread: a released record, or a new one. Do not
 * change the next field of a released record: a thread in
 * ur_cthread_self can still read it. Return NULL if there is no memory. */
static cthread_t
new_record(void)
{
    cthread_t t;

    spin_lock(&threads_lock);
    t = free_records;
    if (t)
        free_records = t->free_next;
    spin_unlock(&threads_lock);
    if (t == NULL)
        return calloc(1, sizeof(*t));
    t->id = THREAD_NULL;
    t->result = 0;
    t->name = 0;
    t->data = 0;
    t->err = 0;
    t->state = 0;
    t->reply = PORT_NULL;
    t->free_next = NULL;
    return t;
}


/* Remove thread t from the list. The caller holds threads_lock. */
static void
unlink_thread(cthread_t t)
{
    cthread_t *pp;

    for (pp = &threads; *pp; pp = &(*pp)->next)
        if (*pp == t) {
            *pp = t->next;
            break;
        }
}

/* Remove the finished thread t from the list and release its stack and
 * its record. */
static void
reap(cthread_t t)
{
    spin_lock(&threads_lock);
    unlink_thread(t);
    spin_unlock(&threads_lock);
    release(t);
}

/* Release the detached threads that have finished. A detached thread
 * cannot release its own stack, so the next cthread_fork does it. */
static void
reap_detached(void)
{
    cthread_t *pp, done = NULL, t;

    spin_lock(&threads_lock);
    for (pp = &threads; *pp;) {
        t = *pp;
        if ((t->state & (CTHREAD_DONE | CTHREAD_DETACHED)) ==
            (CTHREAD_DONE | CTHREAD_DETACHED)) {
            *pp = t->next;
            t->free_next = done;
            done = t;
        } else
            pp = &t->next;
    }
    spin_unlock(&threads_lock);
    while ((t = done) != NULL) {
        done = t->free_next;
        release(t);
    }
}

/* The first function of each new thread: run the function of the thread
 * and give its result to cthread_exit. */
static void
cthread_body(cthread_t t)
{
    cthread_exit(t->func(t->arg));
}

/* Allocate a stack of STACK_SIZE bytes that is aligned to its size.
 * Return its address, or 0. */
static vm_address_t
alloc_stack(void)
{
    vm_address_t a = 0, base;

    if (vm_allocate(task_self_, &a, 2 * STACK_SIZE, TRUE) != KERN_SUCCESS)
        return 0;
    base = (a + STACK_SIZE - 1) & cthread_stack_mask;
    if (base > a)
        (void)vm_deallocate(task_self_, a, base - a);
    if (base + STACK_SIZE < a + 2 * STACK_SIZE)
        (void)vm_deallocate(task_self_, base + STACK_SIZE, a + STACK_SIZE - base);
    return base;
}

/* Set the registers of the new thread t: the program counter at
 * cthread_body and the stack pointer below the argument t. */
static kern_return_t
set_start_state(cthread_t t)
{
    unsigned int *sp = (unsigned int *)(t->stack_base + t->stack_size - 16);

    sp[0] = 0;               /* the return address: cthread_body does not return */
    sp[1] = (unsigned int)t; /* the argument of cthread_body */
#if defined(__m68k__)
    struct m68k_thread_state_regs st;

    memset(&st, 0, sizeof(st));
    st.areg[7] = (int)sp;
    st.pc = (int)cthread_body;
    return thread_set_state(t->id, M68K_THREAD_STATE_REGS, (thread_state_t)&st,
                            M68K_THREAD_STATE_REGS_COUNT);
#else
    i386_thread_state_t st;
    unsigned int count = i386_THREAD_STATE_COUNT;

    /* Copy the segment registers and the flags of this thread. */
    if (thread_get_state(thread_self(), i386_THREAD_STATE, (thread_state_t)&st, &count) !=
        KERN_SUCCESS) {
        memset(&st, 0, sizeof(st));
        st.cs = USER_CODE_SELECTOR;
        st.ss = st.ds = st.es = st.fs = st.gs = USER_DATA_SELECTOR;
        st.eflags = 0x202;
    }
    st.eax = st.ebx = st.ecx = st.edx = st.esi = st.edi = st.ebp = 0;
    st.esp = (unsigned int)sp;
    st.eip = (unsigned int)cthread_body;
    return thread_set_state(t->id, i386_THREAD_STATE, (thread_state_t)&st, i386_THREAD_STATE_COUNT);
#endif
}

/* Start a new thread that calls func(arg). Return the thread, or
 * NO_CTHREAD if the thread limit is reached or the kernel refuses. */
cthread_t
cthread_fork(cthread_fn_t func, any_t arg)
{
    cthread_t t;

    cthread_init();
    reap_detached();
    if (max_threads > 0 && nthreads >= max_threads)
        return NO_CTHREAD;
    t = new_record();
    if (t == NULL)
        return NO_CTHREAD;
    t->func = func;
    t->arg = arg;
    t->stack_size = STACK_SIZE;
    t->stack_base = alloc_stack();
    if (t->stack_base == 0) {
        drop_record(t);
        return NO_CTHREAD;
    }
    if (thread_create(task_self_, &t->id) != KERN_SUCCESS) {
        (void)vm_deallocate(task_self_, t->stack_base, t->stack_size);
        drop_record(t);
        return NO_CTHREAD;
    }
    if (set_start_state(t) != KERN_SUCCESS) {
        (void)thread_terminate(t->id);
        (void)vm_deallocate(task_self_, t->stack_base, t->stack_size);
        drop_record(t);
        return NO_CTHREAD;
    }
    spin_lock(&threads_lock);
    t->next = threads;
    threads = t;
    nthreads++;
    spin_unlock(&threads_lock);
    (void)thread_resume(t->id);
    return t;
}

/* Stop this thread with the result for cthread_join. The first thread
 * waits for the other threads, then ends the program. */
void
cthread_exit(any_t result)
{
    cthread_t t = cthread_self();

    if (t == &first_thread) {
        while (nthreads > 1)
            cthread_yield();
        exit((int)(long)result);
    }
    t->result = result;
    spin_lock(&threads_lock);
    nthreads--;
    t->state |= CTHREAD_DONE;
    spin_unlock(&threads_lock);
    /* A detached thread cannot release its own stack. Its record stays in
     * the list until the next cthread_fork (reap_detached). */
    for (;;)
        (void)thread_terminate(t->id);
}

/* Wait until thread t stops. Release it and return its result. */
any_t
cthread_join(cthread_t t)
{
    any_t r;

    while (!(t->state & CTHREAD_DONE))
        cthread_yield();
    r = t->result;
    reap(t);
    return r;
}

/* Let thread t stop without a cthread_join. Release it now if it has
 * stopped. */
void
cthread_detach(cthread_t t)
{
    int done;

    spin_lock(&threads_lock);
    t->state |= CTHREAD_DETACHED;
    done = t->state & CTHREAD_DONE;
    if (done)
        unlink_thread(t);
    spin_unlock(&threads_lock);
    if (done)
        release(t);
}

/* Give the processor to another thread. */
void
cthread_yield(void)
{
    (void)swtch_pri(0);
}

/* Stop the kernel calls that thread t waits in. */
kern_return_t
cthread_abort(cthread_t t)
{
    return thread_abort(t->id);
}

/* Return the name of thread t. */
const char *
cthread_name(cthread_t t)
{
    return t->name != NULL ? t->name : "?";
}

/* Set the name of thread t. */
void
cthread_set_name(cthread_t t, const char *name)
{
    t->name = name;
}

/* Return the number of threads that have not stopped. */
int
cthread_count(void)
{
    return nthreads;
}

/* Return the largest number of threads (0 is no limit). */
int
cthread_limit(void)
{
    return max_threads;
}

/* Set the largest number of threads (0 is no limit). */
void
cthread_set_limit(int n)
{
    max_threads = n;
}

/* Set the priority of thread t. */
kern_return_t
cthread_priority(cthread_t t, int priority, boolean_t set_max)
{
    return thread_priority(t->id, priority, set_max);
}

/* Set the largest priority of thread t in the processor set pset. */
kern_return_t
cthread_max_priority(cthread_t t, processor_set_t pset, int max_priority)
{
    return thread_max_priority(t->id, pset, max_priority);
}

/* Return the error number of this thread. */
int
cthread_errno(void)
{
    return cthread_self()->err;
}

/* Set the error number of this thread and errno. */
void
cthread_set_errno_self(int e)
{
    cthread_self()->err = e;
    errno = e;
}

/* Wait on condition c. Release mutex m while the thread waits and get it
 * again before the return. */
void
condition_wait(condition_t c, mutex_t m)
{
    struct cthread_queue_item w = {0, 0};

    spin_lock(&c->lock);
    if (c->queue.tail)
        c->queue.tail->next = &w;
    else
        c->queue.head = &w;
    c->queue.tail = &w;
    spin_unlock(&c->lock);
    mutex_unlock(m);
    while (!w.woken)
        cthread_yield();
    mutex_lock(m);
}

/* Wake the first thread that waits on condition c. */
void
cond_signal(condition_t c)
{
    struct cthread_queue_item *w;

    spin_lock(&c->lock);
    w = c->queue.head;
    if (w) {
        c->queue.head = w->next;
        if (c->queue.head == NULL)
            c->queue.tail = NULL;
    }
    spin_unlock(&c->lock);
    if (w)
        w->woken = 1;
}

/* Wake all the threads that wait on condition c. */
void
cond_broadcast(condition_t c)
{
    struct cthread_queue_item *w, *next;

    spin_lock(&c->lock);
    w = c->queue.head;
    c->queue.head = c->queue.tail = NULL;
    spin_unlock(&c->lock);
    for (; w; w = next) {
        next = w->next;
        w->woken = 1;
    }
}
