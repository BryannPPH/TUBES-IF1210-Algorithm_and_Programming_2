#include "linked_list.h"

#include <stdio.h>
#include <stdlib.h>


Node* node_create(void *data) { 
    Node *pNode = (Node *) malloc(sizeof(Node));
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

void list_insertFirst(List *list, void *data) {

    Node *pNode = node_create(data);
    if (!pNode){
        return;
    }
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

void list_insertLast(List *list, void *data) {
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

void list_insertAt(List *list, void *data, int index) {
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

void *list_removeFirst(List *list) {
    if (list->length == 0) return NULL;
    if (list->length == 1) {
        void *data = list->first->data;
        node_delete(list->first);

        list->first = NULL;
        list->last = NULL;
        list->length = 0;

        return data;
    } else {
        void *data = list->first->data;
        Node *toDelete = list->first;
        list->first = list->first->next;
        list->first->prev = NULL;
        node_delete(toDelete);
        list->length--;
        return data;
    }
}

void *list_removeLast(List *list) {
    if (list->length == 0) return NULL;
    void *data = list->last->data;
    if (list->length == 1) {
        node_delete(list->last);

        list->first = NULL;
        list->last = NULL;
        list->length = 0;
    } else {
        Node *toDelete = list->last;
        list->last = list->last->prev;
        list->last->next = NULL;
        node_delete(toDelete);
        list->length--;
    }
    return data;
}

void *list_removeAt(List *list, int index) {
    if (index < 0 || index >= list->length) return NULL;
    if (index == 0) return list_removeFirst(list);
    if (index == list->length - 1) return list_removeLast(list);

    Node *temp = list->first;
    for (int i = 0; i < index; i++) temp = temp->next;
    void *data = temp->data;

    if (temp->prev) temp->prev->next = temp->next;
    if (temp->next) temp->next->prev = temp->prev;

    node_delete(temp);
    list->length--;
    return data;
}

void *list_getFirst(List *list) {
    if (list->length == 0) return NULL;
    return list->first->data;
}

void *list_getLast(List *list) {
    if (list->length == 0) return NULL;
    return list->last->data;
}

void *list_getAt(List *list, int index) {
    if (index < 0 || index >= list->length) return NULL;
    
    Node *temp = list->first;
    for (int i = 0; i < index; i++) temp = temp->next;
    return temp->data;
}

void list_setFirst(List *list, void *data) {
    if (list->length == 0) return;
    list->first->data = data;
}

void list_setLast(List *list, void *data) {
    if (list->length == 0) return;
    list->last->data = data;
}

void list_setAt(List *list, void *data, int index) {
    if (index < 0 || index >= list->length) return;
    
    Node *temp = list->first;
    for (int i = 0; i < index; i++) temp = temp->next;
    temp->data = data;
}

void *list_find(List *list, void *data, int (*cmp)(const void*, const void*)) {
    Node *temp = list->first;
    while (temp) {
        if (cmp(temp->data, data) == 0) {
            return temp->data;
        }
        temp = temp->next;
    }
    return NULL;
}

int list_indexOf(List *list, void *data, int (*cmp)(const void*, const void*)) {
    Node *temp = list->first;
    int index = 0;
    while (temp) {
        if (cmp(temp->data, data) == 0) {
            return index;
        }
        temp = temp->next;
        index++;
    }
    return IDX_UNDEF;
}

void list_sort(List *list, int (*cmp)(const void*, const void*), boolean descending) {
    if (list->length <= 1) return;

    boolean swapped;
    do {
        swapped = false;
        Node *current = list->first;
        while (current && current->next) {
            int result = cmp(current->data, current->next->data);
            if ((descending && result < 0) || (!descending && result > 0)) {
                void *tempData = current->data;
                current->data = current->next->data;
                current->next->data = tempData;
                swapped = true;
            }
            current = current->next;
        }
    } while (swapped);
}