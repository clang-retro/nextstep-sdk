/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/* The login records (NeXTSTEP SDK). */
#ifndef _UTMP_H_
#define _UTMP_H_

#define _PATH_UTMP "/etc/utmp"
#define _PATH_WTMP "/usr/adm/wtmp"

/* One record of /etc/utmp or /usr/adm/wtmp. */
struct utmp {
    char ut_line[8];  /* name of the terminal */
    char ut_name[8];  /* name of the user */
    char ut_host[16]; /* name of the remote host */
    long ut_time;     /* time of the login */
};

#endif /* _UTMP_H_ */
