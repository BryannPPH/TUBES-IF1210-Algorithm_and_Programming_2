#ifndef CSVPARSER_H
#define CSVPARSER_H

#include "boolean.h"

extern boolean isParsingData;

void parseUserCSV(const char *filename);

void parsePostCSV(const char *filename);

void parseCommentCSV(const char *filename);

void parseVotingCSV(const char *filename);

void parseSocialCSV(const char *filename);

void parseSubgrodditCSV(const char *filename);


#endif
