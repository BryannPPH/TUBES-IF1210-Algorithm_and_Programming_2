#ifndef MESINKATA_H
#define MESINKATA_H

#include "mesin_karakter.h"
#include "boolean.h"

#define NMax 1024
#define BLANK ' '

typedef struct {
    char TabWord[NMax];
    int Length;
} Word;

extern Word currentWord;
extern boolean EndWord;

extern boolean CSV;

void setCSVMode(boolean mode);

// For CLI
void ignoreBlanks();    

void startWord();

void advanceWord();

void copyWord();

// For CSV
void ignoreCSVDelimiter();

void copyWordCSV();

// Helpers
int wordToInt(Word w);

void copyWordToString(Word w, char *dest, int maxlen);

#endif
