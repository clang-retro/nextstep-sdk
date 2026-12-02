/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/* The terminal table, /etc/ttys (NeXTSTEP SDK). */
#ifndef _TTYENT_H_
#define _TTYENT_H_

#define _PATH_TTYS "/etc/ttys"

#define TTY_ON     0x01
#define TTY_SECURE 0x02

/* One terminal of /etc/ttys. */
struct ttyent {
    char *ty_name;
    char *ty_getty;
    char *ty_type;
    int ty_status;
    char *ty_window;
    char *ty_comment;
};

#ifdef __cplusplus
extern "C" {
#endif
struct ttyent *getttyent(void);
struct ttyent *getttynam(const char *);
int setttyent(void);
int endttyent(void);
#ifdef __cplusplus
}
#endif

#endif /* _TTYENT_H_ */
