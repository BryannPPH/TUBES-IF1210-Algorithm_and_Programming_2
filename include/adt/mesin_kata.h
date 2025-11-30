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
void kata_ignoreBlanks();    

void kata_start();

void kata_advance();

void kata_copy();

// For CSV
void kata_setCSVMode(boolean mode);

void kata_ignoreDelimiter();

void kata_copyCSV();

// Helpers


int kata_toInteger(Kata w);

void kata_toString(Kata w, char *dest, int maxlen);

#endif
