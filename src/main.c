#include <stdio.h>

#include "app.h"

int main(int argc, char *argv[]) {
    if (argc < 2) {
        initializeData("data/file1");
    } else {
        initializeData(argv[1]);
    }

    char command[MAX_COMMAND];
    
    printData();

    while(run) {
        printf(">> ");

        getCommand(command);

        if (command[0] == '\0') continue;

        processCommand(command);

        printf("command: %s\n", command);
    }

    return 0;
}