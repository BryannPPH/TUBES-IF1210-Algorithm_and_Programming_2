#ifndef CLI_PARSER_H
#define CLI_PARSER_H

#define MAX_COMMAND 1024

void getCommand(char *command, int *commandLength);

void getInput(char *command, int maxLen);

void getWord(char *command, int X, char *word);

#endif
