#ifndef APP_H
#define APP_H

#include "boolean.h"
#include "cliParser.h"
#include "csvParser.h"
#include "save.h"

extern boolean run;
extern boolean isParsingData;

void processCommand(char *command, int commandLength);

void initializeData(const char *foldername);

void printData();

#endif
