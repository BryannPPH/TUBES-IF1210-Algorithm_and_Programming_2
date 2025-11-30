#ifndef COMMENT_HANDLER_H
#define COMMENT_HANDLER_H

#include <stdio.h>
#include <stdlib.h>

#include "auth_handler.h"
#include "cli_parser.h"
#include "comment.h"
#include "post.h"
#include "string_utils.h"
#include "time_stamp.h"


void handleComment(char *command, int commandLength);

void handleDeleteComment(char *command, int commandLength);

#endif
