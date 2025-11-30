#ifndef APP_H
#define APP_H

#include "boolean.h"
#include "cli_parser.h"
#include "csv_parser.h"
#include "save.h"
#include "user_interface.h"
#include "color.h"
#include "sistem_voting.h"
#include "social_command.h"

extern boolean run;
extern boolean isParsingData;

void processCommand(char *command, int commandLength);

void initializeData(const char *foldername);

void printData();

#endif
