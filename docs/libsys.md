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

The headers in `libsys/include` go into the sysroot after the picolibc
headers. They add `sys/socket.h`, `sys/uio.h`, `sys/un.h`,
`netinet/in.h`, `arpa/inet.h`, `netdb.h`, `syslog.h`, `sys/vfs.h`,
`sys/utsname.h`, `fstab.h`, `ttyent.h`, `mntent.h`, `objc/objc.h`,
`objc/zone.h`, `objc/error.h`, `objc/hashtable.h`, `streams/streams.h`,
`streams/streamsimpl.h`, `architecture/byte_order.h`, `mach/machine.h`,
the thread states in `mach/m68k` and `mach/i386`, the `mach-o` headers
and `btree/protocols.h`.

## How the system calls work

`__nextstep_syscall` in picolibc makes a 4.3BSD system call. Refer to
[nextstep.md](nextstep.md) for the registers. Some calls give two
results: `getpid`, `getuid`, `getgid`, `pipe` and `fork`. For these
calls, libsys uses `__nx_syscall2` (`src/syscall2.S`). It returns the
second result from `d1` on the 68k, or from `edx` on the i386.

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
- `NXOpenPort` is not available, because it needs Mach messages.
- `malloc_error` and `malloc_debug` keep their values, but picolibc's
  `malloc` does not use them.

## Test

`examples/systest.c` examines the calls with two results, descriptors,
pipes, directories, `getcwd`, internet addresses, the host data base,
`sigsetjmp` and the C library additions. `examples/kittest.c` examines
the exceptions, the zones, the hash tables, the streams, the Mach-O
functions and the btree comparators. `tests/run-tests.sh` runs the two
programs in `nextstep-run.py` for the 68k and the i386.
