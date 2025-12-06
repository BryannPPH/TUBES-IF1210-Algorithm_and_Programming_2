#include "cli_parser.h"

#include "mesin_karakter.h"
#include "mesin_kata.h"

void cli_getCommand(char *cmd, int *commandLength) {
    int pos = 0; 

    karakter_start(NULL);   

    kata_ignoreBlanks();

    kata_start();

    while (!kata_end) {
        kata_ignoreBlanks();

        int flag = 0;
        int inWord = 0;
        for (int i = 0; i < kata_current.length; i++) {
            char ch = kata_current.buffer[i];
            if (ch != SPACE && ch != TAB) {
                cmd[pos++] = ch;
                if (!inWord) {
                    (*commandLength)++;
                    inWord = 1;
                }
                flag = 0;
            } else {
                if (!flag) {
                    cmd[pos++] = ' ';
                    flag = 1;
                }
                inWord = 0;
            }
        }

        kata_advance();
    }

    if (pos > 0 && cmd[pos-1] == ' ') pos--;

    cmd[pos] = '\0';
    
}

void cli_getInput(char *command, int maxLen) {
    int pos = 0;
    karakter_start(NULL);
    kata_ignoreBlanks();

    while (karakter_current != MARK && pos < maxLen - 1) {
        command[pos++] = karakter_current;
        karakter_advance();
    }
    command[pos] = '\0';
}

void cli_getKata(char *command, int X, char *word) {
    int pos = 0, currWord = 0, i = 0;

    while (command[i] != '\0') {
        if (currWord == X) {
            while (command[i] != ' ' && command[i] != '\0') {
                word[pos++] = command[i++];
            }
            break;
        }
        while (command[i] != ' ' && command[i] != '\0') i++;
        if (command[i] == ' ') i++; 
        currWord++;
    }
    word[pos] = '\0';
}
