#include <stdio.h>

#include "mesinKarakter.h"
#include "mesinKata.h"
#include "cliParser.h"

void getCommand(char *cmd) {
    int pos = 0; 

    startCharacter(NULL);   

    ignoreBlanks();

    startWord();

    while (!EndWord) {
        ignoreBlanks();

        int flag = 0;
        for (int i = 0; i < currentWord.Length; i++) {
            char ch = currentWord.TabWord[i];
            if (ch != BLANK && ch != '\t') {
                cmd[pos++] = ch;
                flag = 0;
            } else if (!flag) {
                cmd[pos++] = ' ';
                flag = 1;
            }
        }

        advanceWord();
    }

    if (pos > 0 && cmd[pos-1] == ' ') pos--;

    cmd[pos] = '\0';
    
}

void getInput(char *cmd, int maxLen) {
    int pos = 0;
    startCharacter(NULL);
    ignoreBlanks();

    while (currentChar != MARK && pos < maxLen - 1) {
        cmd[pos++] = currentChar;
        advanceCharacter();
    }
    cmd[pos] = '\0';
}
