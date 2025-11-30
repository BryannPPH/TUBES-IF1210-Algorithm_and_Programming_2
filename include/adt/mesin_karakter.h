#ifndef MESINKARAKTER_H
#define MESINKARAKTER_H

#include <stdio.h>
#include "boolean.h"

#define MARK ';'
#define COMMA ','
#define SPACE ' '
#define TAB '\t'
#define NEWLINE '\n'
#define ENDSTRING '\0'

extern char karakter_current;

extern boolean EOP;

extern FILE *file_pita;

void karakter_start(const char *file_name);

void karakter_advance();

boolean karakter_isBlank(char c);

boolean karakter_isDelimiter(char c);

#endif
