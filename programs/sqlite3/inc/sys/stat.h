#ifndef X_STAT
#define X_STAT
#include <sys/types.h>
struct stat { unsigned long st_dev, st_ino; unsigned st_mode; unsigned long st_nlink; unsigned st_uid, st_gid; unsigned long st_rdev; long st_size, st_blksize, st_blocks, st_atime, st_mtime, st_ctime; };
#define S_IFMT 0170000
#define S_IFDIR 0040000
#define S_IFREG 0100000
#define S_IFIFO 0010000
#define S_IFCHR 0020000
#define S_ISDIR(m) (((m) & S_IFMT) == S_IFDIR)
#define S_ISREG(m) (((m) & S_IFMT) == S_IFREG)
#define S_ISFIFO(m) (((m) & S_IFMT) == S_IFIFO)
#define S_ISCHR(m) (((m) & S_IFMT) == S_IFCHR)
#define S_IFLNK 0120000
#define S_IFSOCK 0140000
#define S_IFBLK 0060000
#define S_ISLNK(m) (((m) & S_IFMT) == S_IFLNK)
int chmod(const char *, unsigned); int fchmod(int, unsigned); int umask(int);
int stat(const char *, struct stat *); int fstat(int, struct stat *); int lstat(const char *, struct stat *); int mkdir(const char *, unsigned);
#endif
