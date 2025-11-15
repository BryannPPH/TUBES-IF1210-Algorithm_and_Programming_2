#ifndef APP_H
#define APP_H

#include "boolean.h"
#include "user.h"
#include "cliParser.h"
#include "csvParser.h"

extern boolean run;

int compareString(char *a, char *b);

void processCommand(char *command);

#endif
