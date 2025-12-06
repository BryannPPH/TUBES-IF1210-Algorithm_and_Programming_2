#include <stdio.h>
#include <stdlib.h>
#include "search_handler.h"
#include "user.h"
#include "post.h"
#include "subgroddit.h"

// Global search engine instance
SearchEngine *searchEngine = NULL;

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

void search_handleUser(const char *prefix) {
    printf("Menampilkan hasil pencarian user dengan prefix \"%s\"...\n\n", prefix);

    List *results = search_findUsers(prefix);

    if (results == NULL || results->length == 0) {
        printf("Tidak ada user yang ditemukan dengan prefix tersebut.\n");
        if (results) list_delete(results);
        return;
    }

    int count = 1;
    Node *current = results->first;

    while (current != NULL) {
        User *user = (User *)current->data;
        if (user != NULL) {
            printf("%d. %s\n", count, user->username);
            count++;
        }
        current = current->next;
    }

    printf("\n");
    list_delete(results);
}

void search_handlePost(const char *prefix) {
    printf("Menampilkan hasil pencarian post dengan prefix \"%s\"...\n\n", prefix);

    List *results = search_findPosts(prefix);

    if (results == NULL || results->length == 0) {
        printf("Tidak ada post yang ditemukan dengan prefix tersebut.\n");
        if (results) list_delete(results);
        return;
    }

    int count = 1;
    Node *current = results->first;

    while (current != NULL) {
        Post *post = (Post *)current->data;
        if (post != NULL) {
            Subgroddit *sub = subgroddit_getById(post->subgroddit_id);
            printf("%d. [%s] %s\n", count, 
                   sub ? sub->name : "Unknown", 
                   post->title);
            count++;
        }
        current = current->next;
    }

    printf("\n");
    list_delete(results);
}

void search_handleSubgroddit(const char *prefix) {
    printf("Menampilkan hasil pencarian subgroddit untuk prefix \"%s\"...\n\n", prefix);

    List *results = search_findSubgroddits(prefix);

    if (results == NULL || results->length == 0) {
        printf("Tidak ada subgroddit yang ditemukan dengan prefix tersebut.\n");
        if (results) list_delete(results);
        return;
    }

    int count = 1;
    Node *current = results->first;

    while (current != NULL) {
        Subgroddit *subgroddit = (Subgroddit *)current->data;
        if (subgroddit != NULL) {
            printf("%d. %s\n", count, subgroddit->name);
            count++;
        }
        current = current->next;
    }

    printf("\n");
    list_delete(results);
}
