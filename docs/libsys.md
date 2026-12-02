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
| Files and descriptors | `src/bsd/files.c` | `dup`, `dup2`, `pipe`, `link`, `symlink`, `readlink`, `chmod`, `fchmod`, `chown`, `fchown`, `mknod`, `mkfifo`, `truncate`, `ftruncate`, `fsync`, `sync`, `flock`, `umask`, `fcntl`, `ioctl`, `readv`, `writev`, `getdirentries`, `mount`, `unmount` |
| Time, timers and resources | `src/bsd/time.c` | `getitimer`, `setitimer`, `utimes`, `utime`, `settimeofday`, `adjtime`, `getrusage`, `getrlimit`, `setrlimit`, `wait4`, `wait3`, `waitpid`, `select`, `usleep`, `alarm`, `ualarm`, `times` |
| Signal masks | `src/bsd/signal.c` | `sigblock`, `sigsetmask`, `sigpause`, `pause`, and the functions of the `sigemptyset` group |
| Sockets | `src/bsd/socket.c` | `socket`, `socketpair`, `bind`, `connect`, `listen`, `accept`, `getpeername`, `getsockname`, `getsockopt`, `setsockopt`, `send`, `sendto`, `sendmsg`, `recv`, `recvfrom`, `recvmsg`, `shutdown` |
| System names | `src/bsd/sysinfo.c` | `gethostname`, `sethostname`, `getdomainname`, `setdomainname`, `gethostid`, `sethostid`, `uname`, `statfs`, `fstatfs` |
| Internet addresses | `src/bsd/inet.c` | `htonl`, `htons`, `ntohl`, `ntohs`, `inet_aton`, `inet_addr`, `inet_network`, `inet_ntoa`, `inet_makeaddr`, `inet_lnaof`, `inet_netof` |
| Network data base | `src/bsd/netdb.c` | the host, network, service, protocol and RPC look-up functions, and `h_errno` |
| System log | `src/bsd/syslog.c` | `openlog`, `syslog`, `vsyslog`, `closelog`, `setlogmask` |
| Directories | `src/bsd/dirent.c`, `src/bsd/getcwd.c` | `opendir`, `fdopendir`, `readdir`, `closedir`, `rewinddir`, `telldir`, `seekdir`, `dirfd`, `scandir`, `alphasort`, `getcwd`, `getwd` |
| System files | `src/bsd/etcfiles.c` | `getusershell` (`/etc/shells`), `getttyent` (`/etc/ttys`), `getfsent` (`/etc/fstab`) and their related functions |
| Other BSD functions | `src/bsd/misc.c` | `insque`, `remque`, `ttyname`, `ttyslot`, `sys_errlist`, `sys_nerr`, the `mntent` functions, `re_comp`, `re_exec`, the old `dbm` functions, `getpw`, `initgroups` |
| C library additions | `src/ansi/` | `sigsetjmp`, `siglongjmp`, `strcpyn`, `strcmpn`, `strcatn`, `malloc_size`, `malloc_good_size`, `vfree`, `malloc_error`, `malloc_debug`, `mstats`, `bsd_sprintf`, `bsd_vsprintf`, `ctermid`, `_user_strerror` |
| Zones | `src/objc/zone.c` | `NXDefaultMallocZone`, `NXCreateZone`, `NXCreateChildZone`, `NXMergeZone`, `NXZoneCalloc`, `NXZoneFromPtr`, `NXZonePtrInfo`, `NXMallocCheck`, `NXNameZone` |
| Exceptions | `src/objc/error.c` | `NX_DURING`, `NX_HANDLER`, `NX_RAISE` and the other macros of `objc/error.h`, `NXSetExceptionRaiser`, `NXGetExceptionRaiser`, `NXDefaultExceptionRaiser`, `NXAllocErrorData`, `NXResetErrorData` |
| Hash tables | `src/objc/hashtable.c` | `NXCreateHashTable` and the other `NXHash` functions, the prototypes, `NXUniqueString` and its related functions, `NXCopyStringBuffer` |
| Streams | `src/streams/` | `NXOpenFile`, `NXOpenMemory`, `NXMapFile`, `NXSaveToFile`, `NXGetMemoryBuffer`, `NXCloseMemory`, `NXGetStreamOnSection`, `NXFlush`, `NXSeek`, `NXTell`, `NXUngetc`, `NXClose`, `NXPrintf`, `NXVPrintf`, `NXScanf`, `NXVScanf`, `NXRegisterPrintfProc` |
| Mach-O | `src/macho/` | the `swap_` functions, `NXGetAllArchInfos`, `NXGetLocalArchInfo`, `NXGetArchInfoFromName`, `NXGetArchInfoFromCpuType`, `NXFindBestFatArch`, `NXCombineCpuSubtypes`, `getsectbyname`, `getsectdata`, `getsegbyname`, `getmachheaders`, `nlist` |
| Btree comparators | `src/btree/compare.c` | `IXCompareStrings`, `IXCompareMonocaseStrings`, `IXCompareBytes` and the comparators for numbers |
| Mach traps | `src/mach/traps.S` | `task_self`, `thread_self`, `thread_reply`, `task_notify`, `mach_task_self`, `mach_thread_self`, `mach_host_self`, `mach_reply_port`, `host_self`, `host_priv_self`, `device_master_self`, `task_by_pid`, `init_process`, `map_fd`, `mach_swapon`, `kern_timestamp`, `swtch`, `swtch_pri`, `thread_switch`, `msg_send_trap`, `msg_receive_trap`, `msg_rpc_trap`, `mach_msg_trap` |
| Mach messages | `src/mach/msg.c` | `msg_send`, `msg_receive`, `msg_rpc` |
| Mach kernel calls | `src/mach/mach_user.c`, `src/mach/host_user.c` | the `task_`, `thread_`, `vm_` and `port_` calls, `unix_pid`, `task_by_unix_pid`, `netipc_listen`, `netipc_ignore`, the `xxx_` calls, and the `host_`, `processor_` and `processor_set_` calls |
| Mach support | `src/mach/init.c`, `src/mach/mig.c`, `src/mach/error.c` | `mach_init`, `task_self_`, `bootstrap_port`, `name_server_port`, `vm_page_size`, `slot_name`, the `mig_` functions, `mach_error_string`, `mach_error`, `mach_errormsg`, `mach_exception_string`, `mach_exception`, `mach_NeXT_exception_string`, `mach_NeXT_exception` |

The headers in `libsys/include` go into the sysroot after the picolibc
headers. They add `sys/socket.h`, `sys/uio.h`, `sys/un.h`,
`netinet/in.h`, `arpa/inet.h`, `netdb.h`, `syslog.h`, `sys/vfs.h`,
`sys/utsname.h`, `fstab.h`, `ttyent.h`, `mntent.h`, `objc/objc.h`,
`objc/zone.h`, `objc/error.h`, `objc/hashtable.h`, `streams/streams.h`,
`streams/streamsimpl.h`, `architecture/byte_order.h`, `mach/machine.h`,
the thread states in `mach/m68k` and `mach/i386`, the `mach-o` headers,
`btree/protocols.h`, and `mach/mach.h` with the other `mach` headers of
the kernel interface.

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
(`mach` 2000 to 2103, `mach_host` 2600 to 2629).

`mach_init` runs before `main` in a program that uses `task_self_` or a
Mach call. It gets the port of the task, the bootstrap port and the page
size.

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

- `signal`, `raise` and `sigprocmask` are picolibc's emulation. They do
  not change the kernel signal mask, and a handler does not get a
  signal from the kernel. `sigblock`, `sigsetmask` and `sigpause` use
  the kernel signal mask.
- The network data base functions read only the files in `/etc`. They
  do not read NetInfo, and they do not ask a DNS server.
- `getcwd` has no system call. It goes up the tree with `..` and finds
  the name of each directory in its parent. It needs permission to read
  each directory on the path.
- The zones use `malloc`. A zone other than the default zone keeps a
  table of its blocks, so that `NXZoneFromPtr` and `NXDestroyZone`
  work.
- An exception handler uses `setjmp`. A local variable that the
  `NX_DURING` block changes must be `volatile` if the `NX_HANDLER`
  block reads it.
- `NXMapFile` reads the file into memory. It does not map the file
  with `map_fd`.
- `NXOpenPort` is not available.
- The program has one reply port for Mach calls. The C threads are not
  available.
- The Mach calls were tested only in `nextstep-run.py`, which knows some
  of the calls and examines the format of each request. They were not
  tested on a real NeXTSTEP system.
- `malloc_error` and `malloc_debug` keep their values, but picolibc's
  `malloc` does not use them.

## Test

`examples/systest.c` examines the calls with two results, descriptors,
pipes, directories, `getcwd`, internet addresses, the host data base,
`sigsetjmp` and the C library additions. `examples/kittest.c` examines
the exceptions, the zones, the hash tables, the streams, the Mach-O
functions and the btree comparators. `examples/machtest.c` examines the
Mach traps, the virtual memory, port, task, thread and host calls, and
the error messages. `tests/run-tests.sh` runs the three programs in
`nextstep-run.py` for the 68k and the i386.
