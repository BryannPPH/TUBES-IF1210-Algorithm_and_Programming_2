#include "time_stamp.h"

#include <stdio.h>

TimeStamp timeStamp_now() {
    TimeStamp ts;
    time(&ts.epoch);
    struct tm *t = localtime(&ts.epoch);
    ts.year = t->tm_year + 1900;
    ts.month = t->tm_mon + 1;
    ts.day = t->tm_mday;
    ts.hour = t->tm_hour;
    ts.minute = t->tm_min;
    ts.second = t->tm_sec;
    return ts;
}

TimeStamp timeStamp_fromString(char str[20]) {
    TimeStamp ts;
    ts.year = (str[0] - '0') * 1000 + (str[1] - '0') * 100 + (str[2] - '0') * 10 + (str[3] - '0');
    ts.month = (str[5] - '0') * 10 + (str[6] - '0');
    ts.day = (str[8] - '0') * 10 + (str[9] - '0');
    ts.hour = (str[11] - '0') * 10 + (str[12] - '0');
    ts.minute = (str[14] - '0') * 10 + (str[15] - '0');
    ts.second = (str[17] - '0') * 10 + (str[18] - '0');

    struct tm t = {0};
    t.tm_year = ts.year - 1900;
    t.tm_mon = ts.month - 1;
    t.tm_mday = ts.day;
    t.tm_hour = ts.hour;
    t.tm_min = ts.minute;
    t.tm_sec = ts.second;
    ts.epoch = mktime(&t);

    return ts;
}

void timeStamp_toString(TimeStamp t, char buffer[20]) {
    sprintf(buffer, "%04d-%02d-%02d %02d:%02d:%02d", t.year, t.month, t.day, t.hour, t.minute, t.second);
}

boolean timeStamp_earlier(TimeStamp t1, TimeStamp t2) {
    return difftime(t1.epoch, t2.epoch) < 0;
}

int timeStamp_cmp(const void *t1, const void *t2) {
    TimeStamp *ts1 = (TimeStamp *)t1;
    TimeStamp *ts2 = (TimeStamp *)t2;

    if (difftime(ts1->epoch, ts2->epoch) < 0) return 1;
    if (difftime(ts1->epoch, ts2->epoch) > 0) return -1;
    return 0;
}