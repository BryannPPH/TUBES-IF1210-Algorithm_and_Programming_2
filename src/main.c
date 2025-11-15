#include <stdio.h>

#include "../include/utils/app.h"

int main() {
    char command[MAX_COMMAND];

    while(run) {
        printf(">> ");

        getCommand(command);

        if (command[0] == '\0') continue;

        processCommand(command);

        printf("command: %s\n", command);
    }

    return 0;
}