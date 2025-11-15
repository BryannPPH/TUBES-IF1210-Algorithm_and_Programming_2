#ifndef MESINKATA_H
#define MESINKATA_H

#include "mesinKarakter.h"
#include "boolean.h"

#define NMax 300
#define BLANK ' '

typedef struct {
    char TabWord[NMax];
    int Length;
} Word;

extern Word currentWord;
extern boolean EndWord;

extern boolean CSV;

void SetCSVMode(boolean mode);

// For CLI
void IgnoreBlanks();    

void STARTWORD();

void ADVANCEWORD();

void CopyWord();

// For CSV
void IgnoreCSVDelimiter();

void CopyWordCSV();

// Helpers
int wordToInt(Word w);

void copyWordToString(Word w, char *dest, int maxlen);

#endif
