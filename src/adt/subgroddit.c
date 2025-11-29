#include "subgroddit.h"

#include <stdlib.h>
#include "string_utils.h"

Subgroddit *subgrodditList[MAX_SUB_ID] = { NULL };

Subgroddit *subgroddit_create(Subgroddit **subgrodditList, int id, char *name) {
    if (id < 0 || id >= MAX_SUB_ID || name == NULL) {
        return NULL;
    }

    Subgroddit *newSubgroddit = (Subgroddit *)malloc(sizeof(Subgroddit));
    if (newSubgroddit == NULL) {
        return NULL;
    }
    newSubgroddit->id = id;
    str_copy(newSubgroddit->name, name, MAX_NAME_LENGTH);
    newSubgroddit->posts = list_create();
    if (newSubgroddit->posts == NULL) {
        free(newSubgroddit);
        return NULL;
    }

    subgrodditList[id] = newSubgroddit;
    return newSubgroddit;
}

boolean subgroddit_nameAvailable(Subgroddit **subgrodditList, char *name) {
    for (int i = 0; i < MAX_SUB_ID; i++) {
        if (subgrodditList[i] != NULL && str_compare(subgrodditList[i]->name, name) == 0) {
            return false;
        }
    }
    return true;
}

Subgroddit *subgroddit_getByName(Subgroddit **subgrodditList, char *name) {
    for (int i = 0; i < MAX_SUB_ID; i++) {
        if (subgrodditList[i] != NULL && str_compare(subgrodditList[i]->name, name) == 0) {
            return subgrodditList[i];
        }
    }
    return NULL;
}

Subgroddit *subgroddit_getById(Subgroddit **subgrodditList, int id) {
    if (id >= 0 && id < MAX_SUB_ID) {
        return subgrodditList[id];
    }
    return NULL;
}
