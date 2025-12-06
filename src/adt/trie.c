#include <stdlib.h>
#include <ctype.h>
#include "trie.h"

// Helper: Konversi karakter ke index
// a-z -> 0-25, 0-9 -> 26-35, _ -> 36, / -> skip
static int char_to_index(char c) {
    if (c >= 'a' && c <= 'z') return c - 'a';
    if (c >= '0' && c <= '9') return 26 + (c - '0');
    if (c == '_') return 36;
    return -1;  // Invalid character (termasuk '/')
}

// Helper: Buat node baru
static TrieNode *create_node() {
    TrieNode *node = (TrieNode *)malloc(sizeof(TrieNode));
    if (node) {
        node->isEndOfWord = false;
        node->data = NULL;
        for (int i = 0; i < ALPHABET_SIZE; i++) {
            node->children[i] = NULL;
        }
    }
    return node;
}

// Helper: Hapus node secara rekursif
static void delete_node(TrieNode *node) {
    if (node == NULL) return;
    for (int i = 0; i < ALPHABET_SIZE; i++) {
        if (node->children[i] != NULL) {
            delete_node(node->children[i]);
        }
    }
    free(node);
}

// Helper: Kumpulkan semua data dari subtree (DFS)
static void collect_all_data(TrieNode *node, List *result) {
    if (node == NULL) return;
    
    // Jika ini end of word, tambahkan datanya
    if (node->isEndOfWord && node->data != NULL) {
        list_insertLast(result, node->data);
    }
    
    // Rekursif ke semua children
    for (int i = 0; i < ALPHABET_SIZE; i++) {
        if (node->children[i] != NULL) {
            collect_all_data(node->children[i], result);
        }
    }
}

Trie *trie_create() {
    Trie *trie = (Trie *)malloc(sizeof(Trie));
    if (trie) {
        trie->root = create_node();
        trie->size = 0;
        if (trie->root == NULL) {
            free(trie);
            return NULL;
        }
    }
    return trie;
}

void trie_delete(Trie *trie) {
    if (trie) {
        delete_node(trie->root);
        free(trie);
    }
}

void trie_normalize(const char *input, char *output) {
    int j = 0;
    for (int i = 0; input[i] != '\0'; i++) {
        char c = tolower(input[i]);
        // Hanya ambil a-z, 0-9, underscore (skip '/' dan karakter lain)
        if ((c >= 'a' && c <= 'z') || (c >= '0' && c <= '9') || c == '_') {
            output[j++] = c;
        }
    }
    output[j] = '\0';
}

boolean trie_insert(Trie *trie, const char *key, void *data) {
    if (trie == NULL || key == NULL) return false;
    
    char normalized[1000];
    trie_normalize(key, normalized);
    
    // Jika normalized string kosong, skip
    if (normalized[0] == '\0') return false;
    
    TrieNode *current = trie->root;
    
    // Traverse/create path untuk setiap karakter
    for (int i = 0; normalized[i] != '\0'; i++) {
        int index = char_to_index(normalized[i]);
        if (index == -1) continue;  // Skip invalid characters
        
        if (current->children[index] == NULL) {
            current->children[index] = create_node();
            if (current->children[index] == NULL) return false;
        }
        current = current->children[index];
    }
    
    // Tandai sebagai end of word dan simpan data
    if (!current->isEndOfWord) {
        trie->size++;
    }
    current->isEndOfWord = true;
    current->data = data;
    return true;
}

List *trie_searchPrefix(Trie *trie, const char *prefix) {
    List *result = list_create();
    if (result == NULL) return NULL;
    
    if (trie == NULL || prefix == NULL) return result;
    
    char normalized[1000];
    trie_normalize(prefix, normalized);
    
    // Jika normalized prefix kosong, return empty list
    if (normalized[0] == '\0') return result;
    
    TrieNode *current = trie->root;
    
    // Navigate ke ujung prefix
    for (int i = 0; normalized[i] != '\0'; i++) {
        int index = char_to_index(normalized[i]);
        if (index == -1) continue;
        
        if (current->children[index] == NULL) {
            // Prefix tidak ditemukan
            return result;
        }
        current = current->children[index];
    }
    
    // Kumpulkan semua data dari node ini dan child-childnya
    collect_all_data(current, result);
    
    return result;
}

boolean trie_isEmpty(Trie *trie) {
    return trie == NULL || trie->size == 0;
}
