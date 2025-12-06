#ifndef HEAP_H
#define HEAP_H

#include "boolean.h"

#define HEAP_MAX_SIZE 1000

/**
 * @brief Struktur Heap untuk menyimpan pointer data generik.
 */
typedef struct Heap {
    void **data;           // Array pointer ke data
    int size;              // Jumlah elemen saat ini
    int capacity;          // Kapasitas maksimal
    int (*cmp)(const void*, const void*); // Fungsi pembanding
    boolean isMaxHeap;     // true untuk max-heap, false untuk min-heap
} Heap;

/**
 * @brief Membuat heap baru dengan kapasitas tertentu.
 * @param capacity Kapasitas maksimal heap.
 * @param cmp Fungsi pembanding (return <0 jika a<b, 0 jika sama, >0 jika a>b).
 * @param isMaxHeap true untuk max-heap, false untuk min-heap.
 * @return Pointer ke Heap baru atau NULL jika gagal.
 */
Heap *heap_create(int capacity, int (*cmp)(const void*, const void*), boolean isMaxHeap);

/**
 * @brief Menghapus heap dari memori (tidak menghapus data yang disimpan).
 * @param heap Pointer ke heap.
 */
void heap_delete(Heap *heap);

/**
 * @brief Menambahkan elemen baru ke dalam heap.
 * @param heap Pointer ke heap.
 * @param data Pointer data yang akan ditambahkan.
 * @return true jika berhasil, false jika heap penuh.
 */
boolean heap_push(Heap *heap, void *data);

/**
 * @brief Mengambil dan menghapus elemen root dari heap.
 * @param heap Pointer ke heap.
 * @return Pointer data root atau NULL jika heap kosong.
 */
void *heap_pop(Heap *heap);

/**
 * @brief Mengambil elemen root tanpa menghapusnya.
 * @param heap Pointer ke heap.
 * @return Pointer data root atau NULL jika heap kosong.
 */
void *heap_peek(Heap *heap);

/**
 * @brief Mengecek apakah heap kosong.
 * @param heap Pointer ke heap.
 * @return true jika kosong, false jika tidak.
 */
boolean heap_isEmpty(Heap *heap);

/**
 * @brief Mengecek apakah heap penuh.
 * @param heap Pointer ke heap.
 * @return true jika penuh, false jika tidak.
 */
boolean heap_isFull(Heap *heap);

#endif
