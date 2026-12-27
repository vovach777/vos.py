#ifndef SH_WCTYPE
#define SH_WCTYPE
#include <wchar.h>
typedef unsigned long wctype_t;
int iswalnum(wint_t), iswalpha(wint_t), iswblank(wint_t), iswcntrl(wint_t), iswdigit(wint_t), iswgraph(wint_t), iswlower(wint_t), iswprint(wint_t), iswpunct(wint_t), iswspace(wint_t), iswupper(wint_t), iswxdigit(wint_t);
wint_t towlower(wint_t), towupper(wint_t); wctype_t wctype(const char *); int iswctype(wint_t, wctype_t); int mbtowc(wchar_t *, const char *, size_t);
#define CHARCLASS_NAME_MAX 14
#define MB_CUR_MAX 4
#define MB_LEN_MAX 4
#endif
