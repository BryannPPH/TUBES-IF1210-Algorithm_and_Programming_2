#ifndef USER_H
#define USER_H

#include "time_stamp.h"
#include "linked_list.h"

#define USERNAME_MAX_LENGTH 256
#define PASSWORD_MAX_LENGTH 21
#define TIME_STAMP_LENGTH 20
#define MAX_USER_ID 1000

typedef struct User {
    int id;
    char username[USERNAME_MAX_LENGTH]; 
    char password[PASSWORD_MAX_LENGTH];
    TimeStamp created_at;
    int karma;
} User;

/**
 * @brief Array of pointers ke objek User.
 * Konsepnya userList[id] -> User dengan id sesuai indexnya.
 * 
 * Kalau ga ada, userList[id] == NULL
 */
extern User *userList[MAX_USER_ID];

User *user_create(User **userList, int id, char *username, char *password, TimeStamp created_at, int karma);

boolean user_usernameAvailable(User **userList, char *username);

User *user_getByUsername(User **userList, char *username);

User *user_getById(User **userList, int id);

void initUserList(User *userList[]);

#endif