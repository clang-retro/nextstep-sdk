/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/*
 * poll for NeXTSTEP. The kernel has no poll call, so poll uses select.
 */
#include <errno.h>
#include <fcntl.h>
#include <poll.h>
#include <stddef.h>
#include <sys/select.h>
#include <sys/time.h>

/* Wait until one of the n descriptors in fds is ready for the events
 * that it asks for, or for timeout milliseconds (forever if timeout is
 * negative). Set revents of each entry. Return the number of ready
 * entries, 0 at timeout, or -1. A descriptor that is not open gets
 * POLLNVAL. */
int
poll(struct pollfd fds[], nfds_t n, int timeout)
{
    fd_set rd, wr, ex;
    struct timeval tv, *tvp = NULL;
    int maxfd = -1, ready = 0, r;
    nfds_t i;

    FD_ZERO(&rd);
    FD_ZERO(&wr);
    FD_ZERO(&ex);
    for (i = 0; i < n; i++) {
        int fd = fds[i].fd;
        fds[i].revents = 0;
        if (fd < 0)
            continue;
        if (fd >= FD_SETSIZE || fcntl(fd, F_GETFL) < 0) {
            fds[i].revents = POLLNVAL;
            ready++;
            continue;
        }
        if (fds[i].events & POLLIN)
            FD_SET(fd, &rd);
        if (fds[i].events & POLLOUT)
            FD_SET(fd, &wr);
        if (fds[i].events & POLLPRI)
            FD_SET(fd, &ex);
        if (fd > maxfd)
            maxfd = fd;
    }
    if (ready)
        return ready;
    if (timeout >= 0) {
        tv.tv_sec = timeout / 1000;
        tv.tv_usec = (timeout % 1000) * 1000;
        tvp = &tv;
    }
    r = select(maxfd + 1, &rd, &wr, &ex, tvp);
    if (r <= 0)
        return r;
    for (i = 0; i < n; i++) {
        int fd = fds[i].fd;
        if (fd < 0)
            continue;
        if (FD_ISSET(fd, &rd))
            fds[i].revents |= POLLIN;
        if (FD_ISSET(fd, &wr))
            fds[i].revents |= POLLOUT;
        if (FD_ISSET(fd, &ex))
            fds[i].revents |= POLLPRI;
        if (fds[i].revents)
            ready++;
    }
    return ready;
}
