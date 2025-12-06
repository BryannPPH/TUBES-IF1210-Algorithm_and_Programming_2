#include "mesin_karakter.h"

char karakter_current;

boolean EOP;

FILE *file_pita = NULL;
static const char *buffer_pita = NULL;
static int buffer_index = 0;
static boolean isBufferMode = false;

static int retval;

void karakter_startBuffer(const char *buffer) {
    isBufferMode = true;
    buffer_pita = buffer;
    buffer_index = 0;
    file_pita = NULL;

    karakter_current = buffer_pita[0];
    if (karakter_current == '\0') {
        karakter_current = MARK;
        EOP = true;
    } else {
        EOP = false;
    }
}

void karakter_resetMode() {
    isBufferMode = false;
    buffer_pita = NULL;
    buffer_index = 0;
    if (file_pita != NULL && file_pita != stdin) {
        file_pita = NULL;
    }
}

void karakter_start(const char *filename) {
    karakter_resetMode();

    if (filename == NULL) {
        file_pita = stdin;
    } else {
        file_pita = fopen(filename, "r");
        if (file_pita == NULL) {
            printf("Gabisa buka %s\n", filename);

            karakter_current = MARK;
            EOP = true;
            file_pita = stdin;
            return;
        }
    }

    karakter_advance();
}

void karakter_advance() {
    if (isBufferMode) {
        buffer_index++;
        karakter_current = buffer_pita[buffer_index];

        if (karakter_current == '\0') {
            karakter_current = MARK;
            EOP = true;
        }
        return;
    }

    if (file_pita == NULL) {
        karakter_current = MARK;
        EOP = true;
        return;
    }

    int retval_local = fscanf(file_pita, "%c", &karakter_current);

    if (retval_local == EOF) {
        karakter_current = MARK;
        EOP = true;
        if (file_pita != stdin && file_pita != NULL) {
            fclose(file_pita);
            file_pita = NULL;
        }
    } else {
        EOP = (karakter_current == MARK);
    }
}

boolean karakter_isBlank(char c) {
    return (c == SPACE || c == TAB || c == NEWLINE);
}

boolean karakter_isDelimiter(char c) {
    return (c == COMMA || c == NEWLINE);
}