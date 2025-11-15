#ifndef SET_H
#define SET_H

#include "boolean.h"

#define RED 0
#define BLACK 1

typedef struct SetNode {
    boolean color;
    int id;
    void *obj;
    SetNode *left;
    SetNode *right;
    SetNode *parent;
} SetNode;


typedef struct Set {
    SetNode *root;
    int size;
} Set;

Set *set_create();

void set_delete(Set *s);

boolean set_contains(Set *s, int obj_id);

void *set_find(Set *s, int obj_id);

boolean set_insert(Set *s, void *obj, int id);

boolean set_remove(Set *s, int id);

#endif