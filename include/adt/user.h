#ifndef USER_H
#define USER_H

#include "boolean.h"

typedef struct {
    char id[8];                 
    char username[256];          
    char password[21];         
    int karma;                     
    char created_at[20];
} User;

typedef struct {
    User buffer[100];
    int length;
} UserList;

#endif