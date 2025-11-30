#ifndef CSVPARSER_H
#define CSVPARSER_H

#include <stdio.h>
#include "user.h"
#include "voting.h"
#include "post.h"
#include "comment.h"
#include "social.h"
#include "subgroddit.h"


#include "mesin_kata.h"
#include "time_stamp.h"
#include "string_utils.h"

void parseUserCSV(const char *filename, User *userList[]);

void parsePostCSV(const char *filename, Post *postList[]);

void parseCommentCSV(const char *filename, Post *postList[]);

void parseVotingCSV(const char *filename, Post *postList[]);

void parseSocialCSV(const char *filename, Social *social);

void parseSubgrodditCSV(const char *filename, Subgroddit *subgrodditList[]);

#endif
