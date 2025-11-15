#include "csvParser.h"

void parseUserCSV(const char *filename, UserList *list) {
    list->length = 0;

    START(filename);     
    SetCSVMode(true);   

    //skip header
    STARTWORD();         
    ADVANCEWORD();       
    ADVANCEWORD();       
    ADVANCEWORD();       
    ADVANCEWORD();
    ADVANCEWORD();       

    while (!EOP) {
        User u;

        copyWordToString(currentWord, u.id, sizeof(u.id));
        ADVANCEWORD();

        copyWordToString(currentWord, u.username, sizeof(u.username));
        ADVANCEWORD();

        copyWordToString(currentWord, u.password, sizeof(u.password));
        ADVANCEWORD();

        u.karma = wordToInt(currentWord);
        ADVANCEWORD();

        copyWordToString(currentWord, u.created_at, sizeof(u.created_at));

        list->buffer[list->length++] = u;

        STARTWORD();
    }
}
