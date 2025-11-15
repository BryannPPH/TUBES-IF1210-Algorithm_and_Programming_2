#include <stdio.h>

#include "app.h"
#include "cliParser.h"

boolean run = true;

int compareString(char *a, char *b) {
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0') {
        if (a[i] != b[i]) return 0;
        i++;
    }
    return (a[i] == b[i]);
}

void processCommand(char *command) {
    if (compareString(command, "q")) {
        run = false;
    }
}
