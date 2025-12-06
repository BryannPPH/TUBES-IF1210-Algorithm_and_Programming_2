#include "mesin_karakter.h"

char karakter_current;

boolean EOP;

FILE *file_pita = NULL;

boolean isEncrypted;

boolean encryptionMode;

static int retval;

void karakter_start(const char *filename) {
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
    retval = fscanf(file_pita, "%c", &karakter_current);

    if (retval == EOF) {
        karakter_current = MARK;
    }

    EOP = (karakter_current == MARK);

    if (karakter_current == MARK && encryptionMode == true) {
        if (retval == EOF) {
            EOP = true;
        } else {
            EOP = false;
        }
    }

    if (EOP && file_pita != stdin) {
        fclose(file_pita);
    }
}


boolean karakter_isBlank(char c) {
    return (c == SPACE || c == TAB || c == NEWLINE);
}

boolean karakter_isDelimiter(char c) {
    return (c == COMMA || c == NEWLINE);
}