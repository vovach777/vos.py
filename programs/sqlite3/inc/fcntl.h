#ifndef S_FCNTL
#define S_FCNTL
#include "/home/claude/w/dev/lib/py/libpy/include/fcntl.h"
#define S_IRUSR 0400
#define S_IWUSR 0200
#define O_CLOEXEC 02000000
#define O_NOFOLLOW 0400000
#define O_DIRECTORY 0200000
#define F_GETFD 1
#define F_SETFD 2
#define F_GETLK 5
#define F_SETLK 6
#define F_SETLKW 7
#define F_RDLCK 0
#define F_WRLCK 1
#define F_UNLCK 2
#define FD_CLOEXEC 1
struct flock { short l_type, l_whence; off_t l_start, l_len; pid_t l_pid; };
int fcntl(int, int, ...);
#endif
