#include <stdio.h>

#include "auth_handler.h"
#include "mesin_kata.h"
#include "csv_parser.h"
#include "cli_parser.h"
#include "user_interface.h"
#include "app.h"

int main(int argc, char *argv[]) {
    if (argc < 2) {
        initializeData("data/file1");
    } else {
        initializeData(argv[1]);
    }

    char command[MAX_INPUT];
    printData();
    ui_printTitle();
    ui_printSeparatorFull();

    while (run) {
        int commandLength = 0;
        if (loggedInUser != NULL) {
            printf(CYAN "[%s] >> " RESET, loggedInUser->username);
        } else {
            printf(GREEN "[Guest] >> " RESET);
        }
        cli_getCommand(command, &commandLength);
        printf(RESET);
        if (command[0] == '\0') continue;
        processCommand(command, commandLength);
        printf("\n");
    }

    return 0;
}