#ifndef APP_H
#define APP_H

#include "boolean.h"
#include "cliParser.h"
#include "csvParser.h"

extern boolean run;
extern boolean isParsingData;

int compareString(char *a, char *b);

void processCommand(char *command);

void initializeData(const char *foldername);

void printData();

#endif
