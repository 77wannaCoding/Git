#include "tool.h"
#include <time.h>
#include <string.h>
#include <stdio.h>

void clear_input_buffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}



char* timeToString(time_t timeVal, char* buf) {
    struct tm timeinfo;  
    errno_t err = localtime_s(&timeinfo, &timeVal);  
    if (err != 0) {
        strcpy_s(buf, MAX_LINE, "1970-01-01 00:00:00"); // 默认值，防止崩溃
        return buf;
    }
    // 格式化为：年-月-日 时:分:秒
    strftime(buf, MAX_LINE, "%Y-%m-%d %H:%M:%S", &timeinfo);
    return buf;
}

time_t stringToTime(const char* timeStr) {
    struct tm tm;
    memset(&tm, 0, sizeof(struct tm));
    sscanf_s(timeStr, "%d-%d-%d %d:%d:%d",
        &tm.tm_year, &tm.tm_mon, &tm.tm_mday,
        &tm.tm_hour, &tm.tm_min, &tm.tm_sec);
    tm.tm_year -= 1900;
    tm.tm_mon -= 1;
    return mktime(&tm);
}