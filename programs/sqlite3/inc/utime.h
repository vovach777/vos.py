struct utimbuf { long actime, modtime; }; int utime(const char *, const struct utimbuf *); int utimes(const char *, const struct timeval *);
