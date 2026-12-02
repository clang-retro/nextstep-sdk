/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/* Control calls for devices (NeXTSTEP SDK). The numbers are the numbers
 * of the NeXTSTEP kernel. They replace picolibc's numbers. */
#ifndef _SYS_IOCTL_H_
#define _SYS_IOCTL_H_

#include <sys/termios.h> /* struct winsize */

/* An ioctl number has the size of the parameter in bits 16-22 and the
 * direction in bits 29-31. */
#define IOCPARM_MASK 0x7f
#define IOC_VOID 0x20000000UL
#define IOC_OUT 0x40000000UL
#define IOC_IN 0x80000000UL
#define IOC_INOUT (IOC_IN | IOC_OUT)
#define _IO(x, y) (IOC_VOID | ((unsigned long)(x) << 8) | (y))
#define _IOR(x, y, t)                                                                              \
    (IOC_OUT | (((unsigned long)sizeof(t) & IOCPARM_MASK) << 16) | ((unsigned long)(x) << 8) | (y))
#define _IOW(x, y, t)                                                                              \
    (IOC_IN | (((unsigned long)sizeof(t) & IOCPARM_MASK) << 16) | ((unsigned long)(x) << 8) | (y))
#define _IOWR(x, y, t)                                                                             \
    (IOC_INOUT | (((unsigned long)sizeof(t) & IOCPARM_MASK) << 16) | ((unsigned long)(x) << 8) |   \
     (y))

#ifndef _SGTTYB_
#define _SGTTYB_
/* The basic modes of a terminal (4.3BSD). */
struct sgttyb {
    char sg_ispeed;
    char sg_ospeed;
    char sg_erase;
    char sg_kill;
    short sg_flags;
};
/* The special characters of a terminal (4.3BSD). */
struct tchars {
    char t_intrc;
    char t_quitc;
    char t_startc;
    char t_stopc;
    char t_eofc;
    char t_brkc;
};
/* The local special characters of a terminal (4.3BSD). */
struct ltchars {
    char t_suspc;
    char t_dsuspc;
    char t_rprntc;
    char t_flushc;
    char t_werasc;
    char t_lnextc;
};
#endif

/* The size of a terminal (Sun name). */
struct ttysize {
    unsigned short ts_lines;
    unsigned short ts_cols;
    unsigned short ts_xxx;
    unsigned short ts_yyy;
};

/* Terminal calls. */
#define TIOCGETD _IOR('t', 0, int)            /* get the line discipline */
#define TIOCSETD _IOW('t', 1, int)            /* set the line discipline */
#define TIOCHPCL _IO('t', 2)                  /* hang up at the last close */
#define TIOCMODG _IOR('t', 3, int)            /* get the modem state */
#define TIOCMODS _IOW('t', 4, int)            /* set the modem state */
#define TIOCGETP _IOR('t', 8, struct sgttyb)  /* get the basic modes */
#define TIOCSETP _IOW('t', 9, struct sgttyb)  /* set the basic modes */
#define TIOCSETN _IOW('t', 10, struct sgttyb) /* set them, do not flush */
#define TIOCEXCL _IO('t', 13)                 /* exclusive use */
#define TIOCNXCL _IO('t', 14)                 /* no exclusive use */
#define TIOCFLUSH _IOW('t', 16, int)          /* flush the buffers */
#define TIOCSETC _IOW('t', 17, struct tchars) /* set the special characters */
#define TIOCGETC _IOR('t', 18, struct tchars) /* get the special characters */
#define TIOCDRAIN _IO('t', 94)                /* wait for the output */
#define TIOCSIG _IO('t', 95)
#define TIOCGSTATE _IOR('t', 96, int)
#define TIOCEXT _IOW('t', 97, int)
#define TIOCCONS _IO('t', 98) /* get the console output */
#define TIOCUCNTL _IOW('t', 102, int)
/* The kernel's struct winsize has 8 bytes. picolibc's struct winsize has
 * 4 bytes (no pixel sizes). ioctl changes between the two. */
#define TIOCSWINSZ _IOW('t', 103, struct ttysize) /* set the window size */
#define TIOCGWINSZ _IOR('t', 104, struct ttysize) /* get the window size */
#define TIOCSSIZE TIOCSWINSZ
#define TIOCGSIZE TIOCGWINSZ
#define TIOCSCONS _IO('t', 104)
#define TIOCREMOTE _IOW('t', 105, int)
#define TIOCMGET _IOR('t', 106, int)            /* get the modem bits */
#define TIOCMBIC _IOW('t', 107, int)            /* clear modem bits */
#define TIOCMBIS _IOW('t', 108, int)            /* set modem bits */
#define TIOCMSET _IOW('t', 109, int)            /* set all the modem bits */
#define TIOCSTART _IO('t', 110)                 /* start the output */
#define TIOCSTOP _IO('t', 111)                  /* stop the output */
#define TIOCPKT _IOW('t', 112, int)             /* packet mode of a pseudo terminal */
#define TIOCNOTTY _IO('t', 113)                 /* remove the control terminal */
#define TIOCSTI _IOW('t', 114, char)            /* put a character in the input */
#define TIOCOUTQ _IOR('t', 115, int)            /* the size of the output queue */
#define TIOCGLTC _IOR('t', 116, struct ltchars) /* get the local characters */
#define TIOCSLTC _IOW('t', 117, struct ltchars) /* set the local characters */
#define TIOCSPGRP _IOW('t', 118, int)           /* set the process group */
#define TIOCGPGRP _IOR('t', 119, int)           /* get the process group */
#define TIOCCDTR _IO('t', 120)                  /* clear DTR */
#define TIOCSDTR _IO('t', 121)                  /* set DTR */
#define TIOCCBRK _IO('t', 122)                  /* stop the break */
#define TIOCSBRK _IO('t', 123)                  /* start a break */
#define TIOCLGET _IOR('t', 124, int)            /* get the local modes */
#define TIOCLSET _IOW('t', 125, int)            /* set the local modes */
#define TIOCLBIC _IOW('t', 126, int)            /* clear local mode bits */
#define TIOCLBIS _IOW('t', 127, int)            /* set local mode bits */

/* Modem bits. */
#define TIOCM_LE 0001
#define TIOCM_DTR 0002
#define TIOCM_RTS 0004
#define TIOCM_ST 0010
#define TIOCM_SR 0020
#define TIOCM_CTS 0040
#define TIOCM_CAR 0100
#define TIOCM_CD TIOCM_CAR
#define TIOCM_RNG 0200
#define TIOCM_RI TIOCM_RNG
#define TIOCM_DSR 0400

/* Packet mode bits. */
#define TIOCPKT_DATA 0x00
#define TIOCPKT_FLUSHREAD 0x01
#define TIOCPKT_FLUSHWRITE 0x02
#define TIOCPKT_STOP 0x04
#define TIOCPKT_START 0x08
#define TIOCPKT_NOSTOP 0x10
#define TIOCPKT_DOSTOP 0x20
#define TIOCPKT_IOCTL 0x40

/* Line disciplines. */
#define OTTYDISC 0
#define NETLDISC 1
#define NTTYDISC 2
#define TABLDISC 3
#define SLIPDISC 4

/* File calls. */
#define FIOCLEX _IO('f', 1)  /* close at exec */
#define FIONCLEX _IO('f', 2) /* do not close at exec */
#define FIOCDIROK _IOW('f', 104, int)
#define FIOCNOSPC _IOWR('f', 106, int)
#define FIOCNOSPC_SAME 0
#define FIOCNOSPC_ERROR 1
#define FIOCNOSPC_PAUSE 2
#define FIOGETOWN _IOR('f', 123, int) /* get the owner */
#define FIOSETOWN _IOW('f', 124, int) /* set the owner */
#define FIOASYNC _IOW('f', 125, int)  /* asynchronous I/O */
#define FIONBIO _IOW('f', 126, int)   /* non-blocking I/O */
#define FIONREAD _IOR('f', 127, int)  /* the number of bytes to read */

#ifdef __cplusplus
extern "C" {
#endif
int ioctl(int fd, unsigned long op, void *param);
#ifdef __cplusplus
}
#endif

#endif /* _SYS_IOCTL_H_ */
