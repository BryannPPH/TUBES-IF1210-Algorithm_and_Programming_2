#ifndef AUTH_HANDLER_H
#define AUTH_HANDLER_H

#include "user.h"

extern User *loggedInUser;

/**
 * @brief Menangani proses registrasi user baru.
 */
void auth_handleRegister();

/**
 * @brief Menangani proses login user.
 */
void auth_handleLogin();

/**
 * @brief Menangani logout user yang sedang aktif.
 */
void auth_handleLogout();

/**
 * @brief Menampilkan profil user tertentu.
 * @param username Username yang ingin dilihat.
 */
void auth_handleProfile(char *username);

#endif