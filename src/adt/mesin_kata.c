#include <stdio.h>

#include "mesin_kata.h"

boolean kata_end;

Kata kata_current;

boolean isCSV = false;

void kata_setCSVMode(boolean mode) {
    isCSV = mode;
}

void kata_ignoreBlanks() {
    while (karakter_isBlank(karakter_current)) {
        karakter_advance();
    }
}

void kata_copy() {
    kata_current.length = 0;
    while (!karakter_isBlank(karakter_current) && karakter_current != MARK) {
        if (kata_current.length < MAX_INPUT) {
            kata_current.buffer[kata_current.length++] = karakter_current;
            karakter_advance();
        }
        else
            break;
    }
    kata_current.buffer[kata_current.length] = '\0';
}

void kata_ignoreDelimiter() {
    while (karakter_isDelimiter(karakter_current)) {
        karakter_advance();
    }
}

void kata_copyCSV() {
    int i = 0;

    if (karakter_current == '"') {
        karakter_advance();

        while (karakter_current != '"' && karakter_current != MARK && karakter_current != EOF && i < MAX_INPUT - 1) {
            kata_current.buffer[i++] = karakter_current;
            karakter_advance();
        }

        if (karakter_current == '"') karakter_advance();  
        if (karakter_current == ',') karakter_advance();
    } else {
        while (karakter_current != ',' && karakter_current != '\n' && karakter_current != MARK && i < MAX_INPUT - 1) {
            kata_current.buffer[i++] = karakter_current;
            karakter_advance();
        }
        if (karakter_current == ',') karakter_advance();
    }

    kata_current.length = i;
    kata_current.buffer[i] = '\0';
}

void kata_start() {
    if (isCSV) {
        kata_ignoreDelimiter();
    } else {
        kata_ignoreBlanks();
    }

    if (karakter_current == MARK) {
        kata_end = true;
    } else {
        kata_end = false;
        if (isCSV) kata_copyCSV();
        else kata_copy();
    }
}

void kata_advance() {
    if (isCSV) {
        kata_ignoreDelimiter();
    } else {
        kata_ignoreBlanks();
    }

    if (karakter_current == MARK) {
        kata_end = true;
    }
    else {
        kata_end = false;
        if (isCSV) kata_copyCSV();
        else kata_copy();

        if (!isCSV) kata_ignoreBlanks();
    }
}

int kata_toInteger(Kata w) {
    int val = 0;
    int sign = 1;
    int i = 0;

    if (w.length == 0) return 0;

    if (w.buffer[0] == '-') {
        sign = -1;
        i++;
    }

    for (; i < w.length; i++) {
        if (w.buffer[i] >= '0' && w.buffer[i] <= '9') {
            val = val * 10 + (w.buffer[i] - '0');
        }
    }

    return sign * val;
}

void kata_toString(Kata w, char *dest, int maxlen) {
    int i;
    for (i = 0; i < w.length && i < maxlen - 1; i++) {
        dest[i] = w.buffer[i];
    }
    dest[i] = '\0';
}
