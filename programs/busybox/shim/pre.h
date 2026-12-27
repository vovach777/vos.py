#include <sys/types.h>
#include <stdarg.h>
#include <stddef.h>
#include <sys/time.h>
#include <signal.h>
#define X(n,v)
#ifndef SIGVTALRM
#define SIGVTALRM 26
#endif
#ifndef SIGPROF
#define SIGPROF 27
#endif
#ifndef SIGXCPU
#define SIGXCPU 24
#endif
#ifndef SIGXFSZ
#define SIGXFSZ 25
#endif
#ifndef SIGSYS
#define SIGSYS 31
#endif
#ifndef SIGTRAP
#define SIGTRAP 5
#endif
#ifndef SIGWINCH
#define SIGWINCH 28
#endif
#ifndef SIGURG
#define SIGURG 23
#endif
#ifndef SIGIO
#define SIGIO 29
#endif
#ifndef SIGTTIN
#define SIGTTIN 21
#endif
#ifndef SIGTTOU
#define SIGTTOU 22
#endif
#ifndef SIGTSTP
#define SIGTSTP 20
#endif
#ifndef SIGSTOP
#define SIGSTOP 19
#endif
#ifndef SIGCONT
#define SIGCONT 18
#endif
#ifndef SIGCHLD
#define SIGCHLD 17
#endif
#ifndef NSIG
#define NSIG 65
#endif
#undef X
#define EINPROGRESS 115
#define static_assert _Static_assert
#include <netinet/in.h>
#include <sys/resource.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <pwd.h>
#include <grp.h>
#include <poll.h>
#include <time.h>
struct rlimit { unsigned long rlim_cur, rlim_max; }; typedef unsigned long rlim_t;
int getrlimit(int, struct rlimit *), setrlimit(int, const struct rlimit *);
#define RLIM_INFINITY (~0UL)
#define RLIMIT_CPU 0
#define RLIMIT_FSIZE 1
#define RLIMIT_DATA 2
#define RLIMIT_STACK 3
#define RLIMIT_CORE 4
#define RLIMIT_NOFILE 7
#define S_ISUID 04000
#define S_ISGID 02000
#define S_ISVTX 01000
#define O_NOCTTY 0400
#define O_LARGEFILE 0
#define SSIZE_MAX LONG_MAX
#ifndef PATH_MAX
#define PATH_MAX 4096
#endif
#define NAME_MAX 255
#define HOST_NAME_MAX 64
#define LINE_MAX 2048
#define ARG_MAX 131072
extern char **environ;
mode_t umask(mode_t); int setenv(const char *, const char *, int), unsetenv(const char *), putenv(char *), clearenv(void);
#include <stdlib.h>
#include <getopt.h>
extern char *optarg; extern int optind, opterr, optopt;
int link(const char *, const char *);
#include <string.h>
#include <stdio.h>
char *strchrnul(const char *, int), *stpcpy(char *, const char *), *strsep(char **, const char *), *strcasestr(const char *, const char *);
void *mempcpy(void *, const void *, size_t), *memrchr(const void *, int, size_t); char *strsignal(int); char *strptime(const char *, const char *, struct tm *);
#define RAND_MAX_FIX
#undef RAND_MAX
#define RAND_MAX 0x7fffffff
#define AT_FDCWD (-100)
#define UTIME_NOW 0x3fffffff
#define UTIME_OMIT 0x3ffffffe
#define _SC_CLK_TCK 2
#define _SC_NPROCESSORS_ONLN 84
#define _SC_NPROCESSORS_CONF 83
#define _SC_ARG_MAX 0
#define _SC_PAGESIZE 30
#define fopen port_fopen
#define fdopen port_fdopen
FILE *port_fopen(const char *, const char *), *port_fdopen(int, const char *); int fileno(FILE *);
#define getc_unlocked getc
#define putchar_unlocked putchar
#define fputs_unlocked fputs
#define putc_unlocked putc
#define ferror_unlocked ferror
#define fileno_unlocked fileno
#define getchar_unlocked getchar
#define fgets_unlocked fgets
#define fseeko fseek
#define vfork fork
int strcasecmp(const char *, const char *), strncasecmp(const char *, const char *, size_t), dprintf(int, const char *, ...), vasprintf(char **, const char *, va_list), strverscmp(const char *, const char *), strcoll(const char *, const char *);
struct passwd *getpwnam(const char *); gid_t getegid(void); void srand(unsigned); int rand(void), sigsuspend(const sigset_t *), mknod(const char *, mode_t, dev_t), chown(const char *, uid_t, gid_t), lchown(const char *, uid_t, gid_t);
int utimensat(int, const char *, const struct timespec *, int), ttyname_r(int, char *, size_t), settimeofday(const struct timeval *, const void *), setuid(uid_t), setgid(gid_t), seteuid(uid_t), setegid(gid_t), prctl(int, ...), initgroups(const char *, gid_t), getpagesize(void), getgroups(int, gid_t *), fchdir(int), clock_settime(int, const struct timespec *), chroot(const char *);
char *stpncpy(char *, const char *, size_t); pid_t setsid(void), getpgrp(void), tcgetpgrp(int), getpgid(pid_t); int setpgid(pid_t, pid_t), tcsetpgrp(int, pid_t); ssize_t getline(char **, size_t *, FILE *); void endgrent(void); unsigned alarm(unsigned);
FILE *freopen(const char *, const char *, FILE *); char *ttyname(int);
#define WCOREDUMP(s) ((s) & 0x80)
#define AT_SYMLINK_NOFOLLOW 0x100
#define RE_DUP_MAX 255
#define __strchrnul strchrnul
#define strnlen port_strnlen
size_t port_strnlen(const char *, size_t); int getpwnam_r(const char *, struct passwd *, char *, size_t, struct passwd **), getpwuid_r(uid_t, struct passwd *, char *, size_t, struct passwd **);
#include <strings.h>
#include <sys/ioctl.h>
#define getenv(a) port_getenv(a)
#define getpwuid(a) port_getpwuid(a)
#define signal(a,b) port_signal(a,b)
#define sigaction(a,b,c) port_sigaction(a,b,c)
#define sigprocmask(a,b,c) port_sigprocmask(a,b,c)
#define ioctl(...) port_ioctl(__VA_ARGS__)
char *port_getenv(const char *); struct passwd *port_getpwuid(uid_t); void (*port_signal(int, void (*)(int)))(int); int port_sigaction(int, const struct sigaction *, struct sigaction *), port_sigprocmask(int, const sigset_t *, sigset_t *), port_ioctl(int, unsigned long, ...);
#define EAFNOSUPPORT 97
#define vfprintf(a,b,c) port_vfprintf(a,b,c)
#define vsnprintf(a,b,c,d) port_vsnprintf(a,b,c,d)
int port_vfprintf(FILE *, const char *, va_list), port_vsnprintf(char *, size_t, const char *, va_list);
#include <dirent.h>
int scandir(const char *, struct dirent ***, int (*)(const struct dirent *), int (*)(const struct dirent **, const struct dirent **)), alphasort(const struct dirent **, const struct dirent **);
#define feof_unlocked feof
#define sched_getaffinity(a,b,c) (-1)
void sync(void); char *mktemp(char *), *mkdtemp(char *); int getgrouplist(const char *, gid_t, gid_t *, int *), ffs(int), execl(const char *, const char *, ...), execlp(const char *, const char *, ...);
#define popen(a,b) port_popen(a,b)
#define pclose(a) port_pclose(a)
#define system(a) port_system(a)
#define fclose(a) port_fclose(a)
FILE *port_popen(const char *, const char *); int port_pclose(FILE *), port_system(const char *), port_fclose(FILE *);
