#include "user.h"

#include <stdlib.h>

#include "string_utils.h"
#include "search_handler.h"

User *userList[MAX_USER_ID] = { NULL };

User *user_create(User **userList, int id, char *username, char *password, TimeStamp created_at, int karma) {
    User *newUser = (User *)malloc(sizeof(User));
    if (newUser == NULL) {
        return NULL;
    }
    newUser->id = id;
    str_copy(newUser->username, username, USERNAME_MAX_LENGTH);
    str_copy(newUser->password, password, PASSWORD_MAX_LENGTH);
    newUser->created_at = created_at;
    newUser->karma = karma;
    userList[id] = newUser;
    
    search_indexUser(username, newUser);
    
    return newUser;
}

void user_delete(int id) {
    if (userList[id] != NULL) {
        free(userList[id]);
        userList[id] = NULL;
    }
}

boolean user_usernameAvailable(User **userList, char *username) {
    for (int i = 0; i < MAX_USER_ID; i++) {
        if (userList[i] != NULL && str_compare(userList[i]->username, username) == 0) {
            return false;
        }
    }
    return true;
}

User *user_getByUsername(User **userList, char *username) {
    for (int i = 0; i < MAX_USER_ID; i++) {
        if (userList[i] != NULL && str_compare(userList[i]->username, username) == 0) {
            return userList[i];
        }
    }
    return NULL;
}

User *user_getById(User **userList, int id) {
    if (id < 0 || id >= MAX_USER_ID) {
        return NULL;
    }
    return userList[id];
}
