#include "set.h"
#include <stdlib.h>

Set *set_init() {
    Set *s = (Set *)malloc(sizeof(Set));
    if (s == NULL) {
        return NULL;
    }
    s->root = NULL;
    s->size = 0;
    return s;
}

void set_free_node(SetNode *node) {
    if (node != NULL) {
        set_free_node(node->left);
        set_free_node(node->right);
        free(node);
    }
}

void set_del(Set *s) {
    if (s != NULL) {
        set_free_node(s->root);
        free(s);
    }
}

boolean set_contains(Set *s, int obj_id) {
    SetNode *current = s->root;
    while (current != NULL) {
        if (obj_id == current->id) {
            return true;
        } else if (obj_id < current->id) {
            current = current->left;
        } else {
            current = current->right;
        }
    }
    return false;
}

void *set_find(Set *s, int obj_id) {
    SetNode *current = s->root;
    while (current != NULL) {
        if (obj_id == current->id) {
            return current->obj;
        } else if (obj_id < current->id) {
            current = current->left;
        } else {
            current = current->right;
        }
    }
    return NULL;
}

boolean set_insert(Set *s, void *obj, int id) {
    // WIP
    return false;
}

boolean set_remove(Set *s, int id) {
    // WIP
    return false;
}

