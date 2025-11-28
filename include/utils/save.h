#ifndef SAVE_H
#define SAVE_H

#include "user.h"
#include "post.h"
#include "comment.h"
#include "subgroddit.h"
#include "social.h"
#include "string_utils.h"
#include "time_stamp.h"

void saveData(const char *folderName);

void saveDataHandler();

#endif