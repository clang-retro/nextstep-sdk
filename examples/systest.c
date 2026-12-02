/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/*
 * Checks libsys, the NeXTSTEP system layer of the SDK: BSD calls with two
 * results, descriptors, pipes, directories, the current directory,
 * internet addresses, the network data base, sigsetjmp, the kernel
 * signals, the terminal calls, the random number state, crypt and DES,
 * the resolver, the clocks, poll and NeXT's C library additions. Prints one line per failure and a
 * summary.
 */
#include <arpa/inet.h>
#include <arpa/nameser.h>
#include <des_crypt.h>
#include <dirent.h>
#include <errno.h>
#include <exportent.h>
#include <fcntl.h>
#include <mach-o/getsect.h>
#include <monitor.h>
#include <netdb.h>
#include <poll.h>
#include <resolv.h>
#include <setjmp.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ioctl.h>
#include <sys/resource.h>
#include <sys/signal.h>
#include <sys/socket.h>
#include <sys/stat.h>
#include <sys/vlimit.h>
#include <termios.h>
#include <time.h>
#include <unistd.h>

char *strcpyn(char *, const char *, int);
void insque(void *, void *);
void remque(void *);
char *re_comp(const char *);
int re_exec(const char *);
char *crypt(const char *, const char *);
int tputs(const char *, int, int (*)(int));
extern char *Def_term;
extern const char *sys_errlist[];
extern int sys_nerr;

static int failures, checks;
#define CHECK(c)                                                                                   \
    do {                                                                                           \
        ++checks;                                                                                  \
        if (!(c)) {                                                                                \
            ++failures;                                                                            \
            printf("FAIL line %d: %s\n", __LINE__, #c);                                            \
        }                                                                                          \
    } while (0)

struct q {
    struct q *next, *prev;
    int v;
};

static volatile int caught, caught_sig, blocked_in_handler, info_signo;

/* Count a signal and keep the signal mask that the handler sees. */
static void
on_signal(int sig)
{
    caught++;
    caught_sig = sig;
    blocked_in_handler = sigblock(0);
}

/* Keep the signal number from the siginfo of a sigaction handler. */
static void
on_info(int sig, siginfo_t *info, void *ctx)
{
    (void)ctx;
    caught++;
    info_signo = info->si_signo == sig ? sig : -1;
}

/* Check the kernel signals: sigvec, signal, sigaction, the masks,
 * sigpending and sigsuspend. */
static void
check_signals(void)
{
    struct sigvec v = {on_signal, sigmask(SIGUSR2), 0}, ov;
    struct sigaction a, oa;
    sigset_t set, pend;
    long x = 12345, y = 678;

    caught = 0;
    CHECK(signal(SIGUSR1, on_signal) == SIG_DFL);
    CHECK(raise(SIGUSR1) == 0 && caught == 1 && caught_sig == SIGUSR1);
    CHECK(x * y == 12345L * 678); /* the registers came back */
    CHECK(sigvec(SIGUSR1, &v, &ov) == 0 && ov.sv_handler == on_signal);
    CHECK(kill(getpid(), SIGUSR1) == 0 && caught == 2);
    CHECK((blocked_in_handler & (sigmask(SIGUSR1) | sigmask(SIGUSR2))) ==
          (sigmask(SIGUSR1) | sigmask(SIGUSR2)));
    CHECK((sigblock(0) & sigmask(SIGUSR1)) == 0);

    /* A blocked signal waits until the program unblocks it. */
    sigemptyset(&set);
    sigaddset(&set, SIGUSR1);
    CHECK(sigprocmask(SIG_BLOCK, &set, NULL) == 0);
    raise(SIGUSR1);
    CHECK(caught == 2);
    CHECK(sigpending(&pend) == 0 && sigismember(&pend, SIGUSR1));
    CHECK(sigprocmask(SIG_UNBLOCK, &set, NULL) == 0 && caught == 3);

    /* sigsuspend returns after the handler, with the old mask. */
    sigprocmask(SIG_BLOCK, &set, NULL);
    raise(SIGUSR1);
    sigemptyset(&pend);
    CHECK(sigsuspend(&pend) == -1 && errno == EINTR && caught == 4);
    CHECK(sigprocmask(SIG_SETMASK, NULL, &pend) == 0 && sigismember(&pend, SIGUSR1));
    sigprocmask(SIG_UNBLOCK, &set, NULL);

    /* sigaction with SA_SIGINFO and SA_RESETHAND. */
    memset(&a, 0, sizeof(a));
    a.sa_sigaction = on_info;
    a.sa_flags = SA_SIGINFO | SA_RESETHAND;
    CHECK(sigaction(SIGUSR2, &a, NULL) == 0);
    CHECK(raise(SIGUSR2) == 0 && caught == 5 && info_signo == SIGUSR2);
    CHECK(sigaction(SIGUSR2, NULL, &oa) == 0 && oa.sa_handler == SIG_DFL);

    /* An ignored signal does nothing. */
    CHECK(signal(SIGUSR1, SIG_IGN) == on_signal);
    CHECK(raise(SIGUSR1) == 0 && caught == 5);
    CHECK(sigvec(SIGKILL, &v, NULL) == -1 && errno == EINVAL);
    signal(SIGUSR1, SIG_DFL);
}

int ioctl(int, unsigned long, void *);
void cfmakeraw(struct termios *);
int cfsetspeed(struct termios *, speed_t);
struct sgttyb;
int gtty(int, struct sgttyb *);

/* The kernel termios structure, to examine the values that the kernel
 * gets. */
struct nx_termios {
    unsigned long iflag, oflag, cflag, lflag;
    unsigned char cc[17];
    char ispeed, ospeed;
};

/* Check the terminal calls. nextstep-run.py gives an emulated terminal
 * for /dev/nextstep-run-tty; on other systems only the error checks
 * run. */
static void
check_terminal(void)
{
    struct termios t;
    struct nx_termios k;
    struct winsize w;
    int fds[2], fd;

    CHECK(pipe(fds) == 0);
    CHECK(tcgetattr(fds[0], &t) == -1 && errno == ENOTTY);
    close(fds[0]);
    close(fds[1]);
    fd = open("/dev/nextstep-run-tty", O_RDWR);
    if (fd < 0)
        return;
    CHECK(tcgetattr(fd, &t) == 0);
    CHECK((t.c_lflag & (ICANON | ECHO | ISIG)) == (ICANON | ECHO | ISIG));
    CHECK((t.c_iflag & ICRNL) && (t.c_oflag & ONLCR) && (t.c_cflag & CSIZE) == CS8);
    CHECK(t.c_cc[VINTR] == 3 && t.c_cc[VEOF] == 4 && t.c_cc[VMIN] == 1);
    CHECK(cfgetispeed(&t) == B9600 && cfgetospeed(&t) == B9600);
    cfmakeraw(&t);
    CHECK(cfsetspeed(&t, B19200) == 0 && cfsetospeed(&t, 12345) == -1);
    CHECK(tcsetattr(fd, TCSAFLUSH, &t) == 0);
    CHECK(ioctl(fd, 0x40247413UL, &k) == 0); /* TIOCGETA */
    CHECK((k.lflag & 0x68) == 0 && (k.iflag & 0x100) == 0 && (k.cflag & 0x300) == 0x300);
    CHECK(k.cc[9] == 1 && k.cc[4] == 3 && k.cc[11] == 0x17 && k.ispeed == 14);
    CHECK(tcgetattr(fd, &t) == 0 && !(t.c_lflag & ICANON) && cfgetospeed(&t) == B19200);
    CHECK(tcsetattr(fd, 9, &t) == -1 && errno == EINVAL);
    CHECK(tcflush(fd, TCIOFLUSH) == 0 && tcdrain(fd) == 0 && tcflow(fd, TCOOFF) == 0);
    CHECK(tcflow(fd, TCOON) == 0 && tcsendbreak(fd, 0) == 0);
    CHECK(tcgetpgrp(fd) == getpid() && tcsetpgrp(fd, 77) == 0 && tcgetpgrp(fd) == 77);
    CHECK(tcgetwinsize(fd, &w) == 0 && w.ws_row == 24 && w.ws_col == 80);
    CHECK(gtty(fd, (struct sgttyb *)k.cc) == 0);
    w.ws_row = 30;
    w.ws_col = 100;
    CHECK(tcsetwinsize(fd, &w) == 0 && tcgetwinsize(fd, &w) == 0 && w.ws_col == 100);
    close(fd);
}

/* Check the state of random, crypt and the DES functions. */
static void
check_random_crypt(void)
{
    static char big[256], small[32];
    char key[8] = {0x01, 0x23, 0x45, 0x67, 0x89, 0xab, 0xcd, 0xef};
    char ivec[8] = {0x12, 0x34, 0x56, 0x78, (char)0x90, (char)0xab, (char)0xcd, (char)0xef};
    char buf[24], par[8] = {0, 1, 2, 3, 4, 5, 6, 7};
    static const unsigned char ecb[8] = {0x3f, 0xa4, 0x0e, 0x8a, 0x98, 0x4d, 0x48, 0x15};
    static const unsigned char cbc[24] = {0xe5, 0xc7, 0xcd, 0xde, 0x87, 0x2b, 0xf2, 0x7c,
                                          0x43, 0xe9, 0x34, 0x00, 0x8c, 0x38, 0x9c, 0x0f,
                                          0x68, 0x37, 0x88, 0x49, 0x9a, 0x7c, 0x05, 0xf6};
    long a, b, c;
    char *old;
    int i, odd = 1;

    srandom(7);
    a = random();
    b = random();
    srandom(7);
    CHECK(random() == a && random() == b && a >= 0 && a != b);
    old = initstate(3, big, sizeof big);
    CHECK(old != NULL);
    a = random();
    CHECK(initstate(3, small, sizeof small) != NULL);
    b = random();
    CHECK(setstate(big) == small);
    c = random();
    CHECK(setstate(small) == big);
    CHECK(random() != b || c != a);
    CHECK(initstate(3, big, sizeof big) != NULL && random() == a);
    CHECK(setstate(old) == big);
    CHECK(initstate(1, small, 4) == NULL);

    CHECK(!strcmp(crypt("foob", "ar"), "arlEKn0OzVJn."));
    CHECK(!strcmp(crypt("test", "ab"), "abgOeLfPimXQo"));
    CHECK(!strcmp(crypt("", ".."), "..X8NBuQ4l6uQ"));

    memcpy(buf, "Now is t", 8);
    CHECK(ecb_crypt(key, buf, 8, DES_ENCRYPT | DES_SW) == DESERR_NONE);
    CHECK(!memcmp(buf, ecb, 8));
    CHECK(ecb_crypt(key, buf, 8, DES_DECRYPT | DES_HW) == DESERR_NOHWDEVICE);
    CHECK(!memcmp(buf, "Now is t", 8));
    CHECK(ecb_crypt(key, buf, 7, DES_ENCRYPT) == DESERR_BADPARAM);
    memcpy(buf, "Now is the time for all ", 24);
    CHECK(cbc_crypt(key, buf, 24, DES_ENCRYPT | DES_SW, ivec) == DESERR_NONE);
    CHECK(!memcmp(buf, cbc, 24) && !memcmp(ivec, cbc + 16, 8));
    memcpy(ivec, "\x12\x34\x56\x78\x90\xab\xcd\xef", 8);
    CHECK(cbc_crypt(key, buf, 24, DES_DECRYPT | DES_SW, ivec) == DESERR_NONE);
    CHECK(!memcmp(buf, "Now is the time for all ", 24));
    des_setparity(par);
    for (i = 0; i < 8; i++) {
        int bits = 0, v = (unsigned char)par[i];
        while (v) {
            bits += v & 1;
            v >>= 1;
        }
        odd &= bits & 1;
    }
    CHECK(odd && (par[1] & 0xfe) == 0);
}

/* Check the resolver functions that do not use the network. */
static void
check_resolver(void)
{
    static const unsigned char query[] = "\0\1\1\0\0\1\0\0\0\0\0\0"
                                         "\3www\7example\3com\0\0\1\0\1";
    char msg[PACKETSZ];
    char *dnptrs[8];
    unsigned char name[MAXDNAME];
    int n, m;

    CHECK(res_init() == 0 && (_res.options & RES_INIT) && _res.nscount >= 1);
    _res.id = 0;
    n = res_mkquery(QUERY, "www.example.com", C_IN, T_A, NULL, 0, NULL, msg, sizeof msg);
    CHECK(n == 33);
    CHECK(n == 33 && !memcmp(msg, query, 33));
    CHECK(((HEADER *)msg)->rd == 1 && ((HEADER *)msg)->qr == 0 && ntohs(((HEADER *)msg)->id) == 1);
    CHECK(res_mkquery(QUERY, "www.example.com", C_IN, T_A, NULL, 0, NULL, msg, 20) == -1);

    /* Compress two names that end in the same domain. */
    dnptrs[0] = msg;
    dnptrs[1] = NULL;
    n = dn_comp("www.example.com", msg + 12, 100, dnptrs, dnptrs + 8);
    CHECK(n == 17 && dnptrs[1] == msg + 12);
    m = dn_comp("mail.Example.COM", msg + 12 + n, 100, dnptrs, dnptrs + 8);
    CHECK(m == 7 && (unsigned char)msg[12 + n + 5] == 0xc0 && msg[12 + n + 6] == 16);
    CHECK(dn_expand((unsigned char *)msg, (unsigned char *)msg + 12 + n + m,
                    (unsigned char *)msg + 12 + n, name, sizeof name) == 7);
    CHECK(!strcmp((char *)name, "mail.example.com"));
    CHECK(dn_skipname((unsigned char *)msg + 12 + n, (unsigned char *)msg + 12 + n + m) == 7);
    CHECK(dn_comp("a..b", msg, 100, NULL, NULL) == -1);
    CHECK(dn_comp("www.example.com", msg, 10, NULL, NULL) == -1);
    /* A pointer to itself is an error. */
    msg[0] = (char)0xc0;
    msg[1] = 0;
    CHECK(dn_expand((unsigned char *)msg, (unsigned char *)msg + 2, (unsigned char *)msg, name,
                    sizeof name) == -1);

    CHECK(!strcmp(p_type(T_MX), "MX") && !strcmp(p_type(99), "99"));
    CHECK(!strcmp(p_class(C_IN), "IN") && !strcmp(p_class(C_ANY), "ANY"));
}

/* Run the checks and print the summary. Return the number of failures. */
/* The output of tputs_out. */
static char tputs_buf[16];
static int tputs_len;

/* Keep the character c of a tputs call in tputs_buf. Return c. */
static int
tputs_out(int c)
{
    if (tputs_len < (int)sizeof tputs_buf - 1)
        tputs_buf[tputs_len++] = (char)c;
    return c;
}

/* Check the clocks, nanosleep, poll, the NeXT ioctl numbers and the
 * termcap names. */
static void
check_time_poll(void)
{
    struct timespec a, b, req = {0, 20000000};
    struct pollfd p[2];
    int fds[2];
    CHECK(clock_gettime(CLOCK_REALTIME, &a) == 0 && a.tv_sec > 0);
    CHECK(clock_getres(CLOCK_REALTIME, &b) == 0 && b.tv_sec == 0 && b.tv_nsec > 0);
    CHECK(clock_gettime(4 /* CLOCK_MONOTONIC */, &a) == 0);
    CHECK(nanosleep(&req, NULL) == 0);
    CHECK(clock_gettime(4 /* CLOCK_MONOTONIC */, &b) == 0);
    CHECK(b.tv_sec > a.tv_sec || (b.tv_sec == a.tv_sec && b.tv_nsec > a.tv_nsec));
    CHECK(clock_gettime(99, &a) == -1 && errno == EINVAL);
    CHECK(pipe(fds) == 0);
    p[0].fd = fds[0];
    p[0].events = POLLIN;
    p[1].fd = fds[1];
    p[1].events = POLLOUT;
    CHECK(poll(p, 2, 0) == 1 && p[0].revents == 0 && (p[1].revents & POLLOUT));
    CHECK(write(fds[1], "x", 1) == 1);
    CHECK(poll(p, 1, 100) == 1 && (p[0].revents & POLLIN));
    close(fds[0]);
    close(fds[1]);
    p[0].fd = fds[0];
    CHECK(poll(p, 1, 0) == 1 && (p[0].revents & POLLNVAL));
    CHECK(TIOCGWINSZ == 0x40087468 && TIOCSWINSZ == 0x80087467 && FIONREAD == 0x4004667f);
    CHECK(tputs("20*\033[H", 1, tputs_out) == 0 && !strcmp(tputs_buf, "\033[H"));
    CHECK(Def_term && !strcmp(Def_term, "unknown"));
}

/* Check the export table, vlimit, getsectdatafromlib and the profiling
 * functions. */
static void
check_misc_tables(void)
{
    FILE *f = tmpfile();
    struct exportent *x;
    struct {
        char *lowpc, *highpc;
        int ncnt;
    } h;
    struct {
        char *from, *self;
        long count;
    } arc;
    static char text[4096]; /* a false text range for the call counts */
    int size = 1, fd, cur;
    CHECK(f != NULL);
    if (f) {
        CHECK(addexportent(f, "/usr", "ro,access=a:b") == 0);
        CHECK(addexportent(f, "/home", "") == 0);
        CHECK(addexportent(f, "/x", "rw") == 0);
        CHECK(remexportent(f, "/home") == 0 && remexportent(f, "/none") == -1);
        x = getexportent(f);
        CHECK(x && !strcmp(x->xent_dirname, "/usr") && !strcmp(x->xent_options, "ro,access=a:b"));
        CHECK(x && !strcmp(getexportopt(x, "access"), "a:b") && !*getexportopt(x, RO_OPT) &&
              getexportopt(x, "rw") == NULL);
        x = getexportent(f);
        CHECK(x && !strcmp(x->xent_dirname, "/x"));
        CHECK(getexportent(f) == NULL);
        endexportent(f);
    }
    cur = vlimit(LIM_CORE, -1);
    CHECK(cur != -1 && vlimit(LIM_CORE, cur) == cur);
    CHECK(vlimit(99, 0) == -1 && errno == EINVAL);
    CHECK(getsectdatafromlib("libsys_s", "__TEXT", "__text", &size) == NULL && size == 0);

    monstartup(text, text + 4096);
    moncount(text + 10, text + 100);
    moncount(text + 10, text + 100);
    moncount(text + 10, text + 5000);
    monoutput("gmon.out");
    monstartup(NULL, NULL);
    fd = open("gmon.out", O_RDONLY);
    CHECK(fd >= 0);
    if (fd >= 0) {
        CHECK(read(fd, &h, sizeof h) == (int)sizeof h);
        CHECK(h.lowpc == text && h.highpc == text + 4096);
        CHECK(lseek(fd, h.ncnt, SEEK_SET) == h.ncnt);
        CHECK(read(fd, &arc, sizeof arc) == (int)sizeof arc && arc.count == 2 &&
              arc.self == text + 100);
        CHECK(read(fd, &arc, sizeof arc) == 0);
        close(fd);
    }
    unlink("gmon.out");
}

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
    char buf[64] = {0};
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
    struct q head = {0}, x = {0};
    insque(&head, NULL);
    insque(&x, &head);
    CHECK(head.next == &x && x.prev == &head);
    remque(&x);
    CHECK(head.next == NULL);
    CHECK(re_comp("^ab*c$") == NULL && re_exec("abbbc") == 1 && re_exec("ac") == 1 &&
          re_exec("abd") == 0);
    CHECK(sys_nerr > 34 && sys_errlist[2] && sys_errlist[2][0]);

    check_signals();
    check_terminal();
    check_random_crypt();
    check_resolver();
    check_time_poll();
    check_misc_tables();

    printf("systest: %d checks, %d failures\n", checks, failures);
    return failures;
}
