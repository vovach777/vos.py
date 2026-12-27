#ifndef S_UNISTD
#define S_UNISTD
#include "/home/claude/w/dev/lib/py/libpy/include/unistd.h"
#define _SC_PAGESIZE 30
long sysconf(int); int ftruncate(int, off_t); int fsync(int); int fdatasync(int); int fchown(int, uid_t, gid_t); int rmdir(const char *);
int symlink(const char *, const char *); int chdir(const char *); int gethostname(char *, size_t); int getpagesize(void);
ssize_t pread(int, void *, size_t, off_t); ssize_t pwrite(int, const void *, size_t, off_t); int unlinkat(int, const char *, int);
int pipe(int *); int dup2(int, int); pid_t fork(void);
#endif
