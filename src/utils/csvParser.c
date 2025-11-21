#include "csvParser.h"

// void parseUserCSV(const char *filename, UserList *list) {
//     list->length = 0;

//     startCharacter(filename);     
//     setCSVMode(true);   

//     //skip header
//     startWord();         
//     advanceWord();       
//     advanceWord();       
//     advanceWord();       
//     advanceWord();
//     advanceWord();       

//     while (!EOP) {
//         User u;

//         copyWordToString(currentWord, u.id, sizeof(u.id));
//         advanceWord();

//         copyWordToString(currentWord, u.username, sizeof(u.username));
//         advanceWord();

//         copyWordToString(currentWord, u.password, sizeof(u.password));
//         advanceWord();

//         u.karma = wordToInt(currentWord);
//         advanceWord();

//         copyWordToString(currentWord, u.created_at, sizeof(u.created_at));

//         list->buffer[list->length++] = u;

//         startWord();
//     }
// }
