#ifndef CSVPARSER_H
#define CSVPARSER_H

#include <stdio.h>
#include "user.h"
#include "mesinKata.h"
#include "time_stamp.h"

void parseUserCSV(const char *filename, User *userList[]);

#endif
