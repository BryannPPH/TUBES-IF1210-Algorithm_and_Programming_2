#ifndef SOCIAL_COMMANDS_H
#define SOCIAL_COMMANDS_H

#include "../adt/boolean.h"
#include "../adt/social.h"
#include "../adt/user.h"
#include <stdio.h>
#include "../utils/string_utils.h"
#include "../adt/linked_list.h"
#include "auth.h"

void followUser(int targetID);
void unfollowUser(int targetID);
void removeFollower(int targetID);
void viewFollowers(int userID);
void viewFollowing(int userID);

#endif