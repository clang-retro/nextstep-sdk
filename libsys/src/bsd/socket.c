/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/*
 * Socket calls of the 4.3BSD layer of the NeXTSTEP kernel.
 */
#include "../libsys.h"
#include <sys/socket.h>

/* Make a socket of the given domain, type and protocol. Return its
 * descriptor. */
int
socket(int domain, int type, int protocol)
{
    return (int)NX3(NX_SYS_socket, domain, type, protocol);
}

/* Make a pair of connected sockets. Put their descriptors in sv. */
int
socketpair(int domain, int type, int protocol, int sv[2])
{
    return (int)NX4(NX_SYS_socketpair, domain, type, protocol, sv);
}

/* Give the address addr to socket s. */
int
bind(int s, const struct sockaddr *addr, socklen_t len)
{
    return (int)NX3(NX_SYS_bind, s, addr, len);
}

/* Connect socket s to the address addr. */
int
connect(int s, const struct sockaddr *addr, socklen_t len)
{
    return (int)NX3(NX_SYS_connect, s, addr, len);
}

/* Let socket s accept connections. backlog is the maximum length of the
 * queue of waiting connections. */
int
listen(int s, int backlog)
{
    return (int)NX2(NX_SYS_listen, s, backlog);
}

/* Accept a connection on socket s. Return the descriptor of the new
 * socket, and put the address of the other end in addr. */
int
accept(int s, struct sockaddr *addr, socklen_t *len)
{
    return (int)NX3(NX_SYS_accept, s, addr, len);
}

/* Get the address of the other end of the connected socket s. */
int
getpeername(int s, struct sockaddr *addr, socklen_t *len)
{
    return (int)NX3(NX_SYS_getpeername, s, addr, len);
}

/* Get the address of socket s. */
int
getsockname(int s, struct sockaddr *addr, socklen_t *len)
{
    return (int)NX3(NX_SYS_getsockname, s, addr, len);
}

/* Get the value of option name at level on socket s. */
int
getsockopt(int s, int level, int name, void *val, socklen_t *len)
{
    return (int)NX5(NX_SYS_getsockopt, s, level, name, val, len);
}

/* Set the value of option name at level on socket s. */
int
setsockopt(int s, int level, int name, const void *val, socklen_t len)
{
    return (int)NX5(NX_SYS_setsockopt, s, level, name, val, len);
}

/* Send len bytes from buf on the connected socket s. */
ssize_t
send(int s, const void *buf, size_t len, int flags)
{
    return (ssize_t)NX4(NX_SYS_send, s, buf, len, flags);
}

/* Send len bytes from buf on socket s to the address to. */
ssize_t
sendto(int s, const void *buf, size_t len, int flags, const struct sockaddr *to,
       socklen_t tolen)
{
    return (ssize_t)NX6(NX_SYS_sendto, s, buf, len, flags, to, tolen);
}

/* Send the message msg on socket s. */
ssize_t
sendmsg(int s, const struct msghdr *msg, int flags)
{
    return (ssize_t)NX3(NX_SYS_sendmsg, s, msg, flags);
}

/* Receive up to len bytes into buf from the connected socket s. */
ssize_t
recv(int s, void *buf, size_t len, int flags)
{
    return (ssize_t)NX4(NX_SYS_recv, s, buf, len, flags);
}

/* Receive up to len bytes into buf from socket s. Put the address of the
 * sender in from. */
ssize_t
recvfrom(int s, void *buf, size_t len, int flags, struct sockaddr *from, socklen_t *fromlen)
{
    return (ssize_t)NX6(NX_SYS_recvfrom, s, buf, len, flags, from, fromlen);
}

/* Receive a message into msg from socket s. */
ssize_t
recvmsg(int s, struct msghdr *msg, int flags)
{
    return (ssize_t)NX3(NX_SYS_recvmsg, s, msg, flags);
}

/* Stop the reception (how = 0), the transmission (1) or both (2) on
 * socket s. */
int
shutdown(int s, int how)
{
    return (int)NX2(NX_SYS_shutdown, s, how);
}
