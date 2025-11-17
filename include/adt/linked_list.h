#ifndef LINKED_LIST_H
#define LINKED_LIST_H

#include <stdlib.h>

// Pake doubly linked list yak, biar cepet insertion lastnya :)

typedef struct Node {
    struct Node *next;
    struct Node *prev;
    int data;
} Node;

typedef struct List {
    Node *first; // Head / first element (node)
    Node *last; // Last element (node)
    int length;
} List;

// Constructor and Destructor

Node *node_create(int data);

void node_delete(Node* node);

List *list_create();

void list_delete(List *list);

// Insertion

void list_insertFirst(List *list, int data);

void list_insertLast(List *list, int data);

void list_insertAt(List *list, int data, int index);

// Removal

int list_removeFirst(List *list);

int list_removeLast(List *list);

int list_removeAt(List *list, int index);

// Getters

int list_getFirst(List *list);

int list_getLast(List *list);

int list_getAt(List *list, int index);

// Setters

void list_setFirst(List *list, int data);

void list_setLast(List *list, int data);

void list_setAt(List *list, int index, int data);

#endif