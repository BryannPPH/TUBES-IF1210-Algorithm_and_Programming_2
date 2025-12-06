#ifndef MESINKATA_H
#define MESINKATA_H

#include "mesin_karakter.h"
#include "boolean.h"

#define MAX_INPUT 1024

typedef struct Kata {
    char buffer[MAX_INPUT];
    int length;
} Kata;

extern Kata kata_current;

extern boolean kata_end;

extern boolean isCSV;

// For CLI

/**
 * @brief Melewati karakter blank sebelum membaca kata pada mode CLI.
 */
void kata_ignoreBlanks();    

/**
 * @brief Memulai mesin kata pada mode CLI.
 */
void kata_start();

/**
 * @brief Berpindah ke kata berikutnya.
 */
void kata_advance();

/**
 * @brief Menyalin karakter yang sedang ditunjuk ke buffer kata.
 */
void kata_copy();

// For CSV

/**
 * @brief Mengaktifkan atau menonaktifkan mode parsing CSV.
 * @param mode true untuk CSV, false untuk mode biasa.
 */
void kata_setCSVMode(boolean mode);

/**
 * @brief Mengabaikan delimiter CSV sebelum membaca kolom berikutnya.
 */
void kata_ignoreDelimiter();

/**
 * @brief Menyalin nilai kolom CSV ke buffer kata.
 */
void kata_copyCSV();

// Helpers

/**
 * @brief Mengubah Kata menjadi bilangan bulat.
 * @param w Kata yang akan dikonversi.
 * @return Nilai integer hasil konversi.
 */
int kata_toInteger(Kata w);

/**
 * @brief Menyalin Kata ke string tujuan.
 * @param w Kata sumber.
 * @param dest Buffer tujuan.
 * @param maxlen Kapasitas maksimum buffer tujuan.
 */
void kata_toString(Kata w, char *dest, int maxlen);

#endif
