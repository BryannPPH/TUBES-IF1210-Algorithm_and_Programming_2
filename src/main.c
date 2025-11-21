#include <stdio.h>

#include "../include/utils/app.h"

int main() {
    char command[MAX_COMMAND];
    printf("a");
    initUserList(userList);
    printf("a");
    parseUserCSV("data/user.csv", userList);
    printf("a");

    for (int i = 0; i < MAX_USER_ID; i++) {
        if(userList[i] == NULL) continue;
        printf("ID: %d\n", userList[i]->id);
        printf("Username: %s\n", userList[i]->username);
        printf("Password: %s\n", userList[i]->password);
        printf("Karma: %d\n", userList[i]->karma);
        char buf[20];
        timeStamp_toString(userList[i]->created_at, buf);
        printf("Created At: %s\n", buf);
        printf("\n");
    }

    while(run) {
        printf(">> ");

        getCommand(command);

        if (command[0] == '\0') continue;

        processCommand(command);

        printf("command: %s\n", command);
    }

    return 0;
}