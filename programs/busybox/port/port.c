/* What BusyBox wants of a libc and LibPy has not got yet. */
#undef fopen
#undef fdopen
#undef main
#include <stdarg.h>
#include <errno.h>
#include <ctype.h>
#include <sys/wait.h>
#include <sys/ioctl.h>
#include <termios.h>
#include <sys/utsname.h>
#include <sys/times.h>
#include <locale.h>
#include <wchar.h>
#include <libgen.h>
#include <sched.h>
char **environ;
static int owned;                       /* environ is ours to change */
int bb_main(int, char **);
int main(int argc, char **argv, char **envp) { environ = envp; return bb_main(argc, argv); }
static int find(const char *n, size_t l) { int i; for (i = 0; environ && environ[i]; i++) if (!strncmp(environ[i], n, l) && environ[i][l] == '=') return i; return -1; }
char *getenv(const char *n) { size_t l = strlen(n); int i = find(n, l); return i < 0 ? 0 : environ[i] + l + 1; }
static void own(void) { int n = 0; char **e; while (environ && environ[n]) n++; e = malloc((n + 2) * sizeof *e); if (n) memcpy(e, environ, n * sizeof *e); e[n] = e[n + 1] = 0; environ = e; }
int putenv(char *s) { char *q = strchr(s, '='); int i; if (!q) return unsetenv(s); i = find(s, q - s); own(); if (i < 0) for (i = 0; environ[i]; i++); environ[i] = s; return 0; }
int setenv(const char *n, const char *v, int o) { char *s; size_t l = strlen(n); if (!o && find(n, l) >= 0) return 0; s = malloc(l + strlen(v) + 2); strcpy(s, n); s[l] = '='; strcpy(s + l + 1, v); return putenv(s); }
int unsetenv(const char *n) { int i = find(n, strlen(n)); if (i < 0) return 0; own(); for (; environ[i]; i++) environ[i] = environ[i + 1]; return 0; }
int clearenv(void) { environ = 0; return 0; }

static struct { FILE *f; int fd; } ft[64];
static FILE *keep(FILE *f, int fd) { int i; for (i = 0; f && i < 64; i++) if (!ft[i].f || ft[i].f == f) { ft[i].f = f; ft[i].fd = fd; break; } return f; }
FILE *port_fdopen(int fd, const char *m) { return keep(fdopen(fd, m), fd); }
FILE *port_fopen(const char *p, const char *m) {
    int plus = strchr(m, '+') != 0, fl = *m == 'r' ? plus ? O_RDWR : O_RDONLY : (plus ? O_RDWR : O_WRONLY) | O_CREAT | (*m == 'a' ? O_APPEND : O_TRUNC);
    int fd = open(p, fl, 0666); return fd < 0 ? 0 : port_fdopen(fd, m); }
int fileno(FILE *f) { int i; if (f == stdin) return 0; if (f == stdout) return 1; if (f == stderr) return 2; for (i = 0; i < 64; i++) if (ft[i].f == f) return ft[i].fd; errno = EBADF; return -1; }
int dprintf(int fd, const char *f, ...) { char b[4096]; va_list a; int n; va_start(a, f); n = vsnprintf(b, sizeof b, f, a); va_end(a); return write(fd, b, n < 4096 ? n : 4095); }
int vasprintf(char **r, const char *f, va_list a) { va_list b; int n; va_copy(b, a); n = vsnprintf(0, 0, f, b); va_end(b); *r = malloc(n + 1); return vsnprintf(*r, n + 1, f, a); }
ssize_t getline(char **l, size_t *n, FILE *f) { size_t k = 0; int c; while ((c = getc(f)) != EOF) { if (k + 2 > *n) *l = realloc(*l, *n = *n * 2 + 128); (*l)[k++] = c; if (c == '\n') break; } if (!k) return -1; (*l)[k] = 0; return k; }


char *strcasestr(const char *h, const char *n) { size_t l = strlen(n); for (; *h; h++) if (!strncasecmp(h, n, l)) return (char *)h; return l ? 0 : (char *)h; }
char *strchrnul(const char *s, int c) { char *p = strchr(s, c); return p ? p : (char *)s + strlen(s); }
char *stpcpy(char *d, const char *s) { size_t n = strlen(s); memcpy(d, s, n + 1); return d + n; }
char *stpncpy(char *d, const char *s, size_t n) { size_t l = strlen(s); if (l > n) l = n; memcpy(d, s, l); memset(d + l, 0, n - l); return d + l; }
char *strsep(char **p, const char *d) { char *s = *p, *e; if (!s) return 0; e = s + strcspn(s, d); if (*e) *e++ = 0; else e = 0; *p = e; return s; }
void *mempcpy(void *d, const void *s, size_t n) { memcpy(d, s, n); return (char *)d + n; }
void *memrchr(const void *m, int c, size_t n) { const unsigned char *s = m; while (n--) if (s[n] == (unsigned char)c) return (void *)(s + n); return 0; }
int strcoll(const char *a, const char *b) { return strcmp(a, b); }
int strverscmp(const char *l0, const char *r0) {   /* musl */
    const unsigned char *l = (void *)l0, *r = (void *)r0; size_t i, dp, j; int z = 1;
    for (dp = i = 0; l[i] == r[i]; i++) { int c = l[i]; if (!c) return 0; if (!isdigit(c)) dp = i + 1, z = 1; else if (c != '0') z = 0; }
    if (l[dp] - '1' < 9U && r[dp] - '1' < 9U) { for (j = i; isdigit(l[j]); j++) if (!isdigit(r[j])) return 1; if (isdigit(r[j])) return -1; }
    else if (z && dp < i && (isdigit(l[i]) || isdigit(r[i]))) return (unsigned char)(l[i] - '0') - (unsigned char)(r[i] - '0');
    return l[i] - r[i]; }
char *strsignal(int s) { static const char *n[] = {"", "Hangup", "Interrupt", "Quit", "Illegal instruction", "Trace/breakpoint trap", "Aborted", "Bus error", "Floating point exception", "Killed", "User defined signal 1", "Segmentation fault", "User defined signal 2", "Broken pipe", "Alarm clock", "Terminated"}; return (char *)(s < 16 ? n[s] : "Signal"); }
static int num(const char **s, int w) { int v = 0, n = 0; while (**s == ' ') ++*s; while (n < w && isdigit((unsigned char)**s)) v = v * 10 + *(*s)++ - '0', n++; return n ? v : -1; }
char *strptime(const char *s, const char *f, struct tm *t) { static const char mon[] = "JanFebMarAprMayJunJulAugSepOctNovDec", day[] = "SunMonTueWedThuFriSat", *const full[] = {"uary", "ruary", "ch", "il", "", "e", "y", "ust", "tember", "ober", "ember", "ember"}; int v, i;
    for (; *f; f++) { if (*f == ' ') { while (isspace((unsigned char)*s)) s++; continue; } if (*f != '%') { if (*s++ != *f) return 0; continue; }
        switch (*++f) {
        case 'b': case 'B': case 'h': for (i = 0; i < 12 && strncasecmp(s, mon + 3 * i, 3); i++); if (i == 12) return 0; t->tm_mon = i; s += 3; v = strlen(full[i]); if (v && !strncasecmp(s, full[i], v)) s += v; break;
        case 'a': for (i = 0; i < 7 && strncasecmp(s, day + 3 * i, 3); i++); if (i == 7) return 0; t->tm_wday = i; s += 3; break;
        case 'Y': if ((v = num(&s, 4)) < 0) return 0; t->tm_year = v - 1900; break; case 'y': if ((v = num(&s, 2)) < 0) return 0; t->tm_year = v < 69 ? v + 100 : v; break;
        case 'm': if ((v = num(&s, 2)) < 1 || v > 12) return 0; t->tm_mon = v - 1; break; case 'd': case 'e': if ((v = num(&s, 2)) < 1 || v > 31) return 0; t->tm_mday = v; break;
        case 'H': if ((v = num(&s, 2)) < 0 || v > 23) return 0; t->tm_hour = v; break; case 'M': if ((v = num(&s, 2)) < 0 || v > 59) return 0; t->tm_min = v; break; case 'S': if ((v = num(&s, 2)) < 0 || v > 60) return 0; t->tm_sec = v; break;
        case 'T': if (!(s = strptime(s, "%H:%M:%S", t))) return 0; break; case 'F': if (!(s = strptime(s, "%Y-%m-%d", t))) return 0; break; case 's': { time_t x = strtoll(s, (char **)&s, 10); *t = *localtime(&x); break; }
        case '%': if (*s++ != '%') return 0; break; default: return 0; } }
    return (char *)s; }
char *basename(char *s) { size_t i; if (!s || !*s) return "."; i = strlen(s) - 1; for (; i && s[i] == '/'; i--) s[i] = 0; for (; i && s[i - 1] != '/'; i--); return s + i; }
char *dirname(char *s) { size_t i; if (!s || !*s) return "."; i = strlen(s) - 1; for (; s[i] == '/'; i--) if (!i) return "/"; for (; s[i] != '/'; i--) if (!i) return "."; for (; s[i] == '/'; i--) if (!i) return "/"; s[i + 1] = 0; return s; }
static unsigned long long seed; void srand(unsigned s) { seed = s - 1; } int rand(void) { seed = 6364136223846793005ULL * seed + 1; return seed >> 33; }
unsigned alarm(unsigned s) { return 0; }

/* there are no signals */
#undef sigaction
int port_sigaction(int s, const struct sigaction *a, struct sigaction *o) { struct sigaction b; if (a) { b = *a; b.sa_flags = SA_RESTART; } return sigaction(s, a ? &b : 0, o); }
#define sigaction(a,b,c) port_sigaction(a,b,c)
void (*port_signal(int s, void (*h)(int)))(int) { struct sigaction a, o; memset(&a, 0, sizeof a); a.sa_handler = h; sigaction(s, &a, &o); return o.sa_handler; }
int sigprocmask(int h, const sigset_t *s, sigset_t *o) { if (o) *o = 0; return 0; }
int sigsuspend(const sigset_t *m) { int st; waitpid(-1, &st, 0x1000000); errno = EINTR; return -1; }
int poll(struct pollfd *p, nfds_t n, int ms) { nfds_t i; int k = 0; for (i = 0; i < n; i++) { int r = 1; if (p[i].events & POLLIN) { r = fcntl(p[i].fd, 1777, n == 1 ? ms : 0); if (r < 0) return -1; } p[i].revents = r ? p[i].events : 0; k += r != 0; } return k; }
pid_t setsid(void) { return getpid(); } pid_t getpgrp(void) { return 1; } int setpgid(pid_t p, pid_t g) { return 0; } pid_t getpgid(pid_t p) { return 1; } pid_t tcgetpgrp(int f) { errno = ENOTTY; return -1; } int tcsetpgrp(int f, pid_t p) { errno = ENOTTY; return -1; }
int tcgetattr(int f, struct termios *t) { errno = ENOTTY; return -1; } int tcsetattr(int f, int a, const struct termios *t) { errno = ENOTTY; return -1; } int tcflush(int f, int q) { return 0; }
int ioctl(int f, unsigned long r, ...) { errno = ENOTTY; return -1; } int ttyname_r(int f, char *b, size_t n) { return ENOTTY; } char *ttyname(int f) { errno = ENOTTY; return 0; }

/* one user: root */
static struct passwd root = {"root", "x", 0, 0, "root", "/root", "/bin/sh"}; static struct group grp = {"root", "x", 0, 0};
struct passwd *getpwnam(const char *n) { return strcmp(n, "root") ? 0 : &root; } struct passwd *getpwuid(uid_t u) { return u ? 0 : &root; }
struct group *getgrnam(const char *n) { return strcmp(n, "root") ? 0 : &grp; } struct group *getgrgid(gid_t g) { return g ? 0 : &grp; } void endgrent(void) { } void endpwent(void) { }
gid_t getegid(void) { return 0; } int getgroups(int n, gid_t *g) { if (n) *g = 0; return 1; } int initgroups(const char *u, gid_t g) { return 0; }
int setuid(uid_t u) { return 0; } int setgid(gid_t g) { return 0; } int seteuid(uid_t u) { return 0; } int setegid(gid_t g) { return 0; }
int chown(const char *p, uid_t u, gid_t g) { return access(p, 0); } int lchown(const char *p, uid_t u, gid_t g) { return 0; } int chroot(const char *p) { errno = EPERM; return -1; } int fchdir(int f) { errno = ENOSYS; return -1; } int mknod(const char *p, mode_t m, dev_t d) { errno = EPERM; return -1; }
mode_t umask(mode_t m) { mode_t r = fcntl(0, 1778, (int)m); return r; }
int link(const char *a, const char *b) { char t[4200]; snprintf(t, sizeof t, "\1hard:%s", a); return symlink(t, b); }
int utimensat(int d, const char *p, const struct timespec *t, int f) { struct timeval v[2]; int i; if (!t) return utimes(p, 0); for (i = 0; i < 2; i++) { v[i].tv_sec = t[i].tv_nsec == UTIME_NOW ? time(0) : t[i].tv_sec; v[i].tv_usec = t[i].tv_nsec >= UTIME_OMIT ? 0 : t[i].tv_nsec / 1000; } return utimes(p, v); }
int getrlimit(int r, struct rlimit *l) { l->rlim_cur = l->rlim_max = RLIM_INFINITY; return 0; } int setrlimit(int r, const struct rlimit *l) { return 0; }
clock_t times(struct tms *t) { memset(t, 0, sizeof *t); return clock() / 10000; } int getpagesize(void) { return 4096; }
int uname(struct utsname *u) { strcpy(u->sysname, "vos"); strcpy(u->nodename, "python"); strcpy(u->release, "0"); strcpy(u->version, "0"); strcpy(u->machine, "pygen"); return 0; }
int settimeofday(const struct timeval *t, const void *z) { errno = EPERM; return -1; } int clock_settime(int c, const struct timespec *t) { errno = EPERM; return -1; } int prctl(int a, ...) { return 0; }

/* for the regular expressions of musl */
#include <wctype.h>
int mbtowc(wchar_t *w, const char *s0, size_t n) { const unsigned char *s = (const unsigned char *)s0; unsigned c; int m, i; if (!s) return 0; if (!n) return -1; c = *s; if (c < 0x80) { if (w) *w = c; return c != 0; }
    m = c >= 0xf0 ? 3 : c >= 0xe0 ? 2 : c >= 0xc2 ? 1 : 0; if (!m || m >= n) { if (w) *w = 0xdf80 | c & 127; return 1; } c &= 0x3f >> m; for (i = 1; i <= m; i++) { if ((s[i] & 0xc0) != 0x80) { if (w) *w = 0xdf80 | *s & 127; return 1; } c = c << 6 | (s[i] & 63); } if (w) *w = c; return m + 1; }
#define W(n) int isw##n(wint_t c) { return c < 128 ? is##n(c) != 0 : 0; }
int iswalpha(wint_t c) { return c < 128 ? isalpha(c) != 0 : 1; } int iswalnum(wint_t c) { return iswalpha(c) || iswdigit(c); } int iswdigit(wint_t c) { return c - '0' < 10u; }
W(lower) W(upper) W(punct) W(space) W(xdigit)
int iswprint(wint_t c) { return c >= 32 && c != 127; } int iswgraph(wint_t c) { return c > 32 && c != 127; } int iswblank(wint_t c) { return c == 32 || c == 9; } int iswcntrl(wint_t c) { return c < 32 || c == 127; }
wint_t towlower(wint_t c) { return c < 128 ? tolower(c) : c; } wint_t towupper(wint_t c) { return c < 128 ? toupper(c) : c; }
static const char *const cls[] = {"alnum", "alpha", "blank", "cntrl", "digit", "graph", "lower", "print", "punct", "space", "upper", "xdigit"};
wctype_t wctype(const char *s) { int i; for (i = 0; i < 12; i++) if (!strcmp(s, cls[i])) return i + 1; return 0; }
int iswctype(wint_t c, wctype_t t) { switch (t) { case 1: return iswalnum(c); case 2: return iswalpha(c); case 3: return iswblank(c); case 4: return iswcntrl(c); case 5: return iswdigit(c); case 6: return iswgraph(c); case 7: return iswlower(c); case 8: return iswprint(c); case 9: return iswpunct(c); case 10: return iswspace(c); case 11: return iswupper(c); case 12: return iswxdigit(c); } return 0; }
size_t port_strnlen(const char *s, size_t n) { size_t i = 0; while (i < n && s[i]) i++; return i; }
int getpwnam_r(const char *n, struct passwd *p, char *b, size_t l, struct passwd **r) { struct passwd *q = getpwnam(n); *r = 0; if (q) { *p = *q; *r = p; } return 0; }
int getpwuid_r(uid_t n, struct passwd *p, char *b, size_t l, struct passwd **r) { struct passwd *q = getpwuid(n); *r = 0; if (q) { *p = *q; *r = p; } return 0; }
int socket(int a, int b, int c) { errno = EAFNOSUPPORT; return -1; } int bind(int f, const void *a, socklen_t l) { errno = EBADF; return -1; } int listen(int f, int n) { errno = EBADF; return -1; }
ssize_t sendto(int f, const void *b, size_t n, int g, const void *a, socklen_t l) { errno = EBADF; return -1; }
FILE *freopen(const char *p, const char *m, FILE *f) { FILE *g; int fd = fileno(f); fflush(f); g = port_fopen(p, m); if (!g) return 0; dup2(fileno(g), fd); fclose(g); return f; }
/* %m */
#undef vfprintf
#undef vsnprintf
#undef fprintf
#undef printf
#undef vprintf
static const char *em(const char *f, char *b, size_t n) { char *o = b; const char *p, *e; if (!(p = strstr(f, "%m"))) return f; for (e = strerror(errno); *f && o < b + n - 2; f++) { if (*f == '%' && f[1] == 'm') { const char *s = e; while (*s && o < b + n - 2) *o++ = *s++; f++; } else { if (*f == '%' && f[1] == '%') *o++ = *f++; *o++ = *f; } } *o = 0; return b; }
int port_vfprintf(FILE *s, const char *f, va_list a) { char b[1024]; return vfprintf(s, em(f, b, sizeof b), a); }
int port_vsnprintf(char *d, size_t n, const char *f, va_list a) { char b[1024]; return vsnprintf(d, n, em(f, b, sizeof b), a); }
int alphasort(const struct dirent **a, const struct dirent **b) { return strcmp((*a)->d_name, (*b)->d_name); }
int scandir(const char *p, struct dirent ***r, int (*f)(const struct dirent *), int (*cmp)(const struct dirent **, const struct dirent **)) { DIR *d = opendir(p); struct dirent *e, **v = 0; int n = 0; if (!d) return -1; while ((e = readdir(d))) if (!f || f(e)) { v = realloc(v, (n + 1) * sizeof *v); v[n] = malloc(sizeof *e); memcpy(v[n++], e, sizeof *e); } closedir(d); qsort(v, n, sizeof *v, (int (*)(const void *, const void *))cmp); *r = v; return n; }
void sync(void) { } int ffs(int x) { int n = 1; if (!x) return 0; while (!(x & 1)) x = (unsigned)x >> 1, n++; return n; }
char *mktemp(char *t) { struct stat s; size_t l = strlen(t); int i, k; if (l < 6 || strcmp(t + l - 6, "XXXXXX")) { errno = EINVAL; *t = 0; return t; } for (k = 0; k < 100; k++) { for (i = 1; i <= 6; i++) t[l - i] = "abcdefghijklmnopqrstuvwxyzABCDEF"[(rand() ^ getpid() * 7 ^ (int)clock()) & 31]; if (stat(t, &s)) return t; } *t = 0; return t; }
char *mkdtemp(char *t) { mktemp(t); return *t && !mkdir(t, 0700) ? t : 0; }
int getgrouplist(const char *u, gid_t g, gid_t *l, int *n) { if (*n > 0) l[0] = g; *n = 1; return 1; }
static int execv_(const char *p, const char *a, va_list v, int path) { char *w[64]; int n = 0; w[n++] = (char *)a; while (n < 64 && (w[n] = va_arg(v, char *))) n++; return path ? execvp(p, w) : execve(p, w, environ); }
int execl(const char *p, const char *a, ...) { va_list v; int r; va_start(v, a); r = execv_(p, a, v, 0); va_end(v); return r; }
int execlp(const char *p, const char *a, ...) { va_list v; int r; va_start(v, a); r = execv_(p, a, v, 1); va_end(v); return r; }

/* popen is a fork here too */
static struct { FILE *f; pid_t p; } po[16];
FILE *port_popen(const char *c, const char *m) { int f[2], w = *m == 'w', i; pid_t p; FILE *r; for (i = 0; i < 16 && po[i].f; i++); if (i == 16 || pipe(f)) return 0; fflush(stdout); p = fork(); if (p < 0) return 0;
    if (!p) { dup2(f[!w], !w); close(f[0]); close(f[1]); execl("/bin/sh", "sh", "-c", c, (char *)0); _exit(127); }
    close(f[!w]); fcntl(f[w], F_SETFD, FD_CLOEXEC); r = port_fdopen(f[w], m); po[i].f = r; po[i].p = p; return r; }
int port_pclose(FILE *f) { int i, st = -1; for (i = 0; i < 16; i++) if (po[i].f == f) { po[i].f = 0; (fclose)(f); waitpid(po[i].p, &st, 0); return st; } return -1; }
int port_system(const char *c) { int st; pid_t p; fflush(stdout); p = fork(); if (!p) { execl("/bin/sh", "sh", "-c", c, (char *)0); _exit(127); } return p < 0 || waitpid(p, &st, 0) < 0 ? -1 : st; }
int port_fclose(FILE *f) { if (f == stdin) return 0; return (fclose)(f); }
