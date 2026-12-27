/* fnmatch: UTF-8, and a backslash quotes inside of brackets too, as POSIX has it (musl's does not) */
#include <fnmatch.h>
#include <string.h>
#include <wctype.h>
static int next(const char *s, wchar_t *w) { if (!(*s & 0x80)) { *w = *s; return 1; } return mbtowc(w, s, 4); }
static const char *bracket(const char *p, wchar_t c, int fl, int *hit) {
    int inv = *p == '!' || *p == '^', first = 1, m = 0; wchar_t lo, hi, c2 = fl & FNM_CASEFOLD ? towlower(c) == c ? towupper(c) : towlower(c) : c;
    for (p += inv; *p != ']' || first; first = 0) {
        if (!*p) return 0;
        if (*p == '[' && p[1] == ':') { const char *e = strstr(p + 2, ":]"); char n[16]; if (e && e - p - 2 < 16) { memcpy(n, p + 2, e - p - 2); n[e - p - 2] = 0; m |= iswctype(c, wctype(n)) || iswctype(c2, wctype(n)); p = e + 2; continue; } }
        if (*p == '[' && (p[1] == '.' || p[1] == '=') && p[2] && p[3] == p[1] && p[4] == ']') { lo = p[2]; p += 5; }
        else { if (*p == '\\' && !(fl & FNM_NOESCAPE) && p[1]) p++; p += next(p, &lo); }
        hi = lo;
        if (*p == '-' && p[1] && p[1] != ']') { p++; if (*p == '\\' && !(fl & FNM_NOESCAPE) && p[1]) p++; p += next(p, &hi); }
        m |= c >= lo && c <= hi || c2 >= lo && c2 <= hi;
    }
    *hit = m != inv; return p + 1; }
int fnmatch(const char *p, const char *s, int fl) {
    const char *start = s, *sp = 0, *ss = 0; wchar_t c, w; int n;
#define DOT(s) (*(s) == '.' && fl & FNM_PERIOD && ((s) == start || fl & FNM_PATHNAME && (s)[-1] == '/'))
    for (;;) {
        if (*p == '*') { if (DOT(s)) goto back; while (*p == '*') p++; sp = p; ss = s; continue; }
        if (!*s) { if (!*p) return 0; return FNM_NOMATCH; }
        if (!*p) { if (fl & FNM_LEADING_DIR && *s == '/') return 0; goto back; }
        n = next(s, &c);
        if (*p == '?') { if (DOT(s) || c == '/' && fl & FNM_PATHNAME) goto back; p++; s += n; continue; }
        if (*p == '[') { int hit; const char *e = bracket(p + 1, c, fl, &hit); if (e) { if (!hit || DOT(s) || c == '/' && fl & FNM_PATHNAME) goto back; p = e; s += n; continue; } }
        { const char *q = p; int k; if (*q == '\\' && !(fl & FNM_NOESCAPE) && q[1]) q++; k = next(q, &w); if (w == c || fl & FNM_CASEFOLD && towlower(w) == towlower(c)) { p = q + k; s += n; continue; } }
    back:
        if (!sp || *ss == '/' && fl & FNM_PATHNAME || !*ss) return FNM_NOMATCH;
        ss += next(ss, &c); s = ss; p = sp;
    } }
