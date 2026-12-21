# libsys

libsys is the NeXTSTEP system layer of the SDK. It supplies the parts of
the NeXTSTEP C interface that picolibc does not supply. The source is in
`libsys/`. `build-sysroot.sh` compiles it and puts the objects into
`libc.a`, next to picolibc. Thus a program links with libsys and does not
need an option.

All of libsys is new code. It contains no code from NeXT or Apple.

## Contents

| Group | Source | Functions |
|---|---|---|
| Processes, users and groups | `src/bsd/proc.c` | `fork`, `vfork`, `getppid`, `getuid`, `geteuid`, `getgid`, `getegid`, `setuid` and the other ID calls, `getgroups`, `setgroups`, `getpgrp`, `setpgrp`, `setpgid`, `setsid`, `killpg`, `execve`, `execle`, `getdtablesize`, `getpriority`, `setpriority`, `nice`, `acct`, `reboot`, `chroot`, `setprivexec`, `profil` |
| Files and descriptors | `src/bsd/files.c` | `lockf`, `dup`, `dup2`, `pipe`, `link`, `symlink`, `readlink`, `chmod`, `fchmod`, `fchmodat`, `chown`, `fchown`, `mknod`, `mkfifo`, `truncate`, `ftruncate`, `fsync`, `sync`, `flock`, `umask`, `fcntl`, `ioctl`, `readv`, `writev`, `getdirentries`, `mount`, `unmount` |
| Time, timers and resources | `src/bsd/time.c` | `getitimer`, `setitimer`, `utimes`, `utime`, `settimeofday`, `adjtime`, `getrusage`, `getrlimit`, `setrlimit`, `wait4`, `wait3`, `waitpid`, `select`, `usleep`, `alarm`, `ualarm`, `times` |
| Clocks and polling | `src/bsd/clock.c`, `src/bsd/poll.c` | `clock_gettime`, `clock_getres`, `clock_settime`, `nanosleep`, `poll` |
| Entropy | `src/bsd/entropy.c` | `getentropy`, `arc4random_fork_detect`, `arc4random_abort` |
| Terminal library names | `src/bsd/termcap.c` | `tputs`, `Def_term`, `My_term` |
| Profiling | `src/bsd/monitor.c` | `monstartup`, `monitor`, `moncontrol`, `moncount`, `monaddition`, `monoutput`, `moninit`, `monreset` |
| Resource limits (4.2BSD) | `src/bsd/vlimit.c` | `vlimit` |
| Exported file systems | `src/bsd/exportent.c` | `setexportent`, `getexportent`, `getexportopt`, `addexportent`, `remexportent`, `endexportent` |
| Mail aliases | `src/bsd/aliasdb.c` | `alias_setent`, `alias_getent`, `alias_getbyname`, `alias_endent` |
| Printers | `src/bsd/printerdb.c` | `prdb_set`, `prdb_get`, `prdb_getbyname`, `prdb_end` |
| Signal masks | `src/bsd/signal.c` | `sigblock`, `sigsetmask`, `sigpause`, `pause`, and the functions of the `sigemptyset` group |
| Signals | `src/bsd/sigvec.c`, `src/bsd/sigtramp.S` | `sigvec`, `sigstack`, `sigreturn`, `sigaction`, `sigprocmask`, `sigpending`, `sigsuspend`, `signal`, `siginterrupt`, `raise` |
| Terminal calls | `src/bsd/termios.c` | `tcgetattr`, `tcsetattr`, `cfgetispeed`, `cfgetospeed`, `cfsetispeed`, `cfsetospeed`, `cfsetspeed`, `cfmakeraw`, `tcdrain`, `tcflow`, `tcflush`, `tcsendbreak`, `tcgetpgrp`, `tcsetpgrp`, `tcgetwinsize`, `tcsetwinsize`, `gtty`, `stty` |
| Sockets | `src/bsd/socket.c` | `socket`, `socketpair`, `bind`, `connect`, `listen`, `accept`, `getpeername`, `getsockname`, `getsockopt`, `setsockopt`, `send`, `sendto`, `sendmsg`, `recv`, `recvfrom`, `recvmsg`, `shutdown` |
| System names | `src/bsd/sysinfo.c` | `gethostname`, `sethostname`, `getdomainname`, `setdomainname`, `gethostid`, `sethostid`, `uname`, `statfs`, `fstatfs`, `statvfs`, `fstatvfs` |
| Internet addresses | `src/bsd/inet.c` | `htonl`, `htons`, `ntohl`, `ntohs`, `inet_aton`, `inet_addr`, `inet_network`, `inet_ntoa`, `inet_makeaddr`, `inet_lnaof`, `inet_netof` |
| Network data base | `src/bsd/netdb.c` | the host, network, service, protocol and RPC look-up functions, and `h_errno` |
| Remote shell | `src/bsd/rcmd.c` | `rcmd`, `rexec`, `rresvport`, `ruserok` |
| Resolver | `src/bsd/resolv.c` | `res_init`, `res_mkquery`, `res_send`, `res_query`, `res_search`, `dn_comp`, `dn_expand`, `dn_skipname`, `p_cdname`, `p_rr`, `p_type`, `p_class`, `_res`, `_getshort`, `_getlong`, `putshort`, `putlong` |
| Encryption | `src/bsd/crypt.c` | `crypt`, `setkey`, `encrypt`, `ecb_crypt`, `cbc_crypt`, `des_setparity` |
| RPC messages and authentication | `src/rpc/rpc_prot.c`, `src/rpc/auth.c` | `xdr_callmsg`, `xdr_callhdr`, `xdr_replymsg`, `xdr_opaque_auth`, `xdr_des_block`, `xdr_authunix_parms`, `_seterr_reply`, `authnone_create`, `authunix_create`, `authunix_create_default`, `_authenticate`, `_null_auth`, `rpc_createerr`, `svc_fdset` |
| RPC clients | `src/rpc/udp.c`, `src/rpc/tcp.c`, `src/rpc/raw.c`, `src/rpc/clnt_misc.c` | `clnt_create`, `clntudp_create`, `clntudp_bufcreate`, `clnttcp_create`, `clntraw_create`, `clnt_sperrno`, `clnt_perrno`, `clnt_sperror`, `clnt_perror`, `clnt_spcreateerror`, `clnt_pcreateerror`, `clnt_syslog` |
| RPC servers | `src/rpc/svc.c`, `src/rpc/udp.c`, `src/rpc/tcp.c`, `src/rpc/raw.c` | `svc_register`, `svc_unregister`, `xprt_register`, `xprt_unregister`, `svc_sendreply`, the `svcerr_` functions, `svc_getreq`, `svc_getreqset`, `svc_run`, `svcudp_create`, `svcudp_bufcreate`, `svctcp_create`, `svcfd_create`, `svcraw_create` |
| Port mapper | `src/rpc/pmap.c`, `src/rpc/rpc_prot.c` | `pmap_set`, `pmap_unset`, `pmap_getport`, `pmap_getmaps`, `pmap_rmtcall`, `clnt_broadcast`, `xdr_pmap`, `xdr_pmaplist`, `xdr_rmtcall_args`, `xdr_rmtcallres` |
| RPC service data | `src/rpcsvc/svc_xdr.c` | the XDR functions of `rpcsvc/mount.h`, `bootparam.h`, `ether.h`, `rquota.h`, `rstat.h`, `rusers.h`, `spray.h`, `rex.h`, `sm_inter.h`, `yppasswd.h`, `klm_prot.h`, `nlm_prot.h` and `rpc/key_prot.h`, and `xdr_timeval` |
| YP (NIS) | `src/rpcsvc/yp.c` | the XDR functions of `rpcsvc/yp_prot.h`, `yp_bind`, `yp_unbind`, `yp_get_default_domain`, `yp_match`, `yp_first`, `yp_next`, `yp_master`, `yp_order`, `yp_all`, `yperr_string`, `ypprot_err`, `yppasswd`, `havedisk` |
| System log | `src/bsd/syslog.c` | `openlog`, `syslog`, `vsyslog`, `closelog`, `setlogmask` |
| Directories | `src/bsd/dirent.c`, `src/bsd/getcwd.c` | `opendir`, `fdopendir`, `readdir`, `closedir`, `rewinddir`, `telldir`, `seekdir`, `dirfd`, `scandir`, `alphasort`, `getcwd`, `getwd`, `realpath` |
| System files | `src/bsd/etcfiles.c` | `getusershell` (`/etc/shells`), `getttyent` (`/etc/ttys`), `getfsent` (`/etc/fstab`) and their related functions |
| Other BSD functions | `src/bsd/misc.c` | `insque`, `remque`, `ttyname`, `ttyslot`, `sys_errlist`, `sys_nerr`, the `mntent` functions, `re_comp`, `re_exec`, the old `dbm` functions, `getpw`, `initgroups` |
| C library additions | `src/ansi/` | `random`, `srandom`, `initstate`, `setstate`, `sigsetjmp`, `siglongjmp`, `strcpyn`, `strcmpn`, `strcatn`, `malloc_size`, `malloc_good_size`, `vfree`, `malloc_error`, `malloc_debug`, `mstats`, `bsd_sprintf`, `bsd_vsprintf`, `ctermid`, `_user_strerror` |
| Zones | `src/objc/zone.c` | `NXDefaultMallocZone`, `NXCreateZone`, `NXCreateChildZone`, `NXMergeZone`, `NXZoneCalloc`, `NXZoneFromPtr`, `NXZonePtrInfo`, `NXMallocCheck`, `NXNameZone` |
| Exceptions | `src/objc/error.c` | `NX_DURING`, `NX_HANDLER`, `NX_RAISE` and the other macros of `objc/error.h`, `NXSetExceptionRaiser`, `NXGetExceptionRaiser`, `NXDefaultExceptionRaiser`, `NXAllocErrorData`, `NXResetErrorData` |
| Hash tables | `src/objc/hashtable.c` | `NXCreateHashTable` and the other `NXHash` functions, the prototypes, `NXUniqueString` and its related functions, `NXCopyStringBuffer` |
| Streams | `src/streams/` | `NXOpenFile`, `NXOpenMemory`, `NXMapFile`, `NXSaveToFile`, `NXGetMemoryBuffer`, `NXCloseMemory`, `NXGetStreamOnSection`, `NXFlush`, `NXSeek`, `NXTell`, `NXUngetc`, `NXClose`, `NXPrintf`, `NXVPrintf`, `NXScanf`, `NXVScanf`, `NXRegisterPrintfProc` |
| Mach-O | `src/macho/` | the `swap_` functions, `NXGetAllArchInfos`, `NXGetLocalArchInfo`, `NXGetArchInfoFromName`, `NXGetArchInfoFromCpuType`, `NXFindBestFatArch`, `NXCombineCpuSubtypes`, `getsectbyname`, `getsectdata`, `getsectdatafromlib`, `getsegbyname`, `getmachheaders`, `nlist` |
| Btree comparators | `src/btree/compare.c` | `IXCompareStrings`, `IXCompareMonocaseStrings`, `IXCompareBytes` and the comparators for numbers |
| Mach traps | `src/mach/traps.S` | `task_self`, `thread_self`, `thread_reply`, `task_notify`, `mach_task_self`, `mach_thread_self`, `mach_host_self`, `mach_reply_port`, `host_self`, `host_priv_self`, `device_master_self`, `task_by_pid`, `init_process`, `map_fd`, `mach_swapon`, `kern_timestamp`, `swtch`, `swtch_pri`, `thread_switch`, `msg_send_trap`, `msg_receive_trap`, `msg_rpc_trap`, `mach_msg_trap` |
| Mach messages | `src/mach/msg.c` | `msg_send`, `msg_receive`, `msg_rpc`, `mach_msg` |
| Mach kernel calls | `src/mach/mach_user.c`, `src/mach/host_user.c` | the `task_`, `thread_`, `vm_` and `port_` calls, `unix_pid`, `task_by_unix_pid`, `netipc_listen`, `netipc_ignore`, the `xxx_` calls, and the `host_`, `processor_` and `processor_set_` calls |
| Mach support | `src/mach/init.c`, `src/mach/mig.c`, `src/mach/error.c` | `mach_init`, `task_self_`, `bootstrap_port`, `name_server_port`, `vm_page_size`, `slot_name`, the `mig_` functions, `mach_error_string`, `mach_error`, `mach_errormsg`, `mach_exception_string`, `mach_exception`, `mach_NeXT_exception_string`, `mach_NeXT_exception` |
| C threads | `src/mach/cthreads.c`, `src/mach/lock.S` | `cthread_init`, `cthread_fork`, `cthread_join`, `cthread_detach`, `cthread_exit`, `cthread_yield`, `cthread_abort`, `cthread_name`, `cthread_set_name`, `cthread_count`, `cthread_limit`, `cthread_set_limit`, `cthread_priority`, `cthread_max_priority`, `cthread_errno`, `cthread_set_errno_self`, `cthread_sp`, `cthread_stack_mask`, `ur_cthread_self`, `spin_lock`, `spin_unlock`, `mutex_try_lock`, `mutex_wait_lock`, `condition_wait`, `cond_signal`, `cond_broadcast`, and the macros of `mach/cthreads.h` |
| POSIX threads | `src/mach/pthread.c`, `src/mach/libclock.c` | the `pthread_` functions of `pthread.h`, `sched_yield`, picolibc's locks (`__retarget_lock_*`) and `__nx_errno` |
| Bootstrap and name servers | `src/servers/bootstrap.c`, `src/servers/netname.c` | the `bootstrap_` calls (`bootstrap_check_in`, `bootstrap_register`, `bootstrap_look_up`, `bootstrap_look_up_array`, `bootstrap_status`, `bootstrap_info`, `bootstrap_subset`, `bootstrap_create_service`, `bootstrap_get_unpriv_port`) and the `netname_` calls (`netname_check_in`, `netname_look_up`, `netname_check_out`, `netname_version`) |
| Exception messages | `src/mach/exc.c`, `src/mach/exc_catch.c` | `exception_raise`, `exc_server`, a default `catch_exception_raise` |
| Objective-C run time | `src/objc/runtime.c`, `src/objc/msg.S`, `src/objc/globals.c` | `objc_msgSend`, `objc_msgSend_stret`, `objc_msgSend_fpret`, `objc_msgSendSuper`, `objc_msgSendv`, `_objc_msgForward`, `objc_getClass` and the other `objc_` functions, the `class_`, `method_` and `sel_` functions, `NO`, `YES`, `nil` |
| Root class and protocols | `src/objc/Object.m` | the classes `Object` and `Protocol`, the `object_` functions, `class_createInstance`, `class_createInstanceFromZone`, the hooks `_alloc`, `_copy`, `_realloc`, `_dealloc`, `_zoneAlloc`, `_zoneCopy`, `_zoneRealloc`, `_error` |
| Common classes | `src/objc/List.m`, `src/objc/Storage.m`, `src/objc/HashTable.m`, `src/objc/NXStringTable.m`, `src/objc/StreamTable.m` | the classes `List`, `Storage`, `HashTable`, `NXStringTable` and `StreamTable` |
| Typed streams | `src/objc/typedstream.m` | `NXOpenTypedStream`, `NXOpenTypedStreamForFile`, `NXCloseTypedStream`, `NXReadType`, `NXWriteType`, `NXReadTypes`, `NXWriteTypes`, `NXReadArray`, `NXWriteArray`, `NXReadObject`, `NXWriteObject`, `NXWriteRootObject`, `NXWriteObjectReference`, `NXWriteRootObjectToBuffer`, `NXReadObjectFromBuffer`, and the other `NX` typed stream functions |
| Bundles | `src/objc/NXBundle.m`, `src/bsd/nxargv.c` | the class `NXBundle`, `NXLoadLocalizedStringFromTableInBundle`, `NXLoadLocalStringFromTableInBundle`, the `NXLocalizedString` macros, `NXArgc`, `NXArgv` |

The headers in `libsys/include` go into the sysroot after the picolibc
headers. They add `sys/socket.h`, `sys/uio.h`, `sys/un.h`,
`netinet/in.h`, `arpa/inet.h`, `netdb.h`, `syslog.h`, `sys/vfs.h`,
`sys/utsname.h`, `fstab.h`, `ttyent.h`, `mntent.h`, `objc/objc.h`,
`objc/zone.h`, `objc/error.h`, `objc/hashtable.h`, `streams/streams.h`,
`streams/streamsimpl.h`, `sys/signal.h` (`sigvec`, `sigstack`,
`struct sigcontext` and `sigmask`), `architecture/byte_order.h`, `mach/machine.h`,
the thread states in `mach/m68k` and `mach/i386`, the `mach-o` headers,
`btree/protocols.h`, `mach/mach.h` with the other `mach` headers of
the kernel interface, and the Objective-C headers `objc/objc-runtime.h`,
`objc/objc-class.h`, `objc/Object.h`, `objc/Protocol.h`, `objc/List.h`,
`objc/Storage.h`, `objc/HashTable.h`, `objc/NXStringTable.h`,
`objc/StreamTable.h`, `objc/NXBundle.h` and `objc/typedstream.h`,
`resolv.h`, `arpa/nameser.h`, `des_crypt.h`, and the RPC headers `rpc/rpc.h`,
`rpc/auth.h`, `rpc/auth_unix.h`, `rpc/clnt.h`, `rpc/rpc_msg.h`, `rpc/svc.h`,
`rpc/svc_auth.h`, `rpc/pmap_prot.h`, `rpc/pmap_clnt.h` and `rpc/pmap_rmt.h`.
The XDR functions (`rpc/xdr.h` and `rpc/types.h`) come from picolibc.
The service headers are `rpc/key_prot.h` and the `rpcsvc` headers
`mount.h`, `bootparam.h`, `ether.h`, `rquota.h`, `rstat.h`, `rusers.h`,
`spray.h`, `rex.h`, `sm_inter.h`, `yppasswd.h`, `klm_prot.h`,
`nlm_prot.h`, `yp_prot.h` and `ypclnt.h`. `utmp.h` replaces picolibc's
`utmp.h`, which needs a header that picolibc does not install.

## How the system calls work

`__nextstep_syscall` in picolibc makes a 4.3BSD system call. Refer to
[nextstep.md](nextstep.md) for the registers. Some calls give two
results: `getpid`, `getuid`, `getgid`, `pipe` and `fork`. For these
calls, libsys uses `__nx_syscall2` (`src/syscall2.S`). It returns the
second result from `d1` on the 68k, or from `edx` on the i386.

## How the Mach calls work

The Mach traps go directly to the kernel. Refer to
[nextstep.md](nextstep.md) for the registers.

The other Mach kernel calls are messages to the kernel. Each call sends
a request with `msg_rpc` and waits for the reply. The message format is
the format of Mach 2.5:

- The header (`msg_header_t`, 24 bytes). `msg_type` is `MSG_TYPE_RPC`.
  The remote port is the first argument of the call (the task, thread,
  host or processor). The local port is the reply port.
- For each other argument: a type descriptor and the data. A value or a
  structure has a short descriptor (`msg_type_t`). An array of variable
  size has a long descriptor (`msg_type_long_t`). Memory that is not in
  the message (for example the data of `vm_write`) has a long descriptor
  and a pointer.
- `msg_simple` is 0 if the request has a port or memory that is not in
  the message.
- The reply has the message id of the request plus 100, the return
  code, and then the results in the same format.

`src/mach/mig.h` is a small engine that makes these messages. The
message ids and the argument types are those of the Mach 2.5 interface
(`mach` 2000 to 2103, `mach_host` 2600 to 2629). The server calls use
the same engine: `bootstrap` 400 to 410 on `bootstrap_port` and
`netname` 1040 to 1043 on `name_server_port`. A name is a long-form
string item (128 bytes for the bootstrap server, 80 bytes for the name
server).

`mach_init` runs before `main` in a program that uses `task_self_` or a
Mach call. It gets the port of the task, the bootstrap port and the page
size.

## How the C threads work

`cthread_fork` makes a Mach thread with `thread_create`. It gives the
thread a stack of 128 KB at an address that is a multiple of 128 KB, and
sets the registers with `thread_set_state`. `ur_cthread_self` finds the
thread from the stack pointer (`cthread_sp() & cthread_stack_mask`).

A mutex is a lock word. One instruction sets and tests the word (`tas`
on the 68k, `xchg` on the i386). A thread that waits for a mutex or a
condition gives the processor to the other threads with `swtch_pri`.

Each C thread has its own MIG reply port (from `thread_reply`), so two
threads can make Mach calls at the same time.

`ur_cthread_self` reads the list of threads without a lock. Thus the
record of a thread that stopped is not freed. It goes to a list of
records for reuse, and its link in the list of threads stays correct.

A detached thread cannot release its own stack. The next
`cthread_fork` releases the stacks of the detached threads that
stopped. Before it releases a stack, it stops the thread with
`thread_terminate`, because the thread can still run on that stack.

## How the POSIX threads work

`<pthread.h>` gives the POSIX threads on the C threads. `pthread_t` is
the C thread. The POSIX threads have:

- `pthread_create`, `pthread_join`, `pthread_detach`, `pthread_exit`,
  `pthread_self`, `pthread_equal` and `sched_yield`.
- The mutexes (normal, error-check and recursive, with
  `pthread_mutex_timedlock`), the condition variables (with
  `pthread_cond_timedwait` on `CLOCK_REALTIME`), the read-write locks,
  `pthread_once` and the keys (`PTHREAD_KEYS_MAX` is 128).

A condition variable has a sequence number. `pthread_cond_signal` and
`pthread_cond_broadcast` increment it. A thread that waits gives the
processor to the other threads until the number changes. Thus
`pthread_cond_signal` wakes all the threads that wait.

picolibc is built for threads. `libclock.c` gives the locks of picolibc
(`__retarget_lock_*`) as recursive spin locks, and `__nx_errno` gives
the `errno` of each thread (the `err` field of the C thread).

To use `exc_server`, write your own `catch_exception_raise`. The
linker then uses your function and not the default one.

## How the Objective-C run time works

clang makes the NeXT (fragile) Objective-C format when you give
`-fobjc-runtime=macosx-fragile-10.0`. The compiler puts the classes,
the categories, the selector references and the class references in the
`__OBJC` segment. Each module of `__module_info` points to a table of
its classes and categories.

A constructor in libsys loads the run time before `main`. It reads the
`__OBJC` segment of the program and does these steps:

1. It records each class and its metaclass by name, and connects each
   class to its superclass.
2. It changes each selector name to a unique string (`NXUniqueString`).
   Two selectors with the same name are thus the same pointer.
3. It adds the methods of each category to its class.
4. It changes each class reference to the address of the class, and
   sets the class of each protocol to `Protocol`.

`objc_msgSend` finds the method in a cache of the class. If the method
is not in the cache, it examines the method lists of the class and of
its superclasses, and adds the method to the cache. Before the first
message to a class, the run time sends `+initialize` to the class. If
no method answers a message, the run time sends `forward::` to the
receiver with the selector and the address of the arguments.

The run time also sets the class of each constant string
(`__OBJC,__cstring_object`) to `NXConstantString`. Refer to
[foundation.md](foundation.md).

On the 68k, a method that returns a structure gets the address of the
result in `a1`. On the i386, the address is the first argument on the
stack, and the program calls `objc_msgSend_stret`. A method that returns
a `float` or a `double` on the i386 uses `objc_msgSend_fpret`. A message
to `nil` returns 0.

## How the signals work

`sigvec` keeps the handler of the program in the table `__sigcatch` and
gives the kernel the trampoline `__sigtramp` in its place. For a caught
signal, the kernel puts a `struct sigcontext` on the stack and starts
`__sigtramp` with the signal number, the code and the address of the
sigcontext. `__sigtramp` saves the scratch registers, calls the
handler, and calls `sigreturn`. `sigreturn` sets the registers and the
signal mask again from the sigcontext.

`sigaction`, `sigprocmask`, `sigsuspend`, `signal` and `raise` use the
kernel calls. A picolibc signal set has bit n for signal n. A kernel
mask has bit n - 1. libsys changes between the two. A `sigaction`
handler with `SA_SIGINFO` gets a `siginfo_t` with the signal number and
the code. `signal` keeps the 4.3BSD rules: the handler stays, and
system calls start again after the handler.

`build-sysroot.sh` removes picolibc's emulation of `signal`, `raise`
and `sigprocmask` from `libc.a`.

## How the terminal calls work

The kernel has the termios ioctls (`TIOCGETA`, `TIOCSETA`, `TIOCSETAW`,
`TIOCSETAF`). The kernel structure and its flag values are different
from picolibc's. `tcgetattr` and `tcsetattr` change each flag, each
control character and each speed. `tcsetattr` keeps the kernel flags
and characters that picolibc does not know (for example `VWERASE`). The
kernel has only the speeds from 0 to 38400 baud. `cfsetispeed` and
`cfsetospeed` return -1 for other speeds.

## Clocks, poll and ioctl

The kernel has only `gettimeofday` and `select`. Thus:

- `clock_gettime` reads the time of day for all clocks. The resolution
  is 1 microsecond. For the monotonic clocks (4 to 7, for example
  `CLOCK_MONOTONIC`), it never returns a time that is earlier than the
  time it returned before. If the clock is set back, the monotonic
  clocks stop until the time of day is after their last value.
  picolibc's `time.h` declares `CLOCK_MONOTONIC` only with
  `_GNU_SOURCE`. `clock_settime` sets only `CLOCK_REALTIME`. Other
  clock numbers give `EINVAL`.
- `getentropy` (and thus picolibc's `arc4random`) mixes values that
  change from one run to the next: the time of day, the process
  numbers, the memory statistics of the system, stack addresses and
  the jitter of the clock. The kernel has no source of random data.
  Thus these values are not a cryptographic source.
- `nanosleep` uses `select` with no descriptors. If a signal stops it,
  it puts the remaining time in the second argument and returns -1 with
  `EINTR`.
- `poll` uses `select`. A descriptor that is not open gets `POLLNVAL`.
  `POLLPRI` uses the exception set of `select`.

`sys/ioctl.h` has the NeXT ioctl numbers: the 4.3BSD terminal calls
(`TIOCGETP`, `TIOCSETP` and the others, with `struct sgttyb`,
`struct tchars` and `struct ltchars`), the termios calls and the file
calls (`FIONREAD`, `FIONBIO`, `FIOASYNC`). The kernel window size is
`struct ttysize` (8 bytes). `ioctl` gives `TIOCGWINSZ` and `TIOCSWINSZ`
to `tcgetwinsize` and `tcsetwinsize`, which change between the kernel
structure and picolibc's `struct winsize`.

## Separate libraries

Each directory `libsys/lib/NAME` becomes the library `libNAME.a` in
the sysroot, not a part of `libc.a`. Link these libraries with an
option:

| Library | Option | Header | Contents |
|---|---|---|---|
| `libmp.a` | `-lmp` | `mp.h` | The 4.3BSD multiple-precision integers: `itom`, `xtom`, `mtox`, `mfree`, `xalloc`, `madd`, `msub`, `mult`, `mdiv`, `sdiv`, `msqrt`, `gcd`, `invert`, `rpow`, `mcmp`, `move`, `min`, `omin`, `mout`, `omout`, `fmout`, `m_in`, `m_out` |

`libmp.a` does not have `pow` and `fmin`, because these names are the
C functions of `libm.a`. Use `rpow` and `m_in`.

`libFoundation.a` (`-lFoundation`, headers in `foundation/`) is the
Foundation library. Refer to [foundation.md](foundation.md).

`libdpsclient.a` (`-ldpsclient`, headers in `dpsclient/`) is the
Display PostScript client library. Refer to [dpsclient.md](dpsclient.md).

`libappkit.a` (`-lappkit -ldpsclient`, headers in `appkit/`) has the C
functions of the Application Kit. Refer to [appkit.md](appkit.md).

## Profiling

`monstartup(low, high)` starts the count of the program counter (with
the kernel call `profil`) in a histogram. It has one counter for each
4 bytes of text. `moninit` calls `monstartup` for all of the `__TEXT`
segment. `moncount(from, self)` counts one call. `monoutput(file)`
writes the counts in the 4.3BSD `gmon.out` format for `gprof`: the
header (low address, high address, size of the header and the
histogram), the histogram, and the arcs (from address, function
address, count). `monaddition` adds a range for the call counts only.
`monitor` is the older interface for `prof`. It writes `mon.out`.

clang does not add the `moncount` calls to the functions. A program
must call `moncount` itself to get a call graph.

## Data bases in files

NeXTSTEP reads the mail aliases and the printers from NetInfo. libsys
reads them from files:

- `alias_getent` reads `/etc/aliases` (`name: address, address`). A
  line that starts with white space continues the entry.
  `alias_local` is always 1.
- `prdb_get` reads `/etc/printcap`. Each field `key=value` or
  `key#number` gives a property. A flag gives a property with an empty
  value. The argument of `prdb_set` is not used.
- The export functions read and write `/etc/xtab`. Each line has the
  directory and the options. `addexportent` writes `-` before the
  options.

## Curses

The NeXTSTEP curses library is not in libsys. When `build-sysroot.sh`
gets `CONSOLEUI_SRC` (a clang-retro/consoleui checkout), it builds the
consoleui terminal libraries and puts them in the sysroot:

| Library | Header | Contents |
|---|---|---|
| `libcurses.a` | `curses.h` | PDCurses with the VT terminal layer |
| `libpanel.a` | `panel.h` | Empty (`libcurses.a` has the panel functions) |
| `libcwin.a` | `cwin.h` | A character window system |
| `libcxl.a` | `cxl*.h`, `tcxl*.h` | The CXL and TCXL functions |

Link with `-lcurses`. PDCurses has the SVR4 curses functions, thus also
the 4.3BSD functions (`initscr`, `newwin`, `box` and the others). It
writes ANSI (VT100) sequences. libsys supplies `tputs`, `Def_term` and `My_term` for old
programs. `tputs` writes the string and ignores the padding. The
consoleui license is in `usr/share/consoleui/LICENSE`.

## How the typed streams work

A typed stream writes values and objects to an NXStream in the
"typedstream" format. The stream starts with a header: the streamer
version (4), the signature and the system version (930). The signature
is `typedstream` for big-endian data (68k) and `streamtyped` for
little-endian data (i386). A reader changes the byte order if it is
necessary.

`NXWriteTypes` writes the type string, then each value. An integer is
one byte if its value is from -110 to 127. Larger integers have a tag
byte and 2 or 4 bytes. A `float` or a `double` without a fraction is an
integer. Other values have a tag byte and the 4 or 8 bytes of the value.

The stream writes each string, class and object one time. Later
occurrences are references to the first occurrence. Thus
`NXReadObject` makes the same graph of objects again, also when objects
refer to each other. An object writes its data with `write:` and reads
it with `read:`. A subclass must send `write:` and `read:` to `super`
first.

`NXWriteRootObject` writes the object two times. The first pass finds
the objects that `NXWriteObject` writes. The second pass writes the
data. `NXWriteObjectReference` writes an object only if the first pass
found it. Otherwise it writes `nil`.

## Differences between picolibc and the kernel

picolibc and the NeXTSTEP kernel use different types. libsys changes the
values for each call:

- `time_t` is 64 bits in picolibc and 32 bits in the kernel. libsys
  changes each `struct timeval`, and returns `EOVERFLOW` if a value does
  not fit.
- `off_t` is 64 bits in picolibc. `truncate` and `ftruncate` return
  `EFBIG` for a length that does not fit in 32 bits.
- The file status flags (`O_APPEND`, `O_NONBLOCK`) and the record locks
  of `fcntl` have different values and layouts. libsys changes them.
- The kernel keeps group IDs as 16-bit values. `getgroups` and
  `setgroups` change them.
- picolibc's `struct rusage` has only the user and the system times.
  The other fields of the kernel are not available.
- picolibc's `struct dirent` has no record length. `readdir` reads the
  4.3BSD entries of `getdirentries` and copies them.

## Limits

- `<signal.h>` is picolibc's header. It does not declare `sigvec`,
  `sigstack` and the other 4.3BSD calls. Include `<sys/signal.h>` for
  them.
- `cfmakeraw` and `cfsetspeed` are not in picolibc's `<termios.h>`.
  Declare them in your program.
- The signals, the terminal calls, the clocks, `poll`, curses and the
  profiling functions were tested only in `nextstep-run.py`, which does
  not count the program counter. `alias_getent` and `prdb_get` were
  tested only on the host. `lockf` was not tested.
- The network data base functions read only the files in `/etc`. They
  do not read NetInfo, and they do not ask a DNS server. Use
  `res_query` or `res_search` to ask a DNS server.
- The resolver reads `domain` and `nameserver` from `/etc/resolv.conf`.
  It does not read `search`. `res_mkquery` makes only `QUERY` and
  `IQUERY` messages. It ignores `newrr`.
- `nextstep-run.py` has no socket calls. Thus `rcmd`, `rexec`,
  `rresvport`, `ruserok` and `res_send` were not tested. `dn_comp`,
  `dn_expand` and `res_mkquery` were tested.
- The RPC library has the authentication `AUTH_NONE` and `AUTH_UNIX`.
  It does not have `AUTH_DES`. The server accepts `AUTH_NONE` and
  `AUTH_UNIX`, and rejects the other credentials. The UDP server keeps
  no cache of replies.
- `nextstep-run.py` has no socket calls. Thus the UDP and TCP
  transports, the port mapper calls and `clnt_broadcast` were not
  tested. The raw transports and the XDR functions of the messages were
  tested. `clnt_broadcast` sends only to `INADDR_BROADCAST`.
- The YP client asks `ypbind` on the local host for a server. It does
  not read NetInfo. It keeps one binding for each domain, and removes
  the binding after an RPC failure.
- picolibc's `struct passwd` has no `pw_passwd` and no `pw_gecos`.
  `xdr_yppasswd` sends empty strings for them. Thus `yppasswd` cannot
  send a new password.
- The XDR functions of `ether.h` and `rex.h` follow the data in the
  headers. They were not compared with a NeXT server.
- `crypt`, `ecb_crypt` and `cbc_crypt` use DES in software. They are
  slow. `ecb_crypt` and `cbc_crypt` return `DESERR_NOHWDEVICE` if you
  ask for `DES_HW`, because there is no DES hardware. The SDK does not
  declare `crypt`, `setkey` and `encrypt` in a header that NeXT uses
  (`libc.h`). Declare them in your program.
- `random` uses the additive feedback generator of 4.3BSD. The
  sequence for a seed is possibly not the same as on NeXTSTEP.
- `getcwd` has no system call. It goes up the tree with `..` and finds
  the name of each directory in its parent. It needs permission to read
  each directory on the path.
- The kernel has no calls relative to a directory descriptor.
  `fchmodat` works only with `AT_FDCWD` or an absolute path, and cannot
  change the mode of a symbolic link (`EOPNOTSUPP`). `statvfs` gets its
  values from `statfs`.
- The zones use `malloc`. A zone other than the default zone keeps a
  table of its blocks, so that `NXZoneFromPtr` and `NXDestroyZone`
  work.
- An exception handler uses `setjmp`. A local variable that the
  `NX_DURING` block changes must be `volatile` if the `NX_HANDLER`
  block reads it.
- `NXMapFile` reads the file into memory. It does not map the file
  with `map_fd`.
- `NXOpenPort` is not available.
- A thread that waits for a lock or a condition does not sleep in the
  kernel, because the kernel has no wait queue for user threads. It
  gives the processor to the other threads with `swtch_pri` and tries
  again.
- The Mach calls were tested only in `nextstep-run.py`, which knows some
  of the calls and examines the format of each request. They were not
  tested on a real NeXTSTEP system.
- The Objective-C run time reads only the `__OBJC` segment of the
  program. `objc_loadModules` and `objc_unloadModules` do nothing,
  because the SDK makes only static programs.
- The run time is not safe for threads. `objc_setMultithreaded` does
  nothing.
- The typed streams were tested only with archives that libsys wrote.
  They were not tested with archives from NeXT's libraries.
- `NXBundle` does not load code. `bundleForClass:` always returns the
  main bundle. The main bundle is the directory of `NXArgv[0]`. The
  language directories come from `setSystemLanguages:` or from the
  `LANGUAGE` environment variable, then `English.lproj`. The defaults
  data base is not read.
- `NXArgc` and `NXArgv` are set by a constructor. A constructor that
  runs before it sees 0 and `NULL`.
- `malloc_error` and `malloc_debug` keep their values, but picolibc's
  `malloc` does not use them.

## Test

`examples/systest.c` examines the calls with two results, descriptors,
pipes, directories, `getcwd`, internet addresses, the host data base,
`sigsetjmp`, the signals, the terminal calls, the state of `random`,
`crypt` and DES (with the test values of FIPS 81), the resolver
messages and the C library additions. `examples/rpctest.c` examines
the RPC messages, `AUTH_UNIX`, the port mapper data, the error messages,
calls through the raw transports, and the XDR functions of the services
and of YP. `examples/kittest.c` examines
the exceptions, the zones, the hash tables, the streams, the Mach-O
functions and the btree comparators. `examples/machtest.c` examines the
Mach traps, the virtual memory, port, task, thread and host calls, the
error messages, the C threads, `exc_server`, and the bootstrap and name
server calls (`nextstep-run.py` has a small server for both). `examples/objctest.m`
examines the Objective-C run time, `Object`, `Protocol`, the common
classes, the typed streams, `StreamTable`, `NXBundle` and the localized
strings. `nextstep-run.py` runs
the threads one at a time. It delivers the signals that a program sends
to itself, and gives an emulated terminal for the path
`/dev/nextstep-run-tty`. It changes to the next thread at each
`swtch_pri`, `swtch` or `thread_switch`. `tests/run-tests.sh` runs the five programs in
`nextstep-run.py` for the 68k and the i386.
