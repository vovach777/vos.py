#ifndef SH_IN
#define SH_IN
#include <sys/socket.h>
#include <stdint.h>
struct in_addr { uint32_t s_addr; }; struct sockaddr_in { sa_family_t sin_family; uint16_t sin_port; struct in_addr sin_addr; char pad[8]; };
struct in6_addr { uint8_t s6_addr[16]; }; struct sockaddr_in6 { sa_family_t sin6_family; uint16_t sin6_port; uint32_t f; struct in6_addr sin6_addr; uint32_t s; };
#endif
