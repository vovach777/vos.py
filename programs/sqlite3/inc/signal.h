#ifndef X_SIG
#define X_SIG
typedef int sig_atomic_t;
#define SIGINT 2
#define SIGQUIT 3
#define SIGPIPE 13
#define SIGTERM 15
#define SIGXCPU 24
#define SIG_IGN ((void(*)(int))1)
#define SIG_DFL ((void(*)(int))0)
void (*signal(int, void (*)(int)))(int);
struct sigaction { void (*sa_handler)(int); int sa_mask, sa_flags; };
int sigaction(int, const struct sigaction *, struct sigaction *); int sigemptyset(int *); int sigfillset(int *);
typedef int sigset_t;
#define SA_RESTART 0x10000000
#endif
