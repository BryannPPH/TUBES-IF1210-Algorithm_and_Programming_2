#ifndef SEARCH_HANDLER_H
#define SEARCH_HANDLER_H

#include "trie.h"
#include "linked_list.h"

/**
 * @brief Struktur Search Engine dengan 3 Trie terpisah
 */
typedef struct SearchEngine {
    Trie *userTrie;        // Trie untuk username
    Trie *postTrie;        // Trie untuk judul post
    Trie *subgrodditTrie;  // Trie untuk nama subgroddit
} SearchEngine;

// Variabel global search engine
extern SearchEngine *searchEngine;

/**
 * @brief Inisialisasi search engine
 */
void search_init();

/**
 * @brief Destroy search engine dan bersihkan memori
 */
void search_destroy();

/**
 * @brief Tambahkan user ke search index
 * @param username Username
 * @param userData Pointer ke User
 */
void search_indexUser(const char *username, void *userData);

/**
 * @brief Tambahkan post ke search index
 * @param title Judul post
 * @param postData Pointer ke Post
 */
void search_indexPost(const char *title, void *postData);

/**
 * @brief Tambahkan subgroddit ke search index
 * @param name Nama subgroddit (dengan r/)
 * @param subgrodditData Pointer ke Subgroddit
 */
void search_indexSubgroddit(const char *name, void *subgrodditData);

/**
 * @brief Cari user berdasarkan prefix
 * @param prefix Prefix username
 * @return List* hasil pencarian
 */
List *search_findUsers(const char *prefix);

/**
 * @brief Cari post berdasarkan prefix judul
 * @param prefix Prefix judul
 * @return List* hasil pencarian
 */
List *search_findPosts(const char *prefix);

/**
 * @brief Cari subgroddit berdasarkan prefix nama
 * @param prefix Prefix nama
 * @return List* hasil pencarian
 */
List *search_findSubgroddits(const char *prefix);


void search_handleUser(const char *prefix);
void search_handlePost(const char *prefix);
void search_handleSubgroddit(const char *prefix);

#endif
