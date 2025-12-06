#include <stdio.h>
#include <stdlib.h>
#include "search_handler.h"
#include "user.h"
#include "post.h"
#include "subgroddit.h"
#include "color.h"

// Global search engine instance
SearchEngine *searchEngine = NULL;

// ==================== SearchEngine Management ====================

void search_init() {
    if (searchEngine != NULL) {
        search_destroy();
    }
    
    searchEngine = (SearchEngine *)malloc(sizeof(SearchEngine));
    if (searchEngine) {
        searchEngine->userTrie = trie_create();
        searchEngine->postTrie = trie_create();
        searchEngine->subgrodditTrie = trie_create();
        
        if (!searchEngine->userTrie || !searchEngine->postTrie || !searchEngine->subgrodditTrie) {
            printf("Warning: Failed to create one or more tries\n");
        }
    }
}

void search_destroy() {
    if (searchEngine) {
        if (searchEngine->userTrie) trie_delete(searchEngine->userTrie);
        if (searchEngine->postTrie) trie_delete(searchEngine->postTrie);
        if (searchEngine->subgrodditTrie) trie_delete(searchEngine->subgrodditTrie);
        free(searchEngine);
        searchEngine = NULL;
    }
}

// ==================== Add to Index ====================

void search_indexUser(const char *username, void *userData) {
    if (searchEngine == NULL || searchEngine->userTrie == NULL) return;
    if (username == NULL || userData == NULL) return;
    trie_insert(searchEngine->userTrie, username, userData);
}

void search_indexPost(const char *title, void *postData) {
    if (searchEngine == NULL || searchEngine->postTrie == NULL) return;
    if (title == NULL || postData == NULL) return;
    trie_insert(searchEngine->postTrie, title, postData);
}

void search_indexSubgroddit(const char *name, void *subgrodditData) {
    if (searchEngine == NULL || searchEngine->subgrodditTrie == NULL) return;
    if (name == NULL || subgrodditData == NULL) return;
    trie_insert(searchEngine->subgrodditTrie, name, subgrodditData);
}

// ==================== Search Functions ====================

List *search_findUsers(const char *prefix) {
    if (searchEngine == NULL || searchEngine->userTrie == NULL) {
        return list_create();
    }
    return trie_searchPrefix(searchEngine->userTrie, prefix);
}

List *search_findPosts(const char *prefix) {
    if (searchEngine == NULL || searchEngine->postTrie == NULL) {
        return list_create();
    }
    return trie_searchPrefix(searchEngine->postTrie, prefix);
}

List *search_findSubgroddits(const char *prefix) {
    if (searchEngine == NULL || searchEngine->subgrodditTrie == NULL) {
        return list_create();
    }
    return trie_searchPrefix(searchEngine->subgrodditTrie, prefix);
}

// ==================== Handler Functions for CLI ====================

void search_handleUser(const char *prefix) {
    if (prefix == NULL || prefix[0] == '\0') {
        printf(RED "Prefix pencarian tidak boleh kosong.\n" RESET);
        return;
    }

    List *results = search_findUsers(prefix);
    if (results == NULL || results->length == 0) {
        printf(YELLOW "Tidak ditemukan user dengan prefix \"%s\".\n" RESET, prefix);
        if (results) list_delete(results);
        return;
    }

    printf(CYAN "══════════════════════════════════════\n" RESET);
    printf(BOLD "HASIL PENCARIAN USER: " RESET CYAN "\"%s\"\n" RESET, prefix);
    printf(CYAN "══════════════════════════════════════\n" RESET);

    int count = 1;
    Node *current = results->first;
    while (current != NULL) {
        User *user = (User *)current->data;
        if (user != NULL) {
            printf(WHITE "  %d. " BOLD "%s" RESET GREY " (Karma: %d)\n" RESET, count++, user->username, user->karma);
        }
        current = current->next;
    }
    printf(CYAN "══════════════════════════════════════\n" RESET);
    printf(MAGENTA "Gunakan PROFILE <username> untuk melihat detail.\n" RESET);

    list_delete(results);
}

void search_handlePost(const char *prefix) {
    if (prefix == NULL || prefix[0] == '\0') {
        printf(RED "Prefix pencarian tidak boleh kosong.\n" RESET);
        return;
    }

    List *results = search_findPosts(prefix);
    if (results == NULL || results->length == 0) {
        printf(YELLOW "Tidak ditemukan post dengan prefix \"%s\".\n" RESET, prefix);
        if (results) list_delete(results);
        return;
    }

    printf(CYAN "══════════════════════════════════════\n" RESET);
    printf(BOLD "HASIL PENCARIAN POST: " RESET CYAN "\"%s\"\n" RESET, prefix);
    printf(CYAN "══════════════════════════════════════\n" RESET);

    int count = 1;
    Node *current = results->first;
    while (current != NULL) {
        Post *post = (Post *)current->data;
        if (post != NULL) {
            printf(WHITE "  %d. " BOLD "[P%03d] %s\n" RESET, count++, post->id, post->title);
            printf(GREY "      ↑ %d ↓ %d\n" RESET, post->upvotes, post->downvotes);
        }
        current = current->next;
    }
    printf(CYAN "══════════════════════════════════════\n" RESET);
    printf(MAGENTA "Gunakan VIEW_POST <ID> untuk melihat detail.\n" RESET);

    list_delete(results);
}

void search_handleSubgroddit(const char *prefix) {
    if (prefix == NULL || prefix[0] == '\0') {
        printf(RED "Prefix pencarian tidak boleh kosong.\n" RESET);
        return;
    }

    List *results = search_findSubgroddits(prefix);
    if (results == NULL || results->length == 0) {
        printf(YELLOW "Tidak ditemukan subgroddit dengan prefix \"%s\".\n" RESET, prefix);
        if (results) list_delete(results);
        return;
    }

    printf(CYAN "══════════════════════════════════════\n" RESET);
    printf(BOLD "HASIL PENCARIAN SUBGRODDIT: " RESET CYAN "\"%s\"\n" RESET, prefix);
    printf(CYAN "══════════════════════════════════════\n" RESET);

    int count = 1;
    Node *current = results->first;
    while (current != NULL) {
        Subgroddit *sg = (Subgroddit *)current->data;
        if (sg != NULL) {
            printf(WHITE "  %d. " BOLD "%s\n" RESET, count++, sg->name);
        }
        current = current->next;
    }
    printf(CYAN "══════════════════════════════════════\n" RESET);
    printf(MAGENTA "Gunakan VIEW_SUBGRODDIT <name> <mode> <order> untuk melihat detail.\n" RESET);

    list_delete(results);
}
