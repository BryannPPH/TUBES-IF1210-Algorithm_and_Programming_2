#ifndef STRING_UTILS_H
#define STRING_UTILS_H

#include <stdlib.h>

/**
 * @brief Menghitung panjang string
 */
size_t str_length(const char *str);

/**
 * @brief Menyalin string sumber ke tujuan hingga null pada sumber atau maksimum n karakter
 */
char *str_copy(char *dest, const char *src, size_t n);

/**
 * @brief Membandingkan dua string secara leksikografis.
 */
int str_compare(const char *str1, const char *str2);

/**
 * @brief Komparator generik untuk pointer string (digunakan di sort).
 */
int str_cmp(const void *a, const void *b);

/**
 * @brief Menggabungkan sumber ke akhir tujuan hingga null pada sumber atau maksimum n karakter.
 */
char *str_concat(char *dest, const char *src, size_t n);

/**
 * @brief Mencari kemunculan karakter dalam string.
 */
char *str_chr(const char *str, int c);

/**
 * @brief Memecah string menjadi token berdasarkan delimiter.
 */
char *str_token(char *str, const char *delim);

/**
 * @brief Menghapus whitespace di awal dan akhir string.
 */
char *str_trim(char *str);

#endif