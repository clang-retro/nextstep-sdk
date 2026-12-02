/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/* The calls of the mach_host interface (message ids 2600 to 2629). Each
 * function sends one request to the kernel with the MIG engine (mig.h) and
 * waits for the reply. The message ids and the types of the arguments are those
 * of the Mach 2.5 interface. */
#include "mig.h"

/* host_processors: MIG request 2600. */
kern_return_t
host_processors(host_priv_t host_priv, processor_array_t *processor_list,
                unsigned int *processor_listCnt)
{
    struct nx_mig m;
    kern_return_t r;

    __nx_mig_begin(&m, host_priv, 2600);
    r = __nx_mig_call(&m);
    if (r == KERN_SUCCESS)
        r = __nx_mig_get(&m, processor_list, 0, processor_listCnt);
    return r;
}

/* host_info: MIG request 2601. */
kern_return_t
host_info(host_t host, int flavor, host_info_t host_info_out, unsigned int *host_info_outCnt)
{
    struct nx_mig m;
    kern_return_t r;

    __nx_mig_begin(&m, host, 2601);
    NX_MIG_INT(&m, flavor);
    r = __nx_mig_call(&m);
    if (r == KERN_SUCCESS)
        r = __nx_mig_get(&m, host_info_out, *host_info_outCnt, host_info_outCnt);
    return r;
}

/* processor_info: MIG request 2602. */
kern_return_t
processor_info(processor_t processor, int flavor, host_t *host, processor_info_t processor_info_out,
               unsigned int *processor_info_outCnt)
{
    struct nx_mig m;
    kern_return_t r;

    __nx_mig_begin(&m, processor, 2602);
    NX_MIG_INT(&m, flavor);
    r = __nx_mig_call(&m);
    if (r == KERN_SUCCESS)
        r = __nx_mig_get(&m, host, 1, NULL);
    if (r == KERN_SUCCESS)
        r = __nx_mig_get(&m, processor_info_out, *processor_info_outCnt, processor_info_outCnt);
    return r;
}

/* processor_start: MIG request 2603. */
kern_return_t
processor_start(processor_t processor)
{
    struct nx_mig m;
    kern_return_t r;

    __nx_mig_begin(&m, processor, 2603);
    r = __nx_mig_call(&m);
    return r;
}

/* processor_exit: MIG request 2604. */
kern_return_t
processor_exit(processor_t processor)
{
    struct nx_mig m;
    kern_return_t r;

    __nx_mig_begin(&m, processor, 2604);
    r = __nx_mig_call(&m);
    return r;
}

/* processor_control: MIG request 2605. */
kern_return_t
processor_control(processor_t processor, processor_info_t processor_cmd,
                  unsigned int processor_cmdCnt)
{
    struct nx_mig m;
    kern_return_t r;

    __nx_mig_begin(&m, processor, 2605);
    if (processor_cmdCnt > 1024)
        return MIG_ARRAY_TOO_LARGE;
    __nx_mig_put_long(&m, MSG_TYPE_INTEGER_32, 32, processor_cmdCnt, processor_cmd);
    r = __nx_mig_call(&m);
    return r;
}

/* processor_set_default: MIG request 2606. */
kern_return_t
processor_set_default(host_t host, processor_set_name_t *default_set)
{
    struct nx_mig m;
    kern_return_t r;

    __nx_mig_begin(&m, host, 2606);
    r = __nx_mig_call(&m);
    if (r == KERN_SUCCESS)
        r = __nx_mig_get(&m, default_set, 1, NULL);
    return r;
}

/* processor_set_create: MIG request 2607. */
kern_return_t
processor_set_create(host_t host, processor_set_t *new_set, processor_set_name_t *new_name)
{
    struct nx_mig m;
    kern_return_t r;

    __nx_mig_begin(&m, host, 2607);
    r = __nx_mig_call(&m);
    if (r == KERN_SUCCESS)
        r = __nx_mig_get(&m, new_set, 1, NULL);
    if (r == KERN_SUCCESS)
        r = __nx_mig_get(&m, new_name, 1, NULL);
    return r;
}

/* processor_set_destroy: MIG request 2608. */
kern_return_t
processor_set_destroy(processor_set_t set)
{
    struct nx_mig m;
    kern_return_t r;

    __nx_mig_begin(&m, set, 2608);
    r = __nx_mig_call(&m);
    return r;
}

/* processor_set_info: MIG request 2609. */
kern_return_t
processor_set_info(processor_set_name_t set_name, int flavor, host_t *host,
                   processor_set_info_t info_out, unsigned int *info_outCnt)
{
    struct nx_mig m;
    kern_return_t r;

    __nx_mig_begin(&m, set_name, 2609);
    NX_MIG_INT(&m, flavor);
    r = __nx_mig_call(&m);
    if (r == KERN_SUCCESS)
        r = __nx_mig_get(&m, host, 1, NULL);
    if (r == KERN_SUCCESS)
        r = __nx_mig_get(&m, info_out, *info_outCnt, info_outCnt);
    return r;
}

/* processor_assign: MIG request 2610. */
kern_return_t
processor_assign(processor_t processor, processor_set_t new_set, boolean_t wait)
{
    struct nx_mig m;
    kern_return_t r;

    __nx_mig_begin(&m, processor, 2610);
    NX_MIG_PORT(&m, new_set);
    NX_MIG_BOOL(&m, wait);
    r = __nx_mig_call(&m);
    return r;
}

/* processor_get_assignment: MIG request 2611. */
kern_return_t
processor_get_assignment(processor_t processor, processor_set_name_t *assigned_set)
{
    struct nx_mig m;
    kern_return_t r;

    __nx_mig_begin(&m, processor, 2611);
    r = __nx_mig_call(&m);
    if (r == KERN_SUCCESS)
        r = __nx_mig_get(&m, assigned_set, 1, NULL);
    return r;
}

/* thread_assign: MIG request 2612. */
kern_return_t
thread_assign(thread_t thread, processor_set_t new_set)
{
    struct nx_mig m;
    kern_return_t r;

    __nx_mig_begin(&m, thread, 2612);
    NX_MIG_PORT(&m, new_set);
    r = __nx_mig_call(&m);
    return r;
}

/* thread_assign_default: MIG request 2613. */
kern_return_t
thread_assign_default(thread_t thread)
{
    struct nx_mig m;
    kern_return_t r;

    __nx_mig_begin(&m, thread, 2613);
    r = __nx_mig_call(&m);
    return r;
}

/* thread_get_assignment: MIG request 2614. */
kern_return_t
thread_get_assignment(thread_t thread, processor_set_name_t *assigned_set)
{
    struct nx_mig m;
    kern_return_t r;

    __nx_mig_begin(&m, thread, 2614);
    r = __nx_mig_call(&m);
    if (r == KERN_SUCCESS)
        r = __nx_mig_get(&m, assigned_set, 1, NULL);
    return r;
}

/* task_assign: MIG request 2615. */
kern_return_t
task_assign(task_t task, processor_set_t new_set, boolean_t assign_threads)
{
    struct nx_mig m;
    kern_return_t r;

    __nx_mig_begin(&m, task, 2615);
    NX_MIG_PORT(&m, new_set);
    NX_MIG_BOOL(&m, assign_threads);
    r = __nx_mig_call(&m);
    return r;
}

/* task_assign_default: MIG request 2616. */
kern_return_t
task_assign_default(task_t task, boolean_t assign_threads)
{
    struct nx_mig m;
    kern_return_t r;

    __nx_mig_begin(&m, task, 2616);
    NX_MIG_BOOL(&m, assign_threads);
    r = __nx_mig_call(&m);
    return r;
}

/* task_get_assignment: MIG request 2617. */
kern_return_t
task_get_assignment(task_t task, processor_set_name_t *assigned_set)
{
    struct nx_mig m;
    kern_return_t r;

    __nx_mig_begin(&m, task, 2617);
    r = __nx_mig_call(&m);
    if (r == KERN_SUCCESS)
        r = __nx_mig_get(&m, assigned_set, 1, NULL);
    return r;
}

/* host_kernel_version: MIG request 2618. */
kern_return_t
host_kernel_version(host_t host, kernel_version_t kernel_version)
{
    struct nx_mig m;
    kern_return_t r;

    __nx_mig_begin(&m, host, 2618);
    r = __nx_mig_call(&m);
    if (r == KERN_SUCCESS)
        r = __nx_mig_get(&m, kernel_version, 1, NULL);
    return r;
}

/* thread_priority: MIG request 2619. */
kern_return_t
thread_priority(thread_t thread, int priority, boolean_t set_max)
{
    struct nx_mig m;
    kern_return_t r;

    __nx_mig_begin(&m, thread, 2619);
    NX_MIG_INT(&m, priority);
    NX_MIG_BOOL(&m, set_max);
    r = __nx_mig_call(&m);
    return r;
}

/* thread_max_priority: MIG request 2620. */
kern_return_t
thread_max_priority(thread_t thread, processor_set_t processor_set, int max_priority)
{
    struct nx_mig m;
    kern_return_t r;

    __nx_mig_begin(&m, thread, 2620);
    NX_MIG_PORT(&m, processor_set);
    NX_MIG_INT(&m, max_priority);
    r = __nx_mig_call(&m);
    return r;
}

/* task_priority: MIG request 2621. */
kern_return_t
task_priority(task_t task, int priority, boolean_t change_threads)
{
    struct nx_mig m;
    kern_return_t r;

    __nx_mig_begin(&m, task, 2621);
    NX_MIG_INT(&m, priority);
    NX_MIG_BOOL(&m, change_threads);
    r = __nx_mig_call(&m);
    return r;
}

/* processor_set_max_priority: MIG request 2622. */
kern_return_t
processor_set_max_priority(processor_set_t processor_set, int max_priority,
                           boolean_t change_threads)
{
    struct nx_mig m;
    kern_return_t r;

    __nx_mig_begin(&m, processor_set, 2622);
    NX_MIG_INT(&m, max_priority);
    NX_MIG_BOOL(&m, change_threads);
    r = __nx_mig_call(&m);
    return r;
}

/* thread_policy: MIG request 2623. */
kern_return_t
thread_policy(thread_t thread, int policy, int data)
{
    struct nx_mig m;
    kern_return_t r;

    __nx_mig_begin(&m, thread, 2623);
    NX_MIG_INT(&m, policy);
    NX_MIG_INT(&m, data);
    r = __nx_mig_call(&m);
    return r;
}

/* processor_set_policy_enable: MIG request 2624. */
kern_return_t
processor_set_policy_enable(processor_set_t processor_set, int policy)
{
    struct nx_mig m;
    kern_return_t r;

    __nx_mig_begin(&m, processor_set, 2624);
    NX_MIG_INT(&m, policy);
    r = __nx_mig_call(&m);
    return r;
}

/* processor_set_policy_disable: MIG request 2625. */
kern_return_t
processor_set_policy_disable(processor_set_t processor_set, int policy, boolean_t change_threads)
{
    struct nx_mig m;
    kern_return_t r;

    __nx_mig_begin(&m, processor_set, 2625);
    NX_MIG_INT(&m, policy);
    NX_MIG_BOOL(&m, change_threads);
    r = __nx_mig_call(&m);
    return r;
}

/* processor_set_tasks: MIG request 2626. */
kern_return_t
processor_set_tasks(processor_set_t processor_set, task_array_t *task_list,
                    unsigned int *task_listCnt)
{
    struct nx_mig m;
    kern_return_t r;

    __nx_mig_begin(&m, processor_set, 2626);
    r = __nx_mig_call(&m);
    if (r == KERN_SUCCESS)
        r = __nx_mig_get(&m, task_list, 0, task_listCnt);
    return r;
}

/* processor_set_threads: MIG request 2627. */
kern_return_t
processor_set_threads(processor_set_t processor_set, thread_array_t *thread_list,
                      unsigned int *thread_listCnt)
{
    struct nx_mig m;
    kern_return_t r;

    __nx_mig_begin(&m, processor_set, 2627);
    r = __nx_mig_call(&m);
    if (r == KERN_SUCCESS)
        r = __nx_mig_get(&m, thread_list, 0, thread_listCnt);
    return r;
}

/* host_processor_sets: MIG request 2628. */
kern_return_t
host_processor_sets(host_t host, processor_set_name_array_t *processor_sets,
                    unsigned int *processor_setsCnt)
{
    struct nx_mig m;
    kern_return_t r;

    __nx_mig_begin(&m, host, 2628);
    r = __nx_mig_call(&m);
    if (r == KERN_SUCCESS)
        r = __nx_mig_get(&m, processor_sets, 0, processor_setsCnt);
    return r;
}

/* host_processor_set_priv: MIG request 2629. */
kern_return_t
host_processor_set_priv(host_priv_t host_priv, processor_set_name_t set_name, processor_set_t *set)
{
    struct nx_mig m;
    kern_return_t r;

    __nx_mig_begin(&m, host_priv, 2629);
    NX_MIG_PORT(&m, set_name);
    r = __nx_mig_call(&m);
    if (r == KERN_SUCCESS)
        r = __nx_mig_get(&m, set, 1, NULL);
    return r;
}
