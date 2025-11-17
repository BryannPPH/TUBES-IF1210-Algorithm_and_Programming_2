#include "linked_list.h"

#include <stdio.h>
#include <stdlib.h>


Node* node_create(int data) { 
    Node *pNode = malloc(sizeof(Node));
    if(!pNode) {
        fprintf(stderr, "Failed to initialize Node Linked List.\n");
        return NULL;
    }
    pNode->data = data;
    pNode->next = pNode->prev = NULL;
    return pNode;
}

void node_delete(Node* node) {
    if (node) {
        free(node);
        node = NULL;
    }
}

List *list_create() {
    List *l = malloc(sizeof(List));
    if (!l) {
        return NULL;
    }
    l->first = l->last = NULL;
    l->length = 0;
    return l;
}

void list_delete(List *list) {
    if (list) {
        Node *node = list->first;
        while (node) {
            Node *temp = node;
            node = node->next;
            node_delete(temp);
        }
        free(list);
        list = NULL;
    }
}

void list_insertFirst(List *list, int data) {
    Node *pNode = node_create(data);
    if (!pNode) return;

    if (list->length == 0) {
        list->first = pNode;
        list->last = pNode;
    } else {
        Node *temp = list->first;
        list->first = pNode;
        list->first->next = temp;
        temp->prev = list->first;
    }
    list->length++;
}

void list_insertLast(List *list, int data) {
    Node *pNode = node_create(data);
    if (!pNode) return;

    if (list->length == 0){
        list->first = pNode;
        list->last = pNode;
    } else {
        Node *temp = list->last;
        list->last = pNode;
        list->last->prev = temp;
        temp->next = list->last;
    }
    list->length++;
}

void list_insertAt(List *list, int data, int index) {
    if (index < 0 || index > list->length) return;
    if (index == 0) {
        list_insertFirst(list, data);
        return;
    } 
    if (index == list->length) {
        list_insertLast(list, data);
        return;
    }

    Node *pNode = node_create(data);
    Node *temp = list->first;
    for (int i = 0; i < index; i++) temp = temp->next;
    
    pNode->prev = temp->prev;
    pNode->next = temp;
    temp->prev->next = pNode;
    temp->prev = pNode;
    
    list->length++;
}

int list_removeFirst(List *list) {
    if (list->length == 0) return -1;
    if (list->length == 1) {
        int data = list->first->data;
        node_delete(list->first);

        list->first = NULL;
        list->last = NULL;
        list->length = 0;

        return data;
    } else {
        int data = list->first->data;
        node_delete(list->first->prev);

        list->first = list->first->next;
        list->first->prev = NULL;

        list->length--;
    }
}

int list_removeLast(List *list) {
    if (list->length == 0) return -1;
    if (list->length == 1) {
        int data = list->last->data;
        node_delete(list->last);
        
        list->first = NULL;
        list->last = NULL;
        list->length = 0;
        return data;
    } else {
        int data = list->last->data;
        node_delete(list->last->next);

        list->last = list->last->prev;
        list->last->next = NULL;
        list->length--;
        return data;
    }
}

int list_removeAt(List *list, int index) {
    if (index < 0 || index >= list->length) return -1;
    if (index == 0) return list_removeFirst(list);
    if (index == list->length - 1) return list_removeLast(list);

    Node *temp = list->first;
    for (int i = 0; i < index; i++) temp = temp->next;
    int data = temp->data;

    if (temp->prev) temp->prev->next = temp->next;
    if (temp->next) temp->next->prev = temp->prev;

    node_delete(temp);
    list->length--;
    return data;
}

int list_getFirst(List *list) {
    if (list->length == 0) return -1;
    return list->first->data;
}

int list_getLast(List *list) {
    if (list->length == 0) return -1;
    return list->last->data;
}

int list_getAt(List *list, int index) {
    if (index < 0 || index >= list->length) return -1;
    
    Node *temp = list->first;
    for (int i = 0; i < index; i++) temp = temp->next;
    return temp->data;
}

int list_setFirst(List *list, int data) {
    if (list->length == 0) return -1;
    list->first->data = data;
    return 0;
}

int list_setLast(List *list, int data) {
    if (list->length == 0) return -1;
    list->last->data = data;
    return 0;
}

void list_setAt(List *list, int index, int data) {
    if (index < 0 || index >= list->length) return -1;
    
    Node *temp = list->first;
    for (int i = 0; i < index; i++) temp = temp->next;
    temp->data = data;
}