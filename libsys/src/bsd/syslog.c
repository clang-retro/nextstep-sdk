/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/*
 * The system log. Each message goes as a datagram "<PRI>IDENT[PID]: TEXT"
 * to the UNIX domain socket /dev/log, which syslogd reads (4.3BSD). If
 * that fails and LOG_CONS is set, the message goes to /dev/console.
 */
#include <errno.h>
#include <fcntl.h>
#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/un.h>
#include <syslog.h>
#include <time.h>
#include <unistd.h>

static int log_fd = -1;
static const char *log_ident = "syslog";
static int log_opt;
static int log_fac = LOG_USER;
static int log_mask = 0xff;

/* Open the socket to syslogd. */
static void
connect_log(void)
{
    if (log_fd >= 0)
        return;
    log_fd = socket(AF_UNIX, SOCK_DGRAM, 0);
    if (log_fd < 0)
        return;
    fcntl(log_fd, F_SETFD, 1);
}

/* Set the identity, the options and the default facility of the log
 * messages. */
void
openlog(const char *ident, int opt, int fac)
{
    if (ident)
        log_ident = ident;
    log_opt = opt;
    if (fac && !(fac & ~LOG_FACMASK))
        log_fac = fac;
    if (opt & LOG_NDELAY)
        connect_log();
}

/* Close the socket to syslogd. */
void
closelog(void)
{
    if (log_fd >= 0)
        close(log_fd);
    log_fd = -1;
}

/* Set the mask of the priorities to log. Return the old mask. A mask of
 * zero does not change it. */
int
setlogmask(int mask)
{
    int old = log_mask;
    if (mask)
        log_mask = mask;
    return old;
}

/* Send a log message with priority pri. The format is that of printf,
 * and "%m" gives the message for errno. */
void
vsyslog(int pri, const char *fmt, va_list ap)
{
    char msg[1024], fmt2[512];
    int saved = errno;
    if (!(LOG_MASK(LOG_PRI(pri)) & log_mask))
        return;
    if (!(pri & LOG_FACMASK))
        pri |= log_fac;

    /* Replace each "%m" with the error message. */
    size_t o = 0;
    for (const char *f = fmt; *f && o < sizeof fmt2 - 1; f++) {
        if (f[0] == '%' && f[1] == 'm') {
            const char *e = strerror(saved);
            while (*e && o < sizeof fmt2 - 1)
                fmt2[o++] = *e++;
            f++;
        } else if (f[0] == '%' && f[1] == '%') {
            fmt2[o++] = *f++;
            if (o < sizeof fmt2 - 1)
                fmt2[o++] = *f;
        } else {
            fmt2[o++] = *f;
        }
    }
    fmt2[o] = '\0';

    int n = snprintf(msg, sizeof msg, "<%d>", pri);
    int head = n;
    time_t now = time(NULL);
    char tbuf[32];
    strftime(tbuf, sizeof tbuf, "%b %e %H:%M:%S ", localtime(&now));
    n += snprintf(msg + n, sizeof msg - n, "%s%s", tbuf, log_ident);
    if (log_opt & LOG_PID)
        n += snprintf(msg + n, sizeof msg - n, "[%d]", (int)getpid());
    n += snprintf(msg + n, sizeof msg - n, ": ");
    if (n < (int)sizeof msg)
        n += vsnprintf(msg + n, sizeof msg - n, fmt2, ap);
    if (n >= (int)sizeof msg)
        n = sizeof msg - 1;

    connect_log();
    struct sockaddr_un sun;
    memset(&sun, 0, sizeof sun);
    sun.sun_family = AF_UNIX;
    strcpy(sun.sun_path, "/dev/log");
    if (log_fd >= 0 &&
        sendto(log_fd, msg, n, 0, (struct sockaddr *)&sun,
               sizeof sun.sun_family + strlen(sun.sun_path)) >= 0) {
        errno = saved;
        return;
    }
    if (log_opt & LOG_CONS) {
        int fd = open("/dev/console", O_WRONLY | O_NOCTTY);
        if (fd >= 0) {
            write(fd, msg + head, n - head);
            write(fd, "\r\n", 2);
            close(fd);
        }
    }
    errno = saved;
}

/* Send a log message with priority pri. */
void
syslog(int pri, const char *fmt, ...)
{
    va_list ap;
    va_start(ap, fmt);
    vsyslog(pri, fmt, ap);
    va_end(ap);
}
