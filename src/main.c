#include <stdio.h>

#include "app.h"

int main(int argc, char *argv[])
{
    sv = sistem_voting_create();
    if (argc < 2)
    {
        initializeData("data/file1");
    }
    else
    {
        initializeData(argv[1]);
    }

    char command[MAX_INPUT];
    printData();
    printTitle();

    while (run)
    {
        int commandLength = 0;
        printf(YELLOW ">> ");

        cli_getCommand(command, &commandLength);

        printf(RESET);

        printf(RESET);

        if (command[0] == '\0')
            continue;

        processCommand(command, commandLength);

        printf(BLUE "\n=========================================================================================================\n" RESET);
    }

    return 0;
}