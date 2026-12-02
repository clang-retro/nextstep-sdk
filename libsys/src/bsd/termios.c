/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/*
 * The POSIX terminal calls. The NeXTSTEP kernel has the termios ioctls
 * (TIOCGETA, TIOCSETA, TIOCSETAW, TIOCSETAF), but its structure and its
 * flag values are not picolibc's. These functions change each flag, each
 * control character and each speed between the two forms.
 */
#include "../libsys.h"
#include <termios.h>
#include <unistd.h>

/* The kernel termios structure (36 bytes). */
struct nx_termios {
    unsigned long c_iflag;
    unsigned long c_oflag;
    unsigned long c_cflag;
    unsigned long c_lflag;
    unsigned char c_cc[17];
    char c_ispeed;
    char c_ospeed;
};

#define NX_IOC(dir, len, n) ((unsigned long)(dir) | ((unsigned long)(len) << 16) | ('t' << 8) | (n))
#define NX_IOC_VOID 0x20000000UL
#define NX_IOC_OUT 0x40000000UL
#define NX_IOC_IN 0x80000000UL

#define NX_TIOCGETA NX_IOC(NX_IOC_OUT, sizeof(struct nx_termios), 19)
#define NX_TIOCSETA NX_IOC(NX_IOC_IN, sizeof(struct nx_termios), 20)
#define NX_TIOCSETAW NX_IOC(NX_IOC_IN, sizeof(struct nx_termios), 21)
#define NX_TIOCSETAF NX_IOC(NX_IOC_IN, sizeof(struct nx_termios), 22)
#define NX_TIOCFLUSH NX_IOC(NX_IOC_IN, sizeof(int), 16)
#define NX_TIOCDRAIN NX_IOC(NX_IOC_VOID, 0, 94)
#define NX_TIOCSTART NX_IOC(NX_IOC_VOID, 0, 110)
#define NX_TIOCSTOP NX_IOC(NX_IOC_VOID, 0, 111)
#define NX_TIOCSPGRP NX_IOC(NX_IOC_IN, sizeof(int), 118)
#define NX_TIOCGPGRP NX_IOC(NX_IOC_OUT, sizeof(int), 119)
#define NX_TIOCCBRK NX_IOC(NX_IOC_VOID, 0, 122)
#define NX_TIOCSBRK NX_IOC(NX_IOC_VOID, 0, 123)

/* The kernel's flush values for TIOCFLUSH (FREAD and FWRITE). */
#define NX_FREAD 1
#define NX_FWRITE 2

/* A picolibc flag and its kernel value. */
struct flag {
    unsigned int pico;
    unsigned long nx;
};

static const struct flag iflags[] = {{IGNBRK, 0x1},  {BRKINT, 0x2},  {IGNPAR, 0x4},  {PARMRK, 0x8},
                                     {INPCK, 0x10},  {ISTRIP, 0x20}, {INLCR, 0x40},  {IGNCR, 0x80},
                                     {ICRNL, 0x100}, {IXON, 0x200},  {IXOFF, 0x400}, {IXANY, 0x800},
                                     {0, 0}};

static const struct flag oflags[] = {{OPOST, 0x1}, {ONLCR, 0x2}, {0, 0}};

static const struct flag cflags[] = {
    {CSTOPB, 0x400},  {CREAD, 0x800}, {PARENB, 0x1000}, {PARODD, 0x2000}, {HUPCL, 0x4000},
    {CLOCAL, 0x8000}, {0, 0}};

static const struct flag lflags[] = {
    {ECHOE, 0x2}, {ECHOK, 0x4},   {ECHO, 0x8},          {ECHONL, 0x10},         {ICANON, 0x20},
    {ISIG, 0x40}, {IEXTEN, 0x80}, {TOSTOP, 0x00400000}, {NOFLSH, 0x80000000UL}, {0, 0}};

/* The picolibc index and the kernel index of each control character. */
static const unsigned char ccs[][2] = {{VEOF, 0},  {VEOL, 1},  {VERASE, 2}, {VKILL, 3},
                                       {VINTR, 4}, {VQUIT, 5}, {VSUSP, 6},  {VSTART, 7},
                                       {VSTOP, 8}, {VMIN, 9},  {VTIME, 10}};

/* The kernel speed codes 0 to 15. */
static const speed_t speeds[16] = {B0,   B50,   B75,   B110,  B134,  B150,  B200,   B300,
                                   B600, B1200, B1800, B2400, B4800, B9600, B19200, B38400};

/* Return the kernel value of the picolibc flags v. */
static unsigned long
to_nx(const struct flag *t, unsigned int v)
{
    unsigned long r = 0;

    for (; t->pico; t++)
        if (v & t->pico)
            r |= t->nx;
    return r;
}

/* Return the picolibc value of the kernel flags v. */
static unsigned int
from_nx(const struct flag *t, unsigned long v)
{
    unsigned int r = 0;

    for (; t->pico; t++)
        if (v & t->nx)
            r |= t->pico;
    return r;
}

/* Return the kernel speed code of speed s, or -1. */
static int
speed_code(speed_t s)
{
    int i;

    for (i = 0; i < 16; i++)
        if (speeds[i] == s)
            return i;
    return -1;
}

/* Get the terminal attributes of descriptor fd. */
int
tcgetattr(int fd, struct termios *t)
{
    struct nx_termios k;
    unsigned int cs;
    int i;

    if (NX3(NX_SYS_ioctl, fd, NX_TIOCGETA, &k) < 0)
        return -1;
    t->c_iflag = from_nx(iflags, k.c_iflag);
    t->c_oflag = from_nx(oflags, k.c_oflag);
    t->c_cflag = from_nx(cflags, k.c_cflag);
    cs = (k.c_cflag >> 8) & 3;
    t->c_cflag |= cs == 0 ? CS5 : cs == 1 ? CS6 : cs == 2 ? CS7 : CS8;
    t->c_lflag = from_nx(lflags, k.c_lflag);
    for (i = 0; i < NCCS; i++)
        t->c_cc[i] = 0;
    for (i = 0; i < (int)(sizeof(ccs) / sizeof(ccs[0])); i++)
        t->c_cc[ccs[i][0]] = k.c_cc[ccs[i][1]];
    t->c_ispeed = speeds[k.c_ispeed & 15];
    t->c_ospeed = speeds[k.c_ospeed & 15];
    return 0;
}

/* Set the terminal attributes of descriptor fd. when is TCSANOW,
 * TCSADRAIN or TCSAFLUSH. */
int
tcsetattr(int fd, int when, const struct termios *t)
{
    struct nx_termios k;
    unsigned long req;
    int i, is, os;

    switch (when) {
    case TCSANOW:
        req = NX_TIOCSETA;
        break;
    case TCSADRAIN:
        req = NX_TIOCSETAW;
        break;
    case TCSAFLUSH:
        req = NX_TIOCSETAF;
        break;
    default:
        errno = EINVAL;
        return -1;
    }
    is = speed_code(t->c_ispeed);
    os = speed_code(t->c_ospeed);
    if (is < 0 || os < 0) {
        errno = EINVAL;
        return -1;
    }
    /* Keep the kernel's own flags and characters that picolibc has not
     * got (for example VWERASE and ECHOCTL). */
    if (NX3(NX_SYS_ioctl, fd, NX_TIOCGETA, &k) < 0)
        return -1;
    k.c_iflag = (k.c_iflag & ~to_nx(iflags, ~0U)) | to_nx(iflags, t->c_iflag);
    k.c_oflag = (k.c_oflag & ~to_nx(oflags, ~0U)) | to_nx(oflags, t->c_oflag);
    k.c_cflag = (k.c_cflag & ~(to_nx(cflags, ~0U) | 0x300)) | to_nx(cflags, t->c_cflag);
    switch (t->c_cflag & CSIZE) {
    case CS5:
        break;
    case CS6:
        k.c_cflag |= 0x100;
        break;
    case CS7:
        k.c_cflag |= 0x200;
        break;
    default:
        k.c_cflag |= 0x300;
        break;
    }
    k.c_lflag = (k.c_lflag & ~to_nx(lflags, ~0U)) | to_nx(lflags, t->c_lflag);
    for (i = 0; i < (int)(sizeof(ccs) / sizeof(ccs[0])); i++)
        k.c_cc[ccs[i][1]] = t->c_cc[ccs[i][0]];
    k.c_ispeed = (char)is;
    k.c_ospeed = (char)os;
    return NX3(NX_SYS_ioctl, fd, req, &k) < 0 ? -1 : 0;
}

/* Return the input speed of t. */
speed_t
cfgetispeed(const struct termios *t)
{
    return t->c_ispeed;
}

/* Return the output speed of t. */
speed_t
cfgetospeed(const struct termios *t)
{
    return t->c_ospeed;
}

/* Set the input speed of t. Return -1 if the kernel has no such speed. */
int
cfsetispeed(struct termios *t, speed_t speed)
{
    if (speed_code(speed) < 0) {
        errno = EINVAL;
        return -1;
    }
    t->c_ispeed = speed;
    return 0;
}

/* Set the output speed of t. Return -1 if the kernel has no such speed. */
int
cfsetospeed(struct termios *t, speed_t speed)
{
    if (speed_code(speed) < 0) {
        errno = EINVAL;
        return -1;
    }
    t->c_ospeed = speed;
    return 0;
}

/* Set the input and the output speeds of t. */
int
cfsetspeed(struct termios *t, speed_t speed)
{
    if (cfsetispeed(t, speed) < 0)
        return -1;
    return cfsetospeed(t, speed);
}

/* Set t for raw input and output: no line editing, no echo, no signals,
 * 8-bit characters, and reads of one character. */
void
cfmakeraw(struct termios *t)
{
    t->c_iflag &= ~(IGNBRK | BRKINT | PARMRK | ISTRIP | INLCR | IGNCR | ICRNL | IXON);
    t->c_oflag &= ~OPOST;
    t->c_lflag &= ~(ECHO | ECHONL | ICANON | ISIG | IEXTEN);
    t->c_cflag &= ~(CSIZE | PARENB);
    t->c_cflag |= CS8;
    t->c_cc[VMIN] = 1;
    t->c_cc[VTIME] = 0;
}

/* Wait until all the output to fd is sent. */
int
tcdrain(int fd)
{
    return NX3(NX_SYS_ioctl, fd, NX_TIOCDRAIN, 0) < 0 ? -1 : 0;
}

/* Stop or start the output (TCOOFF, TCOON) or the input (TCIOFF,
 * TCION) of fd. */
int
tcflow(int fd, int action)
{
    struct termios t;
    unsigned char c;

    switch (action) {
    case TCOOFF:
        return NX3(NX_SYS_ioctl, fd, NX_TIOCSTOP, 0) < 0 ? -1 : 0;
    case TCOON:
        return NX3(NX_SYS_ioctl, fd, NX_TIOCSTART, 0) < 0 ? -1 : 0;
    case TCIOFF:
    case TCION:
        if (tcgetattr(fd, &t) < 0)
            return -1;
        c = t.c_cc[action == TCIOFF ? VSTOP : VSTART];
        return write(fd, &c, 1) == 1 ? 0 : -1;
    default:
        errno = EINVAL;
        return -1;
    }
}

/* Discard the input (TCIFLUSH), the output (TCOFLUSH) or both
 * (TCIOFLUSH) that wait on fd. */
int
tcflush(int fd, int queue)
{
    int what;

    switch (queue) {
    case TCIFLUSH:
        what = NX_FREAD;
        break;
    case TCOFLUSH:
        what = NX_FWRITE;
        break;
    case TCIOFLUSH:
        what = NX_FREAD | NX_FWRITE;
        break;
    default:
        errno = EINVAL;
        return -1;
    }
    return NX3(NX_SYS_ioctl, fd, NX_TIOCFLUSH, &what) < 0 ? -1 : 0;
}

/* Send a break on fd for about 0.4 seconds. */
int
tcsendbreak(int fd, int duration)
{
    (void)duration;
    if (NX3(NX_SYS_ioctl, fd, NX_TIOCSBRK, 0) < 0)
        return -1;
    (void)usleep(400000);
    return NX3(NX_SYS_ioctl, fd, NX_TIOCCBRK, 0) < 0 ? -1 : 0;
}

/* Return the foreground process group of the terminal fd. */
pid_t
tcgetpgrp(int fd)
{
    int pgrp;

    if (NX3(NX_SYS_ioctl, fd, NX_TIOCGPGRP, &pgrp) < 0)
        return -1;
    return pgrp;
}

/* Set the foreground process group of the terminal fd. */
int
tcsetpgrp(int fd, pid_t pgrp)
{
    int p = pgrp;

    return NX3(NX_SYS_ioctl, fd, NX_TIOCSPGRP, &p) < 0 ? -1 : 0;
}

/* The kernel window size structure. */
struct nx_winsize {
    unsigned short ws_row, ws_col, ws_xpixel, ws_ypixel;
};

#define NX_TIOCSWINSZ NX_IOC(NX_IOC_IN, sizeof(struct nx_winsize), 103)
#define NX_TIOCGWINSZ NX_IOC(NX_IOC_OUT, sizeof(struct nx_winsize), 104)

/* Get the window size of the terminal fd. */
int
tcgetwinsize(int fd, struct winsize *w)
{
    struct nx_winsize k;

    if (NX3(NX_SYS_ioctl, fd, NX_TIOCGWINSZ, &k) < 0)
        return -1;
    w->ws_row = k.ws_row;
    w->ws_col = k.ws_col;
    return 0;
}

/* Set the window size of the terminal fd. The pixel sizes do not
 * change. */
int
tcsetwinsize(int fd, const struct winsize *w)
{
    struct nx_winsize k;

    if (NX3(NX_SYS_ioctl, fd, NX_TIOCGWINSZ, &k) < 0)
        return -1;
    k.ws_row = w->ws_row;
    k.ws_col = w->ws_col;
    return NX3(NX_SYS_ioctl, fd, NX_TIOCSWINSZ, &k) < 0 ? -1 : 0;
}

/* The 4.3BSD terminal settings (sgtty). */
struct sgttyb;

#define NX_TIOCGETP NX_IOC(NX_IOC_OUT, 6, 8)
#define NX_TIOCSETP NX_IOC(NX_IOC_IN, 6, 9)

/* Get the 4.3BSD terminal settings of fd (TIOCGETP). */
int
gtty(int fd, struct sgttyb *buf)
{
    return NX3(NX_SYS_ioctl, fd, NX_TIOCGETP, buf) < 0 ? -1 : 0;
}

/* Set the 4.3BSD terminal settings of fd (TIOCSETP). */
int
stty(int fd, const struct sgttyb *buf)
{
    return NX3(NX_SYS_ioctl, fd, NX_TIOCSETP, buf) < 0 ? -1 : 0;
}
