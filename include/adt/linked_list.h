#ifndef LINKED_LIST_H
#define LINKED_LIST_H

#include <stdlib.h>

#include "boolean.h"

# define IDX_UNDEF -1

/**
 * @brief
 * Jadi konsepnya node ini ini menyimpan pointer di field `data`, 
 * karena tipenya `void *` jadinya bisa dicast ke apa aja.
 * 
 * @warning
 * Gunakan dengan bijak karena RAWAN SEGFAULT dan MISCAST kalau tidak diperhatikan.
 * `malloc()` dan `free()` pointer data di tanggung jawab caller dan handler ADT ini, 
 * kami tidak bertanggung jawab :)
 */
typedef struct Node {
    void *data; // Pointer ke data
    struct Node *next; // Node sebelumnya
    struct Node *prev; // Node setelahnya
} Node;

/**
 * @brief
 * Pake doubly linked list yak, biar bisa insertion first & last
 * Length juga sudah precompute di sini jadi bisa O(1) tiap kali cek length
 * Index 0-based dihitung dari node first.
 */
typedef struct List {
    Node *first; // Head / first element (node)
    Node *last; // Last element (node)
    int length;
} List;

// Konstruktor dan Destruktor

Node *node_create(void *data);

void node_delete(Node* node);

List *list_create();

void initList(List *list);

void list_delete(List *list);

// Insertion

void list_insertFirst(List *list, void *data);

void list_insertLast(List *list, void *data);

void list_insertAt(List *list, void *data, int index);

// Removal

void *list_removeFirst(List *list);

void *list_removeLast(List *list);

void *list_removeAt(List *list, int index);

// Getters

void *list_getFirst(List *list);

void *list_getLast(List *list);

void *list_getAt(List *list, int index);

// Setters

void list_setFirst(List *list, void *data);

void list_setLast(List *list, void *data);

void list_setAt(List *list, void *data, int index);

// Search

/**
 * @brief Searching versi return pointer
 * @param list self explanatory
 * @param data pointer ke data yang mau dicari (referensi)
 * @param cmp pointer ke fungsi pembanding dua data (cek `list_sort` untuk penjelasan lebih lanjut)
 * @return mengembalikan pointer ke data yang dicari, atau `NULL` kl ga ketemu
 */
void* list_find(List *list, void *data, int (*cmp)(const void*, const void*));


/**
 * @brief Searching tapi mengembalikan index
 * @param list self explanatory
 * @param data pointer ke data yang mau dicari (referensi)
 * @param cmp pointer ke fungsi pembanding dua data (cek `list_sort` untuk penjelasan lebih lanjut)
 * @return mengembalikan index dari data yang dicari, atau `IDX_UNDEF` kl ga ketemu
 */
int list_indexOf(List *list, void *data, int (*cmp)(const void*, const void*));


/**
 * @brief TOLONG DIBACA karena krusial kalau mau sorting di sini.
 * 
 * Mengurutkan list menggunakan dengan bubble sort
 * 
 * @param list self explanatory
 * @param cmp fungsi komparator yang menerima 2 masukan berupa pointer generik (`const void*`):
 * 
 * - `a` adalah pointer ke data pertama
 * 
 * - `b` adalah pointer ke data kedua
 * 
 * Fungsi `cmp` harus mengembalikan `int` :
 * 
 * - 0 kalau `a` dan `b` dianggap sama
 * 
 * - negatif (<0) kalau `a` dianggap lebih kecil dari `b`
 * 
 * - positif (>0) kalau `a` dianggap lebih besar dari `b`
 * 
 * @param descending true jika ingin mengurutkan secara menurun, false jika menaik
 * 
 * @warning
 * Pastikan fungsi `cmp` punya signature yang PERSIS SAMA seperti di atas.
 * 
 */
void list_sort(List *list, int (*cmp)(const void*, const void*), boolean descending);

#endif