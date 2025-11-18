#ifndef TIME_STAMP_H
#define TIME_STAMP_H

#include <time.h>
#include "boolean.h"

/** @brief adt sederhana buatan kita :) utk timestamp */
typedef struct TimeStamp {
    time_t epoch; // Format detik sejak 1 Januari 1970
    int year;
    int month;
    int day;
    int hour;
    int minute;
    int second;
} TimeStamp;

/** @brief Waktu sekarang */
TimeStamp timeStamp_now();

/** @brief Buat struct dari format "YYYY-MM-DD HH:MM:SS" */
TimeStamp timeStamp_fromString(char str[20]);

/** @brief Format keluaran "YYYY-MM-DD HH:MM:SS" */
void timeStamp_toString(TimeStamp t, char buffer[20]);

/** @return true jika t1 lebih awal dari t2 */
boolean timeStamp_earlier(TimeStamp t1, TimeStamp t2);

/** 
 * @brief membandingkan 2 timestamp sebagai pointer generik
 * @return 0 jika sama, 1 jika t1 lebih awal dr t2, -1 jika t2 lebih awal dr t1
 */
int timeStamp_cmp(const void *t1, const void *t2);

#endif