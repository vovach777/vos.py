#ifndef SH_BSWAP
#define SH_BSWAP
#define bswap_16(x) ((unsigned short)(((x)&0xff)<<8|((x)>>8&0xff)))
#define bswap_32(x) ((unsigned)(((x)&0xffu)<<24|((x)&0xff00u)<<8|((x)>>8&0xff00u)|((x)>>24&0xffu)))
static inline unsigned long long bswap_64(unsigned long long x){return (unsigned long long)bswap_32((unsigned)x)<<32|bswap_32((unsigned)(x>>32));}
#endif
