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

/**
 * @brief Waktu sekarang.
 * @return TimeStamp sekarang.
 */
TimeStamp timeStamp_now();

/**
 * @brief Membuat TimeStamp dari string format "YYYY-MM-DD HH:MM:SS".
 * @param str Buffer sumber (20 karakter)
 * @return TimeStamp hasil parsing.
 */
TimeStamp timeStamp_fromString(char str[20]);

/**
 * @brief Mengubah TimeStamp menjadi string "YYYY-MM-DD HH:MM:SS".
 * @param t TimeStamp yang akan diformat.
 * @param buffer Buffer tujuan (20 karakter)
 */
void timeStamp_toString(TimeStamp t, char buffer[20]);

/**
 * @brief Membandingkan apakah t1 terjadi sebelum t2.
 * @param t1 TimeStamp pertama.
 * @param t2 TimeStamp kedua.
 * @return true jika t1 lebih awal dari t2.
 */
boolean timeStamp_earlier(TimeStamp t1, TimeStamp t2);

/**
 * @brief Fungsi pembanding generik untuk dua TimeStamp.
 * @param t1 Pointer ke TimeStamp pertama.
 * @param t2 Pointer ke TimeStamp kedua.
 * @return 0 jika sama, >0 jika t1 lebih dulu, <0 jika t2 lebih dulu.
 */
int timeStamp_cmp(const void *t1, const void *t2);

#endif