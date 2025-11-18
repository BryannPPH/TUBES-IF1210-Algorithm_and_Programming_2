#ifndef SUBGRODDIT_H
#define SUBGRODDIT_H

#define MAX_NAME_LENGTH 256
#define MAX_SUB_ID 1000

#include "linked_list.h"
#include "boolean.h"

typedef struct Subgroddit {
    int id;
    char name[MAX_NAME_LENGTH];
    List *posts;
} Subgroddit;

extern Subgroddit *subgrodditList[MAX_SUB_ID];

/**
 * @brief Array of pointers ke objek Subgroddit.
 * Konsepnya subgrodditList[id] -> Subgroddit dengan id sesuai indexnya.
 * 
 * Kalau ga ada, subgrodditList[id] == NULL
 */
extern Subgroddit **subgrodditList;

Subgroddit *subgroddit_create(Subgroddit **subgrodditList, int id, char *name);

boolean subgroddit_nameAvailable(Subgroddit **subgrodditList, char *name);

Subgroddit *subgroddit_getByName(Subgroddit **subgrodditList, char *name);

Subgroddit *subgroddit_getById(Subgroddit **subgrodditList, int id);

#endif