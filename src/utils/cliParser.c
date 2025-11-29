#include <stdio.h>

#include "mesinKarakter.h"
#include "mesinKata.h"
#include "cliParser.h"

void getCommand(char *cmd, int *commandLength)
{
    int pos = 0;

    startCharacter(NULL);

    ignoreBlanks();

    startWord();

    while (!EndWord)
    {
        ignoreBlanks();

        int flag = 0;
        int inWord = 0;
        for (int i = 0; i < currentWord.Length; i++)
        {
            char ch = currentWord.TabWord[i];
            if (ch != BLANK && ch != '\t')
            {
                cmd[pos++] = ch;
                if (!inWord)
                {
                    (*commandLength)++;
                    inWord = 1;
                }
                flag = 0;
            }
            else
            {
                if (!flag)
                {
                    cmd[pos++] = ' ';
                    flag = 1;
                }
                inWord = 0;
            }
        }

        advanceWord();
    }

    if (pos > 0 && cmd[pos - 1] == ' ')
        pos--;

    cmd[pos] = '\0';
}

void getInput(char *command, int maxLen)
{
    int pos = 0;
    startCharacter(NULL);
    ignoreBlanks();

    while (currentChar != MARK && pos < maxLen - 1)
    {
        command[pos++] = currentChar;
        advanceCharacter();
    }
    command[pos] = '\0';
}

void getWord(char *command, int X, char *word)
{
    int pos = 0, currWord = 0, i = 0;

    while (command[i] != '\0')
    {
        if (currWord == X)
        {
            while (command[i] != ' ' && command[i] != '\0')
            {
                word[pos++] = command[i++];
            }
            break;
        }
        while (command[i] != ' ' && command[i] != '\0')
            i++;
        if (command[i] == ' ')
            i++;
        currWord++;
    }
    word[pos] = '\0';
}
