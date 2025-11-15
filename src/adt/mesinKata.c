#include <stdio.h>
#include <string.h>

#include "mesinKata.h"

boolean EndWord;
Word currentWord;
boolean CSV_MODE = false;

void SetCSVMode(boolean mode) {
    CSV_MODE = mode;
}

void IgnoreBlanks() {
    while (currentChar == BLANK)
    {
        ADVANCE();
    }
}

void CopyWord() {
    currentWord.Length = 0;
    while (currentChar != BLANK && currentChar != MARK && currentChar != '\n')
    {
        if (currentWord.Length < NMax)
        {
            currentWord.TabWord[currentWord.Length++] = currentChar;
            ADVANCE();
        }
        else
            break;
    }
    currentWord.TabWord[currentWord.Length] = '\0';
}

void IgnoreCSVDelimiter() {
    while (currentChar == ',' || currentChar == '\n')
    {
        ADVANCE();
    }
}

void CopyWordCSV() {
    int i = 0;

    if (currentChar == '"') {
        ADVANCE();

        while (currentChar != '"' && currentChar != MARK && currentChar != EOF && i < NMax - 1)
        {
            currentWord.TabWord[i++] = currentChar;
            ADVANCE();
        }

        if (currentChar == '"') ADVANCE();  
        if (currentChar == ',') ADVANCE();
    }
    else {
        while (currentChar != ',' && currentChar != '\n' && currentChar != MARK && i < NMax - 1)
        {
            currentWord.TabWord[i++] = currentChar;
            ADVANCE();
        }
        if (currentChar == ',') ADVANCE();
    }

    currentWord.Length = i;
    currentWord.TabWord[i] = '\0';
}

void STARTWORD() {
    START(NULL);

    if (CSV_MODE)
        IgnoreCSVDelimiter();
    else
        IgnoreBlanks();

    if (currentChar == MARK)
    {
        EndWord = true;
    }
    else
    {
        EndWord = false;
        if (CSV_MODE) CopyWordCSV();
        else CopyWord();
    }
}

void ADVANCEWORD() {
    if (CSV_MODE)
        IgnoreCSVDelimiter();
    else
        IgnoreBlanks();

    if (currentChar == MARK)
    {
        EndWord = true;
    }
    else
    {
        EndWord = false;
        if (CSV_MODE) CopyWordCSV();
        else CopyWord();

        if (!CSV_MODE) IgnoreBlanks();
    }
}

int wordToInt(Word w) {
    int val = 0;
    int sign = 1;
    int i = 0;

    if (w.Length == 0) return 0;

    if (w.TabWord[0] == '-') {
        sign = -1;
        i++;
    }

    for (; i < w.Length; i++) {
        if (w.TabWord[i] >= '0' && w.TabWord[i] <= '9') {
            val = val * 10 + (w.TabWord[i] - '0');
        }
    }

    return sign * val;
}

void copyWordToString(Word w, char *dest, int maxlen) {
    int len = (w.Length < maxlen - 1) ? w.Length : maxlen - 1;
    memcpy(dest, w.TabWord, len);
    dest[len] = '\0';
}
