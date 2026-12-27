#ifndef S_RES
#define S_RES
#include <sys/time.h>
#define RUSAGE_SELF 0
struct rusage { struct timeval ru_utime, ru_stime; long ru_[14]; };
int getrusage(int, struct rusage *);
#endif
