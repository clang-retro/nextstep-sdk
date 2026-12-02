/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/* mach_init: the port of the task, the bootstrap port and the page size. */
#include <mach/mach.h>
#include <unistd.h>

port_t task_self_;
port_t name_server_port;
port_t bootstrap_port;
vm_size_t vm_page_size;

/* Get the port of the task, the bootstrap port and the page size from the
 * kernel. A program that uses task_self_ gets this call before main,
 * from the constructor below. Return 0. */
int
mach_init(void)
{
    vm_statistics_data_t stats;

    task_self_ = (task_self)(); /* the trap, not the macro */
    mig_init(0);
    if (task_get_special_port(task_self_, TASK_BOOTSTRAP_PORT, &bootstrap_port) != KERN_SUCCESS)
        bootstrap_port = PORT_NULL;
    name_server_port = bootstrap_port;
    if (vm_statistics(task_self_, &stats) == KERN_SUCCESS && stats.pagesize > 0)
        vm_page_size = (vm_size_t)stats.pagesize;
    else
        vm_page_size = (vm_size_t)getpagesize();
    return 0;
}

/* Call mach_init before main. */
__attribute__((constructor)) static void
mach_init_constructor(void)
{
    mach_init();
}

/* Give the names of a processor type and subtype, for messages. */
void
slot_name(cpu_type_t cpu_type, cpu_subtype_t cpu_subtype, char **cpu_name, char **cpu_subname)
{
    static char unknown[] = "Unknown";
    char *name = unknown, *sub = unknown;

    switch (cpu_type) {
    case CPU_TYPE_MC680x0:
        name = "MC680x0";
        if (cpu_subtype == 1 || cpu_subtype == 3)
            sub = "MC68030";
        else if (cpu_subtype == 2)
            sub = "MC68040";
        break;
    case CPU_TYPE_I386:
        name = "i386";
        if (cpu_subtype == 3)
            sub = "i386";
        else if (cpu_subtype == 4)
            sub = "i486";
        else if (cpu_subtype == 5)
            sub = "Pentium";
        break;
    case CPU_TYPE_HPPA:
        name = "HPPA";
        break;
    case CPU_TYPE_SPARC:
        name = "SPARC";
        break;
    }
    *cpu_name = name;
    *cpu_subname = sub;
}
