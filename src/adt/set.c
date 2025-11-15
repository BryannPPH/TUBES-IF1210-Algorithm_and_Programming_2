#include "set.h"
#include <stdlib.h>

Set *set_create() {
    Set *s = (Set *)malloc(sizeof(Set));
    if (s == NULL) return NULL;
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

void set_delete(Set *s) {
    if (s != NULL) {
        set_free_node(s->root);
        free(s);
    }
}

boolean set_contains(Set *s, int obj_id) {
    SetNode *current = s->root;
    while (current != NULL) {
        if (obj_id == current->id) return true;
        else if (obj_id < current->id) current = current->left;
        else current = current->right;
    }
    return false;
}

void *set_find(Set *s, int obj_id) {
    SetNode *current = s->root;
    while (current != NULL) {
        if (obj_id == current->id) return current->obj;
        else if (obj_id < current->id) current = current->left;
        else current = current->right;
    }
    return NULL;
}

// --- Start of Helpers

SetNode* grandparent(SetNode* n) {
    if (n && n->parent) return n->parent->parent;
    return NULL;
}

SetNode* uncle(SetNode* n) {
    SetNode* g = grandparent(n);
    if (!g) return NULL;
    if (n->parent == g->left) return g->right;
    else return g->left;
}

void leftRotate(Set* s, SetNode* x) {
    SetNode* y = x->right;
    x->right = y->left;
    
    if (y->left) y->left->parent = x;
    y->parent = x->parent;
    
    if (!x->parent) s->root = y;
    else if (x == x->parent->left) x->parent->left = y;
    else x->parent->right = y;
    
    y->left = x;
    x->parent = y;
}

void rightRotate(Set* s, SetNode* x) {
    SetNode* y = x->left;
    x->left = y->right;
    
    if (y->right) y->right->parent = x;
    y->parent = x->parent;
    
    if (!x->parent) s->root = y;
    else if (x == x->parent->right) x->parent->right = y;
    else x->parent->left = y;

    y->right = x;
    x->parent = y;
}

void transplant(Set *s, SetNode *x, SetNode *y) {
    if (x->parent == NULL) s->root = y;
    else if (x == x->parent->left) x->parent->left = y;
    else x->parent->right = y;

    if (y != NULL) y->parent = x->parent;
}

void fixInsert(Set* s, SetNode* n) {
    while (n != s->root && n->parent->color == RED) {
        SetNode* u = uncle(n);
        if (u && u->color == RED) {
            n->parent->color = BLACK;
            u->color = BLACK;
            SetNode* g = grandparent(n);
            g->color = RED;
            n = g;
        } else {
            SetNode* g = grandparent(n);
            if (n->parent == g->left) {
                if (n == n->parent->right) {
                    n = n->parent;
                    leftRotate(s, n);
                }
                n->parent->color = BLACK;
                g->color = RED;
                rightRotate(s, g);
            } else {
                if (n == n->parent->left) {
                    n = n->parent;
                    rightRotate(s, n);
                }
                n->parent->color = BLACK;
                g->color = RED;
                leftRotate(s, g);
            }
        }
    }
    s->root->color = BLACK;
}


void fixRemove(Set* s, SetNode* x) {
   while (x != s->root && x->color == BLACK) {
        if (x == x->parent->left) {
            SetNode* w = x->parent->right;
            if (w->color == RED) {
                w->color = BLACK;
                x->parent->color = RED;
                leftRotate(s, x->parent);
                w = x->parent->right;
            }
            if (w->left->color == BLACK && w->right->color == BLACK) {
                w->color = RED;
                x = x->parent;
            } else {
                if (w->right->color == BLACK) {
                    if (w->left) w->left->color = BLACK;
                    w->color = RED;
                    rightRotate(s, w);
                    w = x->parent->right;
                }
                w->color = x->parent->color;
                x->parent->color = BLACK;
                if (w->right) w->right->color = BLACK;
                leftRotate(s, x->parent);
                x = s->root;
            }
        } else {
            SetNode* w = x->parent->left;
            if (w->color == RED) {
                w->color = BLACK;
                x->parent->color = RED;
                rightRotate(s, x->parent);
                w = x->parent->left;
            }
            if (w->left->color == BLACK && w->right->color == BLACK) {
                w->color = RED;
                x = x->parent;
            } else {
                if (w->left->color == BLACK) {
                    if (w->right) w->right->color = BLACK;
                    w->color = RED;
                    leftRotate(s, w);
                    w = x->parent->left;
                }
                w->color = x->parent->color;
                x->parent->color = BLACK;
                if (w->left) w->left->color = BLACK;
                rightRotate(s, x->parent);
                x = s->root;
            }
        }
    }
    if (x) x->color = BLACK;
}

// --- End of Helpers

SetNode *setNode_create(void *obj, int id) {
    SetNode *node = (SetNode *)malloc(sizeof(SetNode));
    if (node == NULL) {
        return NULL;
    }
    node->color = RED;
    node->id = id;
    node->obj = obj;
    node->left = NULL;
    node->right = NULL;
    node->parent = NULL;
    return node;
}

boolean set_insert(Set *s, void *obj, int id) {
    SetNode *parent = NULL;
    SetNode *current = s->root;
    while (current != NULL) {
        parent = current;
        if (id < current->id) current = current->left;
        else if (id > current->id) current = current->right;
        else return false;
    }

    SetNode *newNode = setNode_create(obj, id);
    if (newNode == NULL) return false;

    newNode->parent = parent;
    if (parent == NULL) s->root = newNode;
    else if (id < parent->id) parent->left = newNode;
    else parent->right = newNode;
    
    fixInsert(s, newNode);
    s->size++;
    
    return true;
}

boolean set_remove(Set *s, int id) {
    SetNode *n = s->root;
    while (n != NULL) {
        if (id < n->id) n = n->left;
        else if (id > n->id) n = n->right;
        else break;
    }
    if (n == NULL) return false;

    SetNode *x, *y = n;
    boolean yColor = y->color;
    if (n->left == NULL) {
        x = n->right;
        transplant(s, n, n->right);
    } else if (n->right == NULL) {
        x = n->left;
        transplant(s, n, n->left);
    } else {
        y = n->right;
        while (y->left != NULL) y = y->left;
        yColor = y->color;

        x = y->right;
        if (y->parent == n && x != NULL) x->parent = y;
        else {
            transplant(s, y, y->right);
            y->right = n->right;
            y->right->parent = y;
        }

        transplant(s, n, y);
        y->left = n->left;
        y->left->parent = y;
        y->color = n->color;
    }

    if (yColor == BLACK && x != NULL) fixRemove(s, x);
    free(n);
    s->size--;
    
    return true;
}

