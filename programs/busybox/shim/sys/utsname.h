#ifndef SH_UTS
#define SH_UTS
struct utsname { char sysname[65], nodename[65], release[65], version[65], machine[65]; }; int uname(struct utsname*);
#endif
