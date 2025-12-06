#include "subgroddit.h"

#include <stdlib.h>

#include "string_utils.h"
#include "search_handler.h"

Subgroddit *subgrodditList[MAX_SUB_ID] = { NULL };

Subgroddit *subgroddit_create(int id, char *name) {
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

    search_indexSubgroddit(name, newSubgroddit);

    return newSubgroddit;
}

boolean subgroddit_isFull() {
    return subgrodditList[MAX_SUB_ID - 1] != NULL;
}

int subgroddit_availableId() {
    int i = 1;
    while (i < MAX_SUB_ID && subgrodditList[i] != NULL) {
        i++;
    }
    return i;
}

boolean subgroddit_nameAvailable(char *name) {
    for (int i = 0; i < MAX_SUB_ID; i++) {
        if (subgrodditList[i] != NULL && str_compare(subgrodditList[i]->name, name) == 0) {
            return false;
        }
    }
    return true;
}

Subgroddit *subgroddit_getByName(char *name) {
    for (int i = 0; i < MAX_SUB_ID; i++) {
        if (subgrodditList[i] != NULL && str_compare(subgrodditList[i]->name, name) == 0) {
            return subgrodditList[i];
        }
    }
    return NULL;
}

Subgroddit *subgroddit_getById(int id) {
    if (id >= 0 && id < MAX_SUB_ID) {
        return subgrodditList[id];
    }
    return NULL;
}

void subgroddit_delete(int subgroddit_id) {
    if (subgrodditList[subgroddit_id] == NULL){
        return;
    }

    Subgroddit *sg = subgrodditList[subgroddit_id];

    if (sg->posts != NULL) {
        list_delete(sg->posts);
    }

    free(sg);
    subgrodditList[subgroddit_id] = NULL;
}
