#ifndef AUTH_H
#define AUTH_H

#include "user.h"

extern User *loggedInUser;

void auth_handleRegister(User **userList);

void auth_handleLogin(User **userList);

void auth_handleLogout();

void auth_handleProfile(User **userList, char *username);

#endif