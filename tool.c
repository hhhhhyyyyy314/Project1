#include <stdio.h>
#include <time.h>

static void format_time_t(time_t t, char* buf, size_t bufsz)
{
    if (buf == NULL || bufsz == 0) return;
#if defined(_WIN32) || defined(_WIN64)
    struct tm tm;
    if (localtime_s(&tm, &t) == 0) {
        strftime(buf, bufsz, "%Y年%m月%d日 %H:%M:%S", &tm);
        return;
    }
#else
    struct tm tm;
    if (localtime_r(&t, &tm) != NULL) {
        strftime(buf, bufsz, "%Y年%m月%d日 %H:%M:%S", &tm);
        return;
    }
#endif
    buf[0] = '\0';
}