/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/*
 * POSIX threads on C threads. A pthread_t is the C thread record. Mutexes
 * are lock words with an owner and a count. A thread that waits (for a
 * mutex, a condition, a read-write lock or a join) gives the processor to
 * the other threads with swtch_pri, as the C threads do.
 *
 * The thread-specific data of a thread is an array of PTHREAD_KEYS_MAX
 * values, in the data field of its C thread record.
 */
#include <errno.h>
#include <mach/cthreads.h>
#include <pthread.h>
#include <sched.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

/* The values of pthread_once_t.state. */
#define ONCE_NEW 0
#define ONCE_RUNNING 1
#define ONCE_DONE 2

/* The destructors of the keys. A key is in use if its flag is set. */
static void (*key_destructor[PTHREAD_KEYS_MAX])(void *);
static volatile char key_used[PTHREAD_KEYS_MAX];
static spin_lock_t key_lock;

/* The start routine and argument of a new thread. */
struct start {
    void *(*fn)(void *);
    void *arg;
};

/* Return 1 if the CLOCK_REALTIME time is at or after the time abs. */
static int
time_reached(const struct timespec *abs)
{
    struct timespec now;

    if (clock_gettime(CLOCK_REALTIME, &now) < 0)
        return 1;
    return now.tv_sec > abs->tv_sec ||
           (now.tv_sec == abs->tv_sec && now.tv_nsec >= abs->tv_nsec);
}

/* Return the array of thread-specific values of this thread. Make it if
 * make is set. Return null if it does not exist or calloc fails. */
static void **
specific_values(int make)
{
    cthread_t t = cthread_self();
    void **v = (void **)cthread_data(t);

    if (!v && make) {
        v = calloc(PTHREAD_KEYS_MAX, sizeof(void *));
        cthread_set_data(t, v);
    }
    return v;
}

/* Call the destructors of the thread-specific values of this thread, as
 * POSIX says for a thread that ends. Then release the values. */
static void
run_destructors(void)
{
    void **v = specific_values(0);
    int again = 1;

    if (!v)
        return;
    for (int round = 0; again && round < PTHREAD_DESTRUCTOR_ITERATIONS; round++) {
        again = 0;
        for (unsigned k = 0; k < PTHREAD_KEYS_MAX; k++) {
            void *value = v[k];
            if (value && key_used[k] && key_destructor[k]) {
                v[k] = NULL;
                key_destructor[k](value);
                again = 1;
            }
        }
    }
    cthread_set_data(cthread_self(), NULL);
    free(v);
}

/* The first function of each new thread: call the start routine, then
 * the destructors of the thread-specific values. */
static any_t
thread_start(any_t p)
{
    struct start s = *(struct start *)p;
    void *result;

    free(p);
    result = s.fn(s.arg);
    run_destructors();
    return result;
}

/* Set the default attributes in *a. */
int
pthread_attr_init(pthread_attr_t *a)
{
    a->detachstate = PTHREAD_CREATE_JOINABLE;
    a->stacksize = PTHREAD_STACK_MIN;
    return 0;
}

/* Release the attributes a. Nothing is allocated. */
int
pthread_attr_destroy(pthread_attr_t *a)
{
    (void)a;
    return 0;
}

/* Set the detach state of the attributes a. */
int
pthread_attr_setdetachstate(pthread_attr_t *a, int state)
{
    if (state != PTHREAD_CREATE_JOINABLE && state != PTHREAD_CREATE_DETACHED)
        return EINVAL;
    a->detachstate = state;
    return 0;
}

/* Get the detach state of the attributes a. */
int
pthread_attr_getdetachstate(const pthread_attr_t *a, int *state)
{
    *state = a->detachstate;
    return 0;
}

/* Set the stack size of the attributes a. The C threads always use
 * stacks of PTHREAD_STACK_MIN bytes, so a larger size gives EINVAL. */
int
pthread_attr_setstacksize(pthread_attr_t *a, size_t size)
{
    if (size > PTHREAD_STACK_MIN)
        return EINVAL;
    a->stacksize = size;
    return 0;
}

/* Get the stack size of the attributes a. */
int
pthread_attr_getstacksize(const pthread_attr_t *a, size_t *size)
{
    *size = a->stacksize;
    return 0;
}

/* Start a new thread that calls fn(arg). Put the thread in *t. */
int
pthread_create(pthread_t *restrict t, const pthread_attr_t *restrict a,
               void *(*fn)(void *), void *restrict arg)
{
    struct start *s = malloc(sizeof *s);
    cthread_t c;

    if (!s)
        return EAGAIN;
    s->fn = fn;
    s->arg = arg;
    c = cthread_fork(thread_start, s);
    if (c == NO_CTHREAD) {
        free(s);
        return EAGAIN;
    }
    if (a && a->detachstate == PTHREAD_CREATE_DETACHED)
        cthread_detach(c);
    *t = c;
    return 0;
}

/* Wait until thread t stops. Put its result in *result. */
int
pthread_join(pthread_t t, void **result)
{
    void *r;

    if (t == pthread_self())
        return EDEADLK;
    r = cthread_join(t);
    if (result)
        *result = r;
    return 0;
}

/* Let thread t stop without a join. */
int
pthread_detach(pthread_t t)
{
    cthread_detach(t);
    return 0;
}

/* Stop this thread with the result for pthread_join. In the first
 * thread, wait for the other threads, then end the program with status
 * 0. */
void
pthread_exit(void *result)
{
    run_destructors();
    /* The first thread has no stack of its own in the C threads. */
    if (cthread_self()->stack_base == 0)
        cthread_exit(0);
    cthread_exit(result);
}

/* Return this thread. */
pthread_t
pthread_self(void)
{
    return cthread_self();
}

/* Return nonzero if a and b are the same thread. */
int
pthread_equal(pthread_t a, pthread_t b)
{
    return a == b;
}

/* Give the processor to another thread. */
int
sched_yield(void)
{
    cthread_yield();
    return 0;
}

/* Set the default mutex attributes in *a. */
int
pthread_mutexattr_init(pthread_mutexattr_t *a)
{
    a->type = PTHREAD_MUTEX_DEFAULT;
    return 0;
}

/* Release the mutex attributes a. Nothing is allocated. */
int
pthread_mutexattr_destroy(pthread_mutexattr_t *a)
{
    (void)a;
    return 0;
}

/* Set the kind of mutex in the attributes a. */
int
pthread_mutexattr_settype(pthread_mutexattr_t *a, int type)
{
    if (type < PTHREAD_MUTEX_NORMAL || type > PTHREAD_MUTEX_RECURSIVE)
        return EINVAL;
    a->type = type;
    return 0;
}

/* Get the kind of mutex in the attributes a. */
int
pthread_mutexattr_gettype(const pthread_mutexattr_t *restrict a, int *restrict type)
{
    *type = a->type;
    return 0;
}

/* Make the mutex m free, of the kind in a (or the default kind). */
int
pthread_mutex_init(pthread_mutex_t *restrict m, const pthread_mutexattr_t *restrict a)
{
    m->lock = 0;
    m->type = a ? a->type : PTHREAD_MUTEX_DEFAULT;
    m->owner = NULL;
    m->count = 0;
    return 0;
}

/* Release the mutex m. It must be free. */
int
pthread_mutex_destroy(pthread_mutex_t *m)
{
    return m->lock ? EBUSY : 0;
}

/* Get the mutex m if this thread can have it now. Return 0, EBUSY, or
 * EDEADLK for an error-check mutex that this thread has. */
int
pthread_mutex_trylock(pthread_mutex_t *m)
{
    pthread_t self = pthread_self();

    if (m->owner == self && m->lock) {
        if (m->type == PTHREAD_MUTEX_RECURSIVE) {
            m->count++;
            return 0;
        }
        if (m->type == PTHREAD_MUTEX_ERRORCHECK)
            return EDEADLK;
    }
    if (!spin_try_lock(&m->lock))
        return EBUSY;
    m->owner = self;
    m->count = 1;
    return 0;
}

/* Wait until the mutex m is free, then get it. */
int
pthread_mutex_lock(pthread_mutex_t *m)
{
    int r;

    while ((r = pthread_mutex_trylock(m)) == EBUSY)
        cthread_yield();
    return r;
}

/* Wait until the mutex m is free or the CLOCK_REALTIME time is abs. */
int
pthread_mutex_timedlock(pthread_mutex_t *restrict m, const struct timespec *restrict abs)
{
    int r;

    while ((r = pthread_mutex_trylock(m)) == EBUSY) {
        if (time_reached(abs))
            return ETIMEDOUT;
        cthread_yield();
    }
    return r;
}

/* Release the mutex m. A recursive mutex is free when each lock has its
 * unlock. */
int
pthread_mutex_unlock(pthread_mutex_t *m)
{
    if (m->type != PTHREAD_MUTEX_NORMAL && (m->owner != pthread_self() || !m->lock))
        return EPERM;
    if (m->type == PTHREAD_MUTEX_RECURSIVE && --m->count > 0)
        return 0;
    m->owner = NULL;
    m->count = 0;
    spin_unlock(&m->lock);
    return 0;
}

/* Set the default condition attributes in *a. */
int
pthread_condattr_init(pthread_condattr_t *a)
{
    a->clock = CLOCK_REALTIME;
    return 0;
}

/* Release the condition attributes a. Nothing is allocated. */
int
pthread_condattr_destroy(pthread_condattr_t *a)
{
    (void)a;
    return 0;
}

/* Set the clock of the timed waits. Only CLOCK_REALTIME is available. */
int
pthread_condattr_setclock(pthread_condattr_t *a, clockid_t clock)
{
    if (clock != CLOCK_REALTIME)
        return EINVAL;
    a->clock = clock;
    return 0;
}

/* Get the clock of the timed waits. */
int
pthread_condattr_getclock(const pthread_condattr_t *restrict a, clockid_t *restrict clock)
{
    *clock = a->clock;
    return 0;
}

/* Make the condition c with no waiters. */
int
pthread_cond_init(pthread_cond_t *restrict c, const pthread_condattr_t *restrict a)
{
    (void)a;
    c->seq = 0;
    return 0;
}

/* Release the condition c. Nothing is allocated. */
int
pthread_cond_destroy(pthread_cond_t *c)
{
    (void)c;
    return 0;
}

/* Release the mutex m, wait for a signal on c (or until the CLOCK_REALTIME
 * time *abs if abs is not null), then get m again. */
static int
cond_wait(pthread_cond_t *c, pthread_mutex_t *m, const struct timespec *abs)
{
    unsigned seq = c->seq;
    unsigned count = m->count;
    int r = 0;

    /* A recursive mutex is released fully and then locked again with its
     * count. */
    m->count = 1;
    if (pthread_mutex_unlock(m) != 0) {
        m->count = count;
        return EPERM;
    }
    while (c->seq == seq) {
        if (abs && time_reached(abs)) {
            r = ETIMEDOUT;
            break;
        }
        cthread_yield();
    }
    pthread_mutex_lock(m);
    m->count = count;
    return r;
}

/* Wait for a signal on c. m must be locked by this thread. */
int
pthread_cond_wait(pthread_cond_t *restrict c, pthread_mutex_t *restrict m)
{
    return cond_wait(c, m, NULL);
}

/* Wait for a signal on c until the CLOCK_REALTIME time abs. */
int
pthread_cond_timedwait(pthread_cond_t *restrict c, pthread_mutex_t *restrict m,
                       const struct timespec *restrict abs)
{
    return cond_wait(c, m, abs);
}

/* Wake the threads that wait on c. POSIX lets a signal wake more than
 * one thread, so a signal is a broadcast. */
int
pthread_cond_signal(pthread_cond_t *c)
{
    c->seq++;
    return 0;
}

/* Wake all the threads that wait on c. */
int
pthread_cond_broadcast(pthread_cond_t *c)
{
    c->seq++;
    return 0;
}

/* Make the read-write lock l free. */
int
pthread_rwlock_init(pthread_rwlock_t *restrict l, const pthread_rwlockattr_t *restrict a)
{
    (void)a;
    pthread_mutex_init(&l->m, NULL);
    l->readers = 0;
    l->writer = 0;
    return 0;
}

/* Release the read-write lock l. It must be free. */
int
pthread_rwlock_destroy(pthread_rwlock_t *l)
{
    return l->readers || l->writer ? EBUSY : 0;
}

/* Get l for reading if no thread writes. */
int
pthread_rwlock_tryrdlock(pthread_rwlock_t *l)
{
    int r = EBUSY;

    pthread_mutex_lock(&l->m);
    if (!l->writer) {
        l->readers++;
        r = 0;
    }
    pthread_mutex_unlock(&l->m);
    return r;
}

/* Wait until no thread writes, then get l for reading. */
int
pthread_rwlock_rdlock(pthread_rwlock_t *l)
{
    while (pthread_rwlock_tryrdlock(l) == EBUSY)
        cthread_yield();
    return 0;
}

/* Get l for writing if no thread reads or writes. */
int
pthread_rwlock_trywrlock(pthread_rwlock_t *l)
{
    int r = EBUSY;

    pthread_mutex_lock(&l->m);
    if (!l->writer && !l->readers) {
        l->writer = 1;
        r = 0;
    }
    pthread_mutex_unlock(&l->m);
    return r;
}

/* Wait until no thread reads or writes, then get l for writing. */
int
pthread_rwlock_wrlock(pthread_rwlock_t *l)
{
    while (pthread_rwlock_trywrlock(l) == EBUSY)
        cthread_yield();
    return 0;
}

/* Release l from reading or from writing. */
int
pthread_rwlock_unlock(pthread_rwlock_t *l)
{
    int r = 0;

    pthread_mutex_lock(&l->m);
    if (l->writer)
        l->writer = 0;
    else if (l->readers)
        l->readers--;
    else
        r = EPERM;
    pthread_mutex_unlock(&l->m);
    return r;
}

/* Call fn one time for o. Other threads wait until it returns. */
int
pthread_once(pthread_once_t *o, void (*fn)(void))
{
    static spin_lock_t once_lock;

    if (o->state == ONCE_DONE)
        return 0;
    spin_lock(&once_lock);
    if (o->state == ONCE_NEW) {
        o->state = ONCE_RUNNING;
        spin_unlock(&once_lock);
        fn();
        o->state = ONCE_DONE;
        return 0;
    }
    spin_unlock(&once_lock);
    while (o->state != ONCE_DONE)
        cthread_yield();
    return 0;
}

/* Make a new key with the destructor fn (or null). */
int
pthread_key_create(pthread_key_t *key, void (*fn)(void *))
{
    spin_lock(&key_lock);
    for (unsigned k = 0; k < PTHREAD_KEYS_MAX; k++) {
        if (!key_used[k]) {
            key_used[k] = 1;
            key_destructor[k] = fn;
            spin_unlock(&key_lock);
            *key = k;
            return 0;
        }
    }
    spin_unlock(&key_lock);
    return EAGAIN;
}

/* Release the key. The values of the threads stay, and their destructor
 * is not called. */
int
pthread_key_delete(pthread_key_t key)
{
    if (key >= PTHREAD_KEYS_MAX || !key_used[key])
        return EINVAL;
    key_destructor[key] = NULL;
    key_used[key] = 0;
    return 0;
}

/* Return the value of key in this thread, or null. */
void *
pthread_getspecific(pthread_key_t key)
{
    void **v = specific_values(0);

    return v && key < PTHREAD_KEYS_MAX ? v[key] : NULL;
}

/* Set the value of key in this thread. */
int
pthread_setspecific(pthread_key_t key, const void *value)
{
    void **v;

    if (key >= PTHREAD_KEYS_MAX || !key_used[key])
        return EINVAL;
    v = specific_values(1);
    if (!v)
        return ENOMEM;
    v[key] = (void *)value;
    return 0;
}
