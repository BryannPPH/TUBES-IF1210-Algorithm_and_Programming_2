#include <stdio.h>
#include <stdlib.h>
#include "csvParser.h"

void parseUserCSV(const char *filename, User *userList[])
{
    startCharacter(filename);
    setCSVMode(true);

    /* Skip header */
    startWord();         
    advanceWord();       
    advanceWord();       
    advanceWord();       
    advanceWord();
    advanceWord();

    while (!EOP)
    {
        char idbuf[10];
        copyWordToString(currentWord, idbuf, sizeof(idbuf));

        int id = 0;
        for (int i = 4; idbuf[i] != '\0'; i++)
            id = id * 10 + (idbuf[i] - '0');

        advanceWord();

        char username[USERNAME_MAX_LENGTH];
        copyWordToString(currentWord, username, USERNAME_MAX_LENGTH);
        advanceWord();

        char password[PASSWORD_MAX_LENGTH];
        copyWordToString(currentWord, password, PASSWORD_MAX_LENGTH);
        advanceWord();

        int karma = wordToInt(currentWord);
        advanceWord();

        char tsbuf[25];
        copyWordToString(currentWord, tsbuf, sizeof(tsbuf));
        TimeStamp ts = timeStamp_fromString(tsbuf);

        if (id >= 0 && id < MAX_USER_ID) {
            user_create(userList, id, username, password, ts, karma);
        }

        startWord();
    }
}
