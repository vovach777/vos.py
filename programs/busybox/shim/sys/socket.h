#ifndef SH_SOCKET
#define SH_SOCKET
typedef unsigned socklen_t; typedef unsigned short sa_family_t;
struct sockaddr { sa_family_t sa_family; char sa_data[14]; };
struct msghdr { int x; };
#define AF_UNSPEC 0
#define AF_INET 2
#define AF_UNIX 1
#define SOL_SOCKET 1
#define AF_PACKET 17
#define AF_NETLINK 16
#define AF_INET6 10
#define SOCK_STREAM 1
#define SOCK_DGRAM 2
#define SOCK_RAW 3
#define SOCK_RDM 4
#define SOCK_SEQPACKET 5
#define INADDR_ANY 0
#endif
