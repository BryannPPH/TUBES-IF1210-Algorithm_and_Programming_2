#include <stdio.h>

#include "mesin_kata.h"

#include "auth_handler.h"

#include "load.h"
#include "app.h"
#include "cli_parser.h"
#include "csv_parser.h"
#include "user_interface.h"
#include "search_handler.h"

int main(int argc, char *argv[]) {
    search_init();

    if (argc < 2) {
        load("data/sample2");
    } else {
        load(argv[1]);
    }

    char command[MAX_INPUT];
    ui_printTitle();
    ui_printSeparatorFull();
    ui_commandHelper();
    ui_printSeparatorFull();

    while (run) {
        ui_printUserInfo();
        int commandLength = 0;
        if (loggedInUser != NULL) {
            printf(CYAN ">> " RESET);
        } else {
            printf(GREEN "[Guest] >> " RESET);
        }
        cli_getCommand(command, &commandLength);
        printf(RESET);
        if (command[0] == '\0') continue;
        app_handleCommand(command, commandLength);
        printf("\n");

        ui_printSeparatorFull();
    }


    search_destroy();

    return 0;
}