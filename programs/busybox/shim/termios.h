#ifndef SH_TERMIOS
#define SH_TERMIOS
typedef unsigned tcflag_t, speed_t; typedef unsigned char cc_t;
struct termios { tcflag_t c_iflag, c_oflag, c_cflag, c_lflag; cc_t c_line, c_cc[32]; speed_t i, o; };
int tcgetattr(int, struct termios *), tcsetattr(int, int, const struct termios *);
#define TCSANOW 0
#define TCSADRAIN 1
#define TCSAFLUSH 2
#define ISIG 1
#define ICANON 2
#define ECHO 8
#define ECHONL 64
#define IXON 02000
#define ICRNL 0400
#define ONLCR 4
#define VTIME 5
#define VMIN 6
#define VINTR 0
#define VEOF 4
#define VERASE 2
#endif
#define ECHOK 32
#define BRKINT 2
#define INLCR 0100
#define IXANY 04000
#define OPOST 1
#define IMAXBEL 020000
#define ECHOCTL 01000
#define ECHOKE 04000
#define ECHOE 16
#define IXOFF 010000
#define TCIFLUSH 0
int tcflush(int, int);
