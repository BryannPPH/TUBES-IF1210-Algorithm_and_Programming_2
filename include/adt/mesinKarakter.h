#ifndef MESINKARAKTER_H
#define MESINKARAKTER_H

#include <stdio.h>
#include "boolean.h"

#define MARK ';'

extern char currentChar;
extern boolean EOP;
extern FILE *pita;

void startCharacter(const char *filename);

void advanceCharacter();

#endif
