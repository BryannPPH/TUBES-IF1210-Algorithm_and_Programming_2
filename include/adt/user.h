#ifndef USER_H
#define USER_H

#include "time_stamp.h"
#include "linked_list.h"

#define DEFAULT_MAX_LENGTH 256
#define PASWORD_MAX_LENGTH 21
#define TIME_STAMP_LENGTH 20
#define MAX_USER_ID 1000

typedef struct User {
    int id;
    char username[DEFAULT_MAX_LENGTH]; 
    char password[PASWORD_MAX_LENGTH];
    TimeStamp created_at;
    int karma;
} User;

/**
 * @brief Array of pointers ke objek User.
 * Konsepnya userList[id] -> User dengan id sesuai indexnya.
 * 
 * Kalau ga ada, userList[id] == NULL
 */
extern User **userList;

User *user_create(User **userList, int id, char *username, char *password, TimeStamp created_at, int karma);

void user_delete(User **userList, int id);

boolean user_usernameAvailable(User **userList, char *username);

User *user_getByUsername(User **userList, char *username);

User *user_getById(User **userList, int id);

#endif