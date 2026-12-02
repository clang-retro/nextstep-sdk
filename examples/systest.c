/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/*
 * Checks libsys, the NeXTSTEP system layer of the SDK: BSD calls with two
 * results, descriptors, pipes, directories, the current directory,
 * internet addresses, the network data base, sigsetjmp and NeXT's C
 * library additions. Prints one line per failure and a summary.
 */
#include <arpa/inet.h>
#include <dirent.h>
#include <fcntl.h>
#include <netdb.h>
#include <setjmp.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/stat.h>
#include <unistd.h>

char *strcpyn(char *, const char *, int);
void insque(void *, void *);
void remque(void *);
char *re_comp(const char *);
int re_exec(const char *);
extern const char *sys_errlist[];
extern int sys_nerr;

static int failures, checks;
#define CHECK(c)                                                   \
    do {                                                           \
        ++checks;                                                  \
        if (!(c)) {                                                \
            ++failures;                                            \
            printf("FAIL line %d: %s\n", __LINE__, #c);            \
        }                                                          \
    } while (0)

struct q {
    struct q *next, *prev;
    int v;
};

/* Run the checks and print the summary. Return the number of failures. */
int
main(void)
{
    /* Calls that give two results. */
    CHECK(getppid() > 0);
    CHECK(getuid() == geteuid() || getuid() != (uid_t)-1);
    CHECK(getgid() != (gid_t)-1 && getegid() != (gid_t)-1);

    /* Descriptors and pipes. */
    int fds[2];
    CHECK(pipe(fds) == 0);
    CHECK(write(fds[1], "pipe", 4) == 4);
    char buf[64] = { 0 };
    CHECK(read(fds[0], buf, sizeof buf) == 4 && !memcmp(buf, "pipe", 4));
    int d = dup(fds[1]);
    CHECK(d > 2);
    CHECK(dup2(fds[1], 20) == 20);
    close(d);
    close(20);
    close(fds[0]);
    close(fds[1]);
    CHECK(getdtablesize() >= 64);
    CHECK(getpagesize() >= 4096);

    /* The host name. */
    CHECK(gethostname(buf, sizeof buf) == 0 && buf[0]);

    /* Directories: make one with two files and read it back. */
    mkdir("systest.dir", 0755);
    close(open("systest.dir/a", O_CREAT | O_WRONLY, 0644));
    close(open("systest.dir/b", O_CREAT | O_WRONLY, 0644));
    DIR *dir = opendir("systest.dir");
    CHECK(dir != NULL);
    int seen = 0;
    long pos = -1;
    struct dirent *e;
    while (dir && (e = readdir(dir))) {
        if (!strcmp(e->d_name, "a")) {
            seen |= 1;
            pos = telldir(dir);
        }
        if (!strcmp(e->d_name, "b"))
            seen |= 2;
    }
    CHECK(seen == 3);
    if (dir) {
        rewinddir(dir);
        CHECK(readdir(dir) != NULL);
        closedir(dir);
    }
    (void)pos;
    struct dirent **list;
    int n = scandir("systest.dir", &list, NULL, alphasort);
    CHECK(n == 4 && !strcmp(list[2]->d_name, "a") && !strcmp(list[3]->d_name, "b"));
    unlink("systest.dir/a");
    unlink("systest.dir/b");
    rmdir("systest.dir");

    /* The current directory. */
    char cwd[1024];
    CHECK(getcwd(cwd, sizeof cwd) && cwd[0] == '/');

    /* Internet addresses. */
    struct in_addr a;
    CHECK(inet_aton("192.168.1.2", &a) && ntohl(a.s_addr) == 0xc0a80102);
    CHECK(!strcmp(inet_ntoa(a), "192.168.1.2"));
    CHECK(inet_addr("10.1") == htonl(0x0a000001));
    CHECK(inet_addr("bad") == INADDR_NONE);
    CHECK(inet_netof(a) == 0xc0a801 && inet_lnaof(a) == 2);
    CHECK(inet_makeaddr(10, 5).s_addr == htonl(0x0a000005));
    CHECK(htons(0x1234) == ntohs(0x1234));
    struct hostent *h = gethostbyname("127.0.0.1");
    CHECK(h && h->h_length == 4 && ntohl(*(unsigned long *)h->h_addr) == 0x7f000001);

    /* sigsetjmp and siglongjmp (the functions, not the macros). */
#undef sigsetjmp
#undef siglongjmp
    int sigsetjmp(sigjmp_buf, int);
    void siglongjmp(sigjmp_buf, int);
    static sigjmp_buf jb;
    static volatile int jumps;
    if (sigsetjmp(jb, 1) == 0) {
        jumps++;
        siglongjmp(jb, 7);
    }
    CHECK(jumps == 1);

    /* NeXT's C library additions. */
    strcpyn(buf, "abcdef", 3);
    CHECK(!memcmp(buf, "abc", 3));
    struct q head = { 0 }, x = { 0 };
    insque(&head, NULL);
    insque(&x, &head);
    CHECK(head.next == &x && x.prev == &head);
    remque(&x);
    CHECK(head.next == NULL);
    CHECK(re_comp("^ab*c$") == NULL && re_exec("abbbc") == 1 && re_exec("ac") == 1 &&
          re_exec("abd") == 0);
    CHECK(sys_nerr > 34 && sys_errlist[2] && sys_errlist[2][0]);

    printf("systest: %d checks, %d failures\n", checks, failures);
    return failures;
}
