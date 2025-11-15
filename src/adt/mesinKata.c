#include <stdio.h>

#include "mesinKata.h"

boolean EndWord;
Word currentWord;
boolean CSV_MODE = false;

void setCSVMode(boolean mode) {
    CSV_MODE = mode;
}

void ignoreBlanks() {
    while (currentChar == BLANK) {
        advanceCharacter();
    }
}

void copyWord() {
    currentWord.Length = 0;
    while (currentChar != BLANK && currentChar != MARK) {
        if (currentWord.Length < NMax) {
            currentWord.TabWord[currentWord.Length++] = currentChar;
            advanceCharacter();
        }
        else
            break;
    }
    currentWord.TabWord[currentWord.Length] = '\0';
}

void ignoreCSVDelimiter() {
    while (currentChar == ',' || currentChar == '\n') {
        advanceCharacter();
    }
}

void copyWordCSV() {
    int i = 0;

    if (currentChar == '"') {
        advanceCharacter();

        while (currentChar != '"' && currentChar != MARK && currentChar != EOF && i < NMax - 1) {
            currentWord.TabWord[i++] = currentChar;
            advanceCharacter();
        }

        if (currentChar == '"') advanceCharacter();  
        if (currentChar == ',') advanceCharacter();
    } else {
        while (currentChar != ',' && currentChar != '\n' && currentChar != MARK && i < NMax - 1) {
            currentWord.TabWord[i++] = currentChar;
            advanceCharacter();
        }
        if (currentChar == ',') advanceCharacter();
    }

    currentWord.Length = i;
    currentWord.TabWord[i] = '\0';
}

void startWord() {
    if (CSV_MODE) {
        ignoreCSVDelimiter();
    } else {
        ignoreBlanks();
    }

    if (currentChar == MARK) {
        EndWord = true;
    } else {
        EndWord = false;
        if (CSV_MODE) copyWordCSV();
        else copyWord();
    }
}

void advanceWord() {
    if (CSV_MODE) {
        ignoreCSVDelimiter();
    } else {
        ignoreBlanks();
    }

    if (currentChar == MARK) {
        EndWord = true;
    }
    else {
        EndWord = false;
        if (CSV_MODE) copyWordCSV();
        else copyWord();

        if (!CSV_MODE) ignoreBlanks();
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
    int i;
    for (i = 0; i < w.Length && i < maxlen - 1; i++) {
        dest[i] = w.TabWord[i];
    }
    dest[i] = '\0';
}
