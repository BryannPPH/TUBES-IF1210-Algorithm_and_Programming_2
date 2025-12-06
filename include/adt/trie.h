#ifndef TRIE_H
#define TRIE_H

#include "boolean.h"
#include "linked_list.h"

#define ALPHABET_SIZE 37  // 26 huruf (a-z) + 10 angka (0-9) + 1 underscore (_)

/**
 * @brief Node dalam struktur Trie
 */
typedef struct TrieNode {
    struct TrieNode *children[ALPHABET_SIZE];
    boolean isEndOfWord;
    void *data;  // Pointer ke data asli (User, Post, atau Subgroddit)
} TrieNode;

/**
 * @brief Struktur Trie
 */
typedef struct Trie {
    TrieNode *root;
    int size;  // Jumlah kata yang tersimpan
} Trie;

/**
 * @brief Membuat Trie baru
 * @return Pointer ke Trie baru atau NULL jika gagal
 */
Trie *trie_create();

/**
 * @brief Menghapus Trie dan semua node-nya
 * @param trie Pointer ke Trie
 */
void trie_delete(Trie *trie);

/**
 * @brief Menambahkan kata ke dalam Trie
 * @param trie Pointer ke Trie
 * @param key String yang akan diinsert (akan dinormalisasi)
 * @param data Pointer ke data yang diasosiasikan
 * @return true jika berhasil, false jika gagal
 */
boolean trie_insert(Trie *trie, const char *key, void *data);

/**
 * @brief Mencari semua kata dengan prefix tertentu
 * @param trie Pointer ke Trie
 * @param prefix Prefix yang dicari
 * @return List* berisi pointer ke data yang match
 */
List *trie_searchPrefix(Trie *trie, const char *prefix);

/**
 * @brief Normalisasi string (lowercase dan filter karakter valid)
 * @param input String input
 * @param output Buffer output (harus dialokasi sebelumnya)
 */
void trie_normalize(const char *input, char *output);

/**
 * @brief Mengecek apakah Trie kosong
 * @param trie Pointer ke Trie
 * @return true jika kosong, false jika tidak
 */
boolean trie_isEmpty(Trie *trie);

#endif
