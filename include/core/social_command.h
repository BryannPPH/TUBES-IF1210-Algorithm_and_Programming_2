#ifndef SOCIAL_COMMANDS_H
#define SOCIAL_COMMANDS_H

#include <stdio.h>

void followUser(int targetID);

void unfollowUser(int targetID);

void viewFollowers(int userID);

void viewFollowing(int userID);

#endif