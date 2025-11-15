#ifndef APP_H
#define APP_H

#include "boolean.h"
#include "cliParser.h"

extern boolean run;

int compareString(char *a, char *b);

void processCommand(char *command);

#endif
