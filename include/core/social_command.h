#ifndef SOCIAL_COMMANDS_H
#define SOCIAL_COMMANDS_H

#include "../adt/boolean.h"
#include "../adt/social.h"
#include "../adt/user.h"
#include <stdio.h>
#include "../utils/string_utils.h"
#include "../adt/linked_list.h"

void followUser(User currentUser, User targetUser);
void unfollowUser(User currentUser, User targetUser);
void removeFollower(User currentUser, User targetUser);
void viewFollowers(User user);
void viewFollowing(User user);

#endif