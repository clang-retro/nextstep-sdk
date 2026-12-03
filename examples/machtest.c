/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/*
 * Checks the Mach part of libsys: the traps, the kernel calls (MIG
 * messages), mach_init, the error messages and the C threads. Prints one line per
 * failure and a summary.
 */
#include <mach/cthreads.h>
#include <mach/exc_server.h>
#include <mach/mach.h>
#include <mach/mach_exception.h>
#include <servers/bootstrap.h>
#include <servers/netname.h>
#include <stdio.h>
#include <string.h>

static int failures, checks;
#define CHECK(c)                                                                                   \
    do {                                                                                           \
        ++checks;                                                                                  \
        if (!(c)) {                                                                                \
            ++failures;                                                                            \
            printf("FAIL line %d: %s\n", __LINE__, #c);                                            \
        }                                                                                          \
    } while (0)

/* Checks the traps and the values that mach_init sets. */
static void
test_traps(void)
{
    CHECK(task_self_ != PORT_NULL);
    CHECK(task_self() == task_self_);
    CHECK(thread_self() != PORT_NULL);
    CHECK(host_self() != PORT_NULL);
    CHECK(mig_get_reply_port() != PORT_NULL);
    CHECK(vm_page_size == 4096 || vm_page_size == 8192);
    CHECK(round_page(1) == vm_page_size);
    CHECK(trunc_page(vm_page_size + 1) == vm_page_size);
    CHECK(bootstrap_port != PORT_NULL);
    CHECK(swtch_pri(0) == 0 || swtch_pri(0) == 1);
}

/* Checks the virtual memory calls. */
static void
test_vm(void)
{
    vm_address_t a = 0, b = 0;
    pointer_t data = 0;
    unsigned int count = 0;
    vm_statistics_data_t st;
    char *p;

    CHECK(vm_allocate(task_self(), &a, 3 * vm_page_size, TRUE) == KERN_SUCCESS);
    CHECK(a != 0 && a % vm_page_size == 0);
    p = (char *)a;
    strcpy(p, "hello mach");
    CHECK(vm_read(task_self(), a, 11, &data, &count) == KERN_SUCCESS);
    CHECK(count == 11 && data != 0 && strcmp((char *)data, "hello mach") == 0);
    CHECK(vm_allocate(task_self(), &b, vm_page_size, TRUE) == KERN_SUCCESS);
    CHECK(vm_write(task_self(), b, (pointer_t) "written", 8) == KERN_SUCCESS);
    CHECK(strcmp((char *)b, "written") == 0);
    CHECK(vm_copy(task_self(), a, 11, b + 100) == KERN_SUCCESS);
    CHECK(strcmp((char *)b + 100, "hello mach") == 0);
    CHECK(vm_protect(task_self(), b, vm_page_size, FALSE, VM_PROT_READ) == KERN_SUCCESS);
    CHECK(vm_deallocate(task_self(), a, 3 * vm_page_size) == KERN_SUCCESS);
    CHECK(vm_deallocate(task_self(), data, count) == KERN_SUCCESS);
    CHECK(vm_deallocate(task_self(), 0x7000, 16) == KERN_INVALID_ADDRESS);
    CHECK(vm_statistics(task_self(), &st) == KERN_SUCCESS);
    CHECK(st.pagesize == (long)vm_page_size);
}

/* Checks the port, task, thread and host calls. */
static void
test_ports(void)
{
    port_name_t port = PORT_NULL;
    port_type_t type = 0;
    task_basic_info_data_t tinfo;
    host_basic_info_data_t hinfo;
    unsigned int count;
    thread_array_t threads = 0;
    kernel_version_t version;
    int pid = 0;
    static int state[4] = {1, 2, 3, 4};
    int back[8];

    CHECK(port_allocate(task_self(), &port) == KERN_SUCCESS);
    CHECK(port != PORT_NULL);
    CHECK(port_type(task_self(), port, &type) == KERN_SUCCESS);
    CHECK(type == PORT_TYPE_RECEIVE_OWN);
    CHECK(port_deallocate(task_self(), port) == KERN_SUCCESS);
    CHECK(port_type(task_self(), port, &type) == KERN_INVALID_NAME);
    CHECK(port_insert_receive(task_self(), task_self(), 500) == KERN_SUCCESS);
    CHECK(unix_pid(task_self(), &pid) == KERN_SUCCESS && pid != 0);

    count = TASK_BASIC_INFO_COUNT;
    CHECK(task_info(task_self(), TASK_BASIC_INFO, (task_info_t)&tinfo, &count) == KERN_SUCCESS);
    CHECK(count == TASK_BASIC_INFO_COUNT && tinfo.virtual_size != 0);
    count = 2;
    CHECK(task_info(task_self(), TASK_BASIC_INFO, (task_info_t)&tinfo, &count) ==
          MIG_ARRAY_TOO_LARGE);

    CHECK(task_threads(task_self(), &threads, &count) == KERN_SUCCESS);
    CHECK(count == 1 && threads && threads[0] == thread_self());

    CHECK(thread_set_state(thread_self(), 1, state, 4) == KERN_SUCCESS);
    count = 8;
    CHECK(thread_get_state(thread_self(), 1, back, &count) == KERN_SUCCESS);
    CHECK(count == 4 && back[0] == 1 && back[3] == 4);

    count = HOST_BASIC_INFO_COUNT;
    CHECK(host_info(host_self(), HOST_BASIC_INFO, (host_info_t)&hinfo, &count) == KERN_SUCCESS);
#ifdef __m68k__
    CHECK(hinfo.cpu_type == CPU_TYPE_MC680x0);
#else
    CHECK(hinfo.cpu_type == CPU_TYPE_I386);
#endif
    CHECK(host_kernel_version(host_self(), version) == KERN_SUCCESS);
    CHECK(strncmp(version, "nextstep-run", 12) == 0);
    CHECK(processor_set_max_priority(1, 10, TRUE) == KERN_SUCCESS);
    CHECK(task_suspend(task_self()) == MIG_BAD_ID);
}

/* Checks the error messages. */
static void
test_errors(void)
{
    char *cpu, *sub;

    CHECK(strcmp(mach_error_string(KERN_SUCCESS), "success") == 0);
    CHECK(strcmp(mach_error_string(KERN_INVALID_ADDRESS), "invalid address") == 0);
    CHECK(strcmp(mach_error_string(RCV_TIMED_OUT), "receive: timed out") == 0);
    CHECK(strcmp(mach_error_string(MIG_ARRAY_TOO_LARGE), "MIG: array too large") == 0);
    CHECK(strcmp(mach_errormsg(-9999), "unknown error code") == 0);
    CHECK(strcmp(mach_exception_string(EXC_BAD_ACCESS), "bad access") == 0);
    slot_name(CPU_TYPE_MC680x0, 2, &cpu, &sub);
    CHECK(strcmp(cpu, "MC680x0") == 0 && strcmp(sub, "MC68040") == 0);
}

static struct mutex lock = MUTEX_INITIALIZER;
static struct condition ready = CONDITION_INITIALIZER;
static volatile int counter, started;

/* The body of a test thread: count to 1000 under the mutex, with a yield
 * in each step, then wait until main says go. Return arg + 1. */
static any_t
worker(any_t arg)
{
    int i;

    for (i = 0; i < 1000; i++) {
        mutex_lock(&lock);
        counter++;
        mutex_unlock(&lock);
        if (i % 100 == 0)
            cthread_yield();
    }
    mutex_lock(&lock);
    started++;
    condition_wait(&ready, &lock);
    mutex_unlock(&lock);
    return (any_t)((long)arg + 1);
}

/* Checks the C threads: fork, mutex, condition, join, names and data. */
static void
test_cthreads(void)
{
    cthread_t t[3];
    long sum = 0;
    int i;

    cthread_init();
    CHECK(cthread_self() != NO_CTHREAD);
    CHECK(strcmp(cthread_name(cthread_self()), "main") == 0);
    CHECK(cthread_count() == 1);
    for (i = 0; i < 3; i++) {
        t[i] = cthread_fork(worker, (any_t)(long)(10 * i));
        CHECK(t[i] != NO_CTHREAD);
    }
    CHECK(cthread_count() == 4);
    cthread_set_name(t[0], "worker0");
    CHECK(strcmp(cthread_name(t[0]), "worker0") == 0);
    cthread_set_data(t[1], &sum);
    CHECK(cthread_data(t[1]) == &sum);
    while (started < 3)
        cthread_yield();
    CHECK(counter == 3000);
    mutex_lock(&lock);
    condition_broadcast(&ready);
    mutex_unlock(&lock);
    for (i = 0; i < 3; i++)
        sum += (long)cthread_join(t[i]);
    CHECK(sum == 1 + 11 + 21);
    CHECK(cthread_count() == 1);
    CHECK(mutex_try_lock(&lock) == 1);
    CHECK(mutex_try_lock(&lock) == 0);
    mutex_unlock(&lock);
    cthread_set_errno_self(5);
    CHECK(cthread_errno() == 5);
}

static int caught_exception, caught_code;

/* Receives the exception from exc_server: replaces the default of the
 * library. Returns KERN_SUCCESS. */
kern_return_t
catch_exception_raise(port_t exception_port, port_t thread, port_t task, int exception, int code,
                      int subcode)
{
    (void)exception_port;
    (void)thread;
    (void)task;
    (void)subcode;
    caught_exception = exception;
    caught_code = code;
    return KERN_SUCCESS;
}

/* Checks exc_server with an exception message made here. */
static void
test_exc_server(void)
{
    static const msg_type_t port_type = {MSG_TYPE_PORT, 32, 1, 1, 0, 0, 0};
    static const msg_type_t int_type = {MSG_TYPE_INTEGER_32, 32, 1, 1, 0, 0, 0};
    struct {
        msg_header_t head;
        msg_type_t t1;
        port_t thread;
        msg_type_t t2;
        port_t task;
        msg_type_t t3;
        int exception;
        msg_type_t t4;
        int code;
        msg_type_t t5;
        int subcode;
    } in;
    death_pill_t out;

    memset(&in, 0, sizeof(in));
    in.head.msg_size = sizeof(in);
    in.head.msg_type = MSG_TYPE_RPC;
    in.head.msg_local_port = 77;
    in.head.msg_remote_port = 78;
    in.head.msg_id = 2400;
    in.t1 = in.t2 = port_type;
    in.t3 = in.t4 = in.t5 = int_type;
    in.thread = thread_self();
    in.task = task_self();
    in.exception = EXC_BAD_ACCESS;
    in.code = 42;
    CHECK(exc_server(&in.head, &out.Head));
    CHECK(caught_exception == EXC_BAD_ACCESS && caught_code == 42);
    CHECK(out.Head.msg_id == 2500 && out.Head.msg_remote_port == 77);
    CHECK(out.RetCode == KERN_SUCCESS);
    in.head.msg_id = 2401;
    CHECK(!exc_server(&in.head, &out.Head));
    CHECK(out.RetCode == MIG_BAD_ID);
}

/* Tests the client calls of the bootstrap server and of the network name
 * service. nextstep-run.py has a small server for both. */
static void
test_servers(void)
{
    port_t p, q, sub;
    port_array_t ports;
    unsigned int n, n2, n3;
    boolean_t b;
    name_t names[2];
    name_array_t info, servers;
    bool_array_t active;
    netname_name_t version;

    CHECK(bootstrap_look_up(bootstrap_port, "nx.test", &p) == BOOTSTRAP_UNKNOWN_SERVICE);
    CHECK(bootstrap_create_service(bootstrap_port, "nx.test", &p) == KERN_SUCCESS);
    CHECK(p != PORT_NULL);
    CHECK(bootstrap_create_service(bootstrap_port, "nx.test", &q) == BOOTSTRAP_NAME_IN_USE);
    CHECK(bootstrap_status(bootstrap_port, "nx.test", &b) == KERN_SUCCESS && !b);
    CHECK(bootstrap_check_in(bootstrap_port, "nx.test", &q) == KERN_SUCCESS && q == p);
    CHECK(bootstrap_check_in(bootstrap_port, "nx.test", &q) == BOOTSTRAP_SERVICE_ACTIVE);
    CHECK(bootstrap_status(bootstrap_port, "nx.test", &b) == KERN_SUCCESS && b);
    CHECK(port_allocate(task_self(), &q) == KERN_SUCCESS);
    CHECK(bootstrap_register(bootstrap_port, "nx.other", q) == KERN_SUCCESS);
    CHECK(bootstrap_look_up(bootstrap_port, "nx.other", &p) == KERN_SUCCESS && p == q);
    strcpy(names[0], "nx.other");
    strcpy(names[1], "nx.none");
    CHECK(bootstrap_look_up_array(bootstrap_port, names, 2, &ports, &n, &b) == KERN_SUCCESS);
    CHECK(n == 2 && ports[0] == q && ports[1] == PORT_NULL && !b);
    CHECK(bootstrap_info(bootstrap_port, &info, &n, &servers, &n2, &active, &n3) == KERN_SUCCESS);
    CHECK(n == 2 && n2 == 2 && n3 == 2 && strcmp(info[1], "nx.other") == 0 && active[1]);
    CHECK(bootstrap_subset(bootstrap_port, task_self(), &sub) == KERN_SUCCESS);
    CHECK(sub != PORT_NULL);
    CHECK(bootstrap_get_unpriv_port(bootstrap_port, &sub) == KERN_SUCCESS && sub != PORT_NULL);

    CHECK(netname_look_up(name_server_port, "", "nx.port", &p) == NETNAME_NOT_CHECKED_IN);
    CHECK(netname_check_in(name_server_port, "nx.port", q, q) == KERN_SUCCESS);
    CHECK(netname_look_up(name_server_port, "", "nx.port", &p) == KERN_SUCCESS && p == q);
    CHECK(netname_look_up(name_server_port, "far", "nx.port", &p) == NETNAME_HOST_NOT_FOUND);
    CHECK(netname_check_out(name_server_port, "nx.port", PORT_NULL) == NETNAME_NOT_YOURS);
    CHECK(netname_check_out(name_server_port, "nx.port", q) == KERN_SUCCESS);
    CHECK(netname_version(name_server_port, version) == KERN_SUCCESS);
    CHECK(strcmp(version, "nextstep-run") == 0);
}

/* Runs the checks and prints the summary. */
int
main(void)
{
    test_traps();
    test_vm();
    test_ports();
    test_errors();
    test_cthreads();
    test_exc_server();
    test_servers();
    printf("machtest: %d of %d checks passed\n", checks - failures, checks);
    return failures != 0;
}
