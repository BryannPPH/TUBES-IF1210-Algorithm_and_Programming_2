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

/**
 * @brief Mengalokasikan node baru dengan data tertentu.
 * @param data Pointer data yang akan disimpan.
 * @return Pointer Node baru atau NULL bila gagal.
 */
Node *node_create(void *data);

/**
 * @brief Membebaskan node dari memori (tanpa menyentuh data).
 * @param node Pointer node yang akan dihapus.
 */
void node_delete(Node* node);

/**
 * @brief Membuat list kosong dengan panjang nol.
 * @return Pointer List baru atau NULL bila alokasi gagal.
 */
List *list_create();

/**
 * @brief Menghapus seluruh node pada list lalu membebaskan list.
 * @param list Pointer list target.
 */
void list_delete(List *list);

// Insertion

/**
 * @brief Menyisipkan elemen baru di depan list.
 * @param list List tujuan.
 * @param data Pointer data yang akan ditampung.
 */
void list_insertFirst(List *list, void *data);

/**
 * @brief Menyisipkan elemen baru di belakang list.
 * @param list List tujuan.
 * @param data Pointer data baru.
 */
void list_insertLast(List *list, void *data);

/**
 * @brief Menyisipkan elemen pada index tertentu (0-based).
 * @param list List tujuan.
 * @param data Pointer data baru.
 * @param index Posisi penyisipan (0..length).
 */
void list_insertAt(List *list, void *data, int index);

// Removal

/**
 * @brief Mengambil dan menghapus elemen pertama.
 * @param list List target.
 * @return Pointer data yang dihapus atau NULL jika kosong.
 */
void *list_removeFirst(List *list);

/**
 * @brief Mengambil dan menghapus elemen terakhir.
 * @param list List target.
 * @return Pointer data yang dihapus atau NULL jika kosong.
 */
void *list_removeLast(List *list);

/**
 * @brief Menghapus elemen pada index tertentu.
 * @param list List target.
 * @param index Posisi elemen (0-based).
 * @return Pointer data yang dihapus atau NULL bila index tidak valid.
 */
void *list_removeAt(List *list, int index);

// Getters

/**
 * @brief Mengambil data di node pertama tanpa menghapusnya.
 */
void *list_getFirst(List *list);

/**
 * @brief Mengambil data di node terakhir tanpa menghapus.
 */
void *list_getLast(List *list);

/**
 * @brief Mengambil data pada index tertentu tanpa menghapus.
 * @param list List target.
 * @param index Posisi data (0-based).
 */
void *list_getAt(List *list, int index);

// Setters

/**
 * @brief Mengganti data pada node pertama.
 */
void list_setFirst(List *list, void *data);

/**
 * @brief Mengganti data pada node terakhir.
 */
void list_setLast(List *list, void *data);

/**
 * @brief Mengganti data pada index tertentu.
 * @param list List target.
 * @param data Pointer pengganti.
 * @param index Posisi node (0-based).
 */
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