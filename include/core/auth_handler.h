#ifndef AUTH_HANDLER_H
#define AUTH_HANDLER_H

#include "user.h"

extern User *loggedInUser;

void auth_handleRegister();

void auth_handleLogin();

void auth_handleLogout();

void auth_handleProfile(char *username);

#endif