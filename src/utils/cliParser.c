#include <stdio.h>

#include "mesinKarakter.h"
#include "mesinKata.h"
#include "cliParser.h"

void getCommand(char *cmd) {
    int pos = 0; 

    startCharacter(NULL);   

    while (currentChar == '\n' || currentChar == BLANK) {
        advanceCharacter();
    }

    startWord();

    while (!EndWord) {
        for (int i = 0; i < currentWord.Length; i++) {
            if (pos < MAX_COMMAND - 1) {
                cmd[pos++] = currentWord.TabWord[i];
            }
        }

        if (pos < MAX_COMMAND - 1) {
            cmd[pos++] = ' ';
        }

        advanceWord();
    }

    if (pos > 0 && cmd[pos-1] == ' ') pos--;

    cmd[pos] = '\0';
}

