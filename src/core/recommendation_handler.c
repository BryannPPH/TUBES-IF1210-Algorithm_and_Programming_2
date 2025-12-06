#include <stdio.h>
#include <stdlib.h>
#include "recommendation_handler.h"
#include "auth_handler.h"
#include "string_utils.h"
#include "user_interface.h"
#include "user.h"
#include "social.h"
#include "auth_handler.h"
#include "linked_list.h"

// ==================== Helper Functions ====================

Candidate *recommendation_createCandidate(User *user) {
    Candidate *candidate = (Candidate *)malloc(sizeof(Candidate));
    if (candidate) {
        candidate->user = user;
        candidate->mutualCount = 1;
    }
    return candidate;
}

int cand_cmp(const void *a, const void *b) {
    Candidate *candA = (Candidate *)a;
    Candidate *candB = (Candidate *)b;
    
    return candB->user->id - candA->user->id;
}

int int_cmp(const void *a, const void *b) {
    int intA = *(int *)a;
    int intB = *(int *)b;
    
    return intA - intB;
}

void recommendation_sortByMutual(List *candidates) {
    if (candidates == NULL || candidates->length <= 1) return;
    
    boolean swapped;
    do {
        swapped = false;
        Node *current = candidates->first;
        
        while (current != NULL && current->next != NULL) {
            Candidate *a = (Candidate *)current->data;
            Candidate *b = (Candidate *)current->next->data;
            
            if (a->mutualCount < b->mutualCount) {
                void *temp = current->data;
                current->data = current->next->data;
                current->next->data = temp;
                swapped = true;
            }
            current = current->next;
        }
    } while (swapped);
}

// ==================== BFS Implementation ====================

List *recommendation_findCandidates(User *startUser, int maxDepth) {
    if (startUser == NULL) {
        return list_create();
    }
    
    List *candidates = list_create();
    List *visited = list_create();
    List *queue = list_create();
    
    int startUserId = startUser->id;
    
    int *startId = malloc(sizeof(int));
    *startId = startUserId;
    list_insertLast(visited, startId);
    
    List *directFollowing = social_getFollowing(startUserId);
    
    if (directFollowing == NULL || directFollowing->length == 0) {
        list_delete(candidates);
        list_delete(visited);
        list_delete(queue);
        if (directFollowing) list_delete(directFollowing);
        return list_create();
    }
    
    Node *current = directFollowing->first;
    while (current != NULL) {
        int *followedUserId = (int *)current->data;
        if (followedUserId != NULL) {
            BFSNode *bfsNode = (BFSNode *)malloc(sizeof(BFSNode));
            if (bfsNode) {
                bfsNode->userId = *followedUserId;
                bfsNode->depth = 1;
                list_insertLast(queue, bfsNode);
                
                int *visitedId = malloc(sizeof(int));
                *visitedId = *followedUserId;
                list_insertLast(visited, visitedId);
            }
        }
        current = current->next;
    }
    
    current = directFollowing->first;
    while (current != NULL) {
        free(current->data);
        current = current->next;
    }
    list_delete(directFollowing);
    
    while (queue->length > 0) {
        BFSNode *node = (BFSNode *)queue->first->data;
        list_removeFirst(queue);
        
        if (node == NULL) continue;
        
        if (node->depth >= maxDepth) {
            free(node);
            continue;
        }
        
        List *friendFollowing = social_getFollowing(node->userId);
        
        if (friendFollowing != NULL) {
            Node *friendNode = friendFollowing->first;
            
            while (friendNode != NULL) {
                int *friendId = (int *)friendNode->data;
                
                if (friendId != NULL && *friendId != startUserId) {
                    if (!social_following(startUserId, *friendId)) {
                        Candidate *existing = list_find(candidates, friendId, cand_cmp);
                        
                        if (existing != NULL) {
                            existing->mutualCount++;
                        } else {
                            User *friendUser = user_getById(userList, *friendId);
                            if (friendUser != NULL) {
                                Candidate *newCandidate = recommendation_createCandidate(friendUser);
                                if (newCandidate) {
                                    list_insertLast(candidates, newCandidate);
                                }
                            }
                        }
                    }
                    
                    if (list_find(visited, friendId, int_cmp) == NULL && node->depth + 1 < maxDepth) {
                        BFSNode *newNode = (BFSNode *)malloc(sizeof(BFSNode));
                        if (newNode) {
                            newNode->userId = *friendId;
                            newNode->depth = node->depth + 1;
                            list_insertLast(queue, newNode);
                            
                            int *visitedId = malloc(sizeof(int));
                            *visitedId = *friendId;
                            list_insertLast(visited, visitedId);
                        }
                    }
                }
                
                friendNode = friendNode->next;
            }
            
            Node *temp = friendFollowing->first;
            while (temp != NULL) {
                free(temp->data);
                temp = temp->next;
            }
            list_delete(friendFollowing);
        }
        
        free(node);
    }
    
    while (queue->length > 0) {
        BFSNode *node = (BFSNode *)queue->first->data;
        free(node);
        list_removeFirst(queue);
    }
    list_delete(queue);
    
    current = visited->first;
    while (current != NULL) {
        free(current->data);
        current = current->next;
    }
    list_delete(visited);
    
    return candidates;
}

// ==================== Main Handler ====================

void recommendation_handleFriendRecommendation() {
    if (loggedInUser == NULL) {
        printf(RED "Silakan login terlebih dahulu.\n" RESET);
        return;
    }
    
    List *following = social_getFollowing(loggedInUser->id);
    if (following == NULL || following->length == 0) {
        printf(YELLOW "Anda belum mengikuti siapapun.\n" RESET);
        printf("Follow beberapa user terlebih dahulu untuk mendapatkan rekomendasi.\n");
        if (following) {
            Node *current = following->first;
            while (current != NULL) {
                free(current->data);
                current = current->next;
            }
            list_delete(following);
        }
        return;
    }
    
    Node *current = following->first;
    while (current != NULL) {
        free(current->data);
        current = current->next;
    }
    list_delete(following);
    
    printf(CYAN "Menampilkan rekomendasi teman untuk pengguna...\n\n" RESET);
    
    List *candidates = recommendation_findCandidates(loggedInUser, MAX_BFS_DEPTH);
    
    if (candidates == NULL || candidates->length == 0) {
        printf(YELLOW "Tidak ada rekomendasi teman yang tersedia saat ini.\n" RESET);
        if (candidates) list_delete(candidates);
        return;
    }
    
    recommendation_sortByMutual(candidates);
    
    int count = 0;
    current = candidates->first;
    
    while (current != NULL && count < MAX_RECOMMENDATIONS) {
        Candidate *candidate = (Candidate *)current->data;
        if (candidate != NULL && candidate->user != NULL) {
            printf("%d. %s (%d mutual connection%s)\n", 
                   count + 1,
                   candidate->user->username,
                   candidate->mutualCount,
                   candidate->mutualCount > 1 ? "s" : "");
            count++;
        }
        current = current->next;
    }
    
    printf("\n");
    
    current = candidates->first;
    while (current != NULL) {
        Candidate *candidate = (Candidate *)current->data;
        free(candidate);
        current = current->next;
    }
    list_delete(candidates);
}
