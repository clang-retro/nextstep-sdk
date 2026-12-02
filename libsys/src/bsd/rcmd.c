/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/*
 * The remote shell functions of 4.3BSD: rresvport, rcmd, rexec and
 * ruserok.
 *
 * rcmd and rexec connect to the server, send the port of a second
 * connection for the standard error (or "0"), the user names or the
 * password, and the command, each with a null at the end. The server
 * answers one byte: 0 if all is correct, else 1 and a message.
 */
#include <arpa/inet.h>
#include <errno.h>
#include <netdb.h>
#include <netinet/in.h>
#include <pwd.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

#define IPPORT_RESERVED 1024

/* Make a TCP socket that is bound to a reserved port, from *alport
 * down to 512. Put the port in *alport. Return the socket, or -1. */
int
rresvport(int *alport)
{
    struct sockaddr_in sin;
    int s = socket(AF_INET, SOCK_STREAM, 0);

    if (s < 0)
        return -1;
    memset(&sin, 0, sizeof(sin));
    sin.sin_family = AF_INET;
    sin.sin_addr.s_addr = INADDR_ANY;
    for (;;) {
        sin.sin_port = htons((unsigned short)*alport);
        if (bind(s, (struct sockaddr *)&sin, sizeof(sin)) == 0)
            return s;
        if (errno != EADDRINUSE) {
            close(s);
            return -1;
        }
        (*alport)--;
        if (*alport == IPPORT_RESERVED / 2) {
            close(s);
            errno = EAGAIN;
            return -1;
        }
    }
}

/* Write the string s and its null to fd. Return 0, or -1. */
static int
put_string(int fd, const char *s)
{
    size_t n = strlen(s) + 1;

    return write(fd, s, n) == (ssize_t)n ? 0 : -1;
}

/* Read the answer byte of the server. Copy a message to the standard
 * error. Return 0 if the server accepted the command, else -1. */
static int
get_answer(int s)
{
    char c;

    if (read(s, &c, 1) != 1) {
        perror("rcmd: read");
        return -1;
    }
    if (c == 0)
        return 0;
    while (read(s, &c, 1) == 1) {
        (void)write(2, &c, 1);
        if (c == '\n')
            break;
    }
    return -1;
}

/* Connect to port of the host *ahost with socket s. Put the official name
 * of the host in *ahost. Return 0, or -1. */
static int
connect_host(int s, char **ahost, int port)
{
    struct hostent *hp = gethostbyname(*ahost);
    struct sockaddr_in sin;

    if (hp == NULL) {
        fprintf(stderr, "%s: unknown host\n", *ahost);
        return -1;
    }
    *ahost = hp->h_name;
    memset(&sin, 0, sizeof(sin));
    sin.sin_family = (unsigned short)hp->h_addrtype;
    memcpy(&sin.sin_addr, hp->h_addr, (size_t)hp->h_length);
    sin.sin_port = (unsigned short)port;
    if (connect(s, (struct sockaddr *)&sin, sizeof(sin)) < 0) {
        perror(hp->h_name);
        return -1;
    }
    return 0;
}

/* Make the second connection for the standard error: listen on socket
 * l, tell the server its port (as text) on socket s, and accept the
 * server's connection. If reserved is set, the server must use a
 * reserved port. Return the new socket, or -1. */
static int
error_channel(int s, int l, int port, int reserved)
{
    char num[16];
    struct sockaddr_in from;
    int len = sizeof(from), s2;

    listen(l, 1);
    snprintf(num, sizeof(num), "%d", port);
    if (put_string(s, num) < 0)
        return -1;
    s2 = accept(l, (struct sockaddr *)&from, (void *)&len);
    if (s2 < 0)
        return -1;
    if (reserved &&
        (ntohs(from.sin_port) >= IPPORT_RESERVED || ntohs(from.sin_port) < IPPORT_RESERVED / 2)) {
        fprintf(stderr, "socket: protocol failure in circuit setup\n");
        close(s2);
        return -1;
    }
    return s2;
}

/* Run cmd on the host *ahost as the user remuser with the remote shell
 * server at port rport (network order). The caller must be the super
 * user (rcmd uses reserved ports). If fd2p is not NULL, *fd2p gets a
 * second connection for the standard error. Return the socket of the
 * command, or -1. */
int
rcmd(char **ahost, unsigned short rport, const char *locuser, const char *remuser, const char *cmd,
     int *fd2p)
{
    int lport = IPPORT_RESERVED - 1, s, l = -1;

    s = rresvport(&lport);
    if (s < 0)
        return -1;
    if (connect_host(s, ahost, rport) < 0)
        goto bad;
    if (fd2p == NULL) {
        if (put_string(s, "") < 0)
            goto bad;
    } else {
        int lport2 = lport - 1;

        l = rresvport(&lport2);
        if (l < 0)
            goto bad;
        *fd2p = error_channel(s, l, lport2, 1);
        close(l);
        if (*fd2p < 0)
            goto bad;
    }
    if (put_string(s, locuser) < 0 || put_string(s, remuser) < 0 || put_string(s, cmd) < 0 ||
        get_answer(s) < 0) {
        if (fd2p)
            close(*fd2p);
        goto bad;
    }
    return s;
bad:
    close(s);
    return -1;
}

/* Run cmd on the host *ahost with the remote execution server at port
 * rport (network order), as the user name with the password pass. If
 * name or pass is NULL, the function asks for it. If fd2p is not NULL,
 * *fd2p gets a second connection for the standard error. Return the
 * socket of the command, or -1. */
int
rexec(char **ahost, int rport, const char *name, const char *pass, const char *cmd, int *fd2p)
{
    char line[64];
    struct sockaddr_in sin;
    int s, l, len;

    if (name == NULL) {
        fprintf(stderr, "Name (%s): ", *ahost);
        if (fgets(line, sizeof(line), stdin) == NULL)
            return -1;
        line[strcspn(line, "\n")] = 0;
        name = line;
    }
    if (pass == NULL)
        pass = getpass("Password: ");
    s = socket(AF_INET, SOCK_STREAM, 0);
    if (s < 0)
        return -1;
    if (connect_host(s, ahost, rport) < 0)
        goto bad;
    if (fd2p == NULL) {
        if (put_string(s, "0") < 0)
            goto bad;
    } else {
        l = socket(AF_INET, SOCK_STREAM, 0);
        if (l < 0)
            goto bad;
        memset(&sin, 0, sizeof(sin));
        sin.sin_family = AF_INET;
        len = sizeof(sin);
        if (bind(l, (struct sockaddr *)&sin, sizeof(sin)) < 0 ||
            getsockname(l, (struct sockaddr *)&sin, (void *)&len) < 0) {
            close(l);
            goto bad;
        }
        *fd2p = error_channel(s, l, ntohs(sin.sin_port), 0);
        close(l);
        if (*fd2p < 0)
            goto bad;
    }
    if (put_string(s, name) < 0 || put_string(s, pass) < 0 || put_string(s, cmd) < 0 ||
        get_answer(s) < 0) {
        if (fd2p)
            close(*fd2p);
        goto bad;
    }
    return s;
bad:
    close(s);
    return -1;
}

/* Return 1 if the file f has a line "host" or "host user" that allows
 * rhost and ruser, with the user name luser when the line has only a
 * host. */
static int
check_file(FILE *f, const char *rhost, const char *ruser, const char *luser)
{
    char line[256];

    while (fgets(line, sizeof(line), f)) {
        char *host = strtok(line, " \t\n");
        char *user = strtok(NULL, " \t\n");

        if (host == NULL || host[0] == '#')
            continue;
        if (strcasecmp(host, rhost) != 0) {
            /* Compare also the short host name. */
            size_t n = strlen(host);

            if (strncasecmp(host, rhost, n) != 0 || rhost[n] != '.')
                continue;
        }
        if (strcmp(user ? user : luser, ruser) == 0)
            return 1;
    }
    return 0;
}

/* Return 0 if the remote user ruser on the host rhost can use the local
 * account luser without a password: a line in /etc/hosts.equiv (not for
 * the super user) or in ~luser/.rhosts allows it. Else return -1. */
int
ruserok(const char *rhost, int superuser, const char *ruser, const char *luser)
{
    char path[1024];
    struct passwd *pw;
    FILE *f;
    int ok = 0;

    if (!superuser && (f = fopen("/etc/hosts.equiv", "r")) != NULL) {
        ok = check_file(f, rhost, ruser, luser);
        fclose(f);
        if (ok)
            return 0;
    }
    pw = getpwnam(luser);
    if (pw == NULL)
        return -1;
    snprintf(path, sizeof(path), "%s/.rhosts", pw->pw_dir);
    f = fopen(path, "r");
    if (f == NULL)
        return -1;
    ok = check_file(f, rhost, ruser, luser);
    fclose(f);
    return ok ? 0 : -1;
}
