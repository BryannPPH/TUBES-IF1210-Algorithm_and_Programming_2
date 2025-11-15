#include <stdio.h>

#include "../include/utils/app.h"

int main() {
    char command[MAX_COMMAND];

    for(;;) {
        printf(">> ");
        fflush(stdout);

        getCommand(command);

        if (command[0] == '\0') continue;

        printf("command: %s\n", command);
    }

    return 0;
}