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

RecommendationCandidate *recommendation_createCandidate(User *user) {
    RecommendationCandidate *candidate = (RecommendationCandidate *)malloc(sizeof(RecommendationCandidate));
    if (candidate) {
        candidate->user = user;
        candidate->mutualCount = 1;
    }
    return candidate;
}

RecommendationCandidate *recommendation_findInList(List *candidates, int userId) {
    if (candidates == NULL) return NULL;
    
    Node *current = candidates->first;
    while (current != NULL) {
        RecommendationCandidate *candidate = (RecommendationCandidate *)current->data;
        if (candidate != NULL && candidate->user->id == userId) {
            return candidate;
        }
        current = current->next;
    }
    return NULL;
}

boolean recommendation_isInList(List *list, int userId) {
    if (list == NULL) return false;
    
    Node *current = list->first;
    while (current != NULL) {
        int *id = (int *)current->data;
        if (id != NULL && *id == userId) {
            return true;
        }
        current = current->next;
    }
    return false;
}

void recommendation_sortByMutual(List *candidates) {
    if (candidates == NULL || candidates->length <= 1) return;
    
    boolean swapped;
    do {
        swapped = false;
        Node *current = candidates->first;
        
        while (current != NULL && current->next != NULL) {
            RecommendationCandidate *a = (RecommendationCandidate *)current->data;
            RecommendationCandidate *b = (RecommendationCandidate *)current->next->data;
            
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
    
    // Mark start user as visited
    int *startId = malloc(sizeof(int));
    *startId = startUserId;
    list_insertLast(visited, startId);
    
    // Get direct following dari socialList
    List *directFollowing = social_getFollowing(startUserId);
    
    if (directFollowing == NULL || directFollowing->length == 0) {
        list_delete(candidates);
        list_delete(visited);
        list_delete(queue);
        if (directFollowing) list_delete(directFollowing);
        return list_create();
    }
    
    // Enqueue all direct following dengan depth=1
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
    
    // Cleanup directFollowing
    current = directFollowing->first;
    while (current != NULL) {
        free(current->data);
        current = current->next;
    }
    list_delete(directFollowing);
    
    // BFS traversal
    while (queue->length > 0) {
        BFSNode *node = (BFSNode *)queue->first->data;
        list_removeFirst(queue);
        
        if (node == NULL) continue;
        
        if (node->depth >= maxDepth) {
            free(node);
            continue;
        }
        
        // Get following dari user ini
        List *friendFollowing = social_getFollowing(node->userId);
        
        if (friendFollowing != NULL) {
            Node *friendNode = friendFollowing->first;
            
            while (friendNode != NULL) {
                int *friendId = (int *)friendNode->data;
                
                if (friendId != NULL && *friendId != startUserId) {
                    // Skip jika sudah di-follow oleh start user
                    if (!social_following(startUserId, *friendId)) {
                        // Cek apakah sudah ada di candidates
                        RecommendationCandidate *existing = recommendation_findInList(candidates, *friendId);
                        
                        if (existing != NULL) {
                            existing->mutualCount++;
                        } else {
                            User *friendUser = user_getById(userList, *friendId);
                            if (friendUser != NULL) {
                                RecommendationCandidate *newCandidate = recommendation_createCandidate(friendUser);
                                if (newCandidate) {
                                    list_insertLast(candidates, newCandidate);
                                }
                            }
                        }
                    }
                    
                    // Lanjutkan BFS jika belum visited
                    if (!recommendation_isInList(visited, *friendId) && node->depth + 1 < maxDepth) {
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
            
            // Cleanup friendFollowing
            Node *temp = friendFollowing->first;
            while (temp != NULL) {
                free(temp->data);
                temp = temp->next;
            }
            list_delete(friendFollowing);
        }
        
        free(node);
    }
    
    // Cleanup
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
    
    // Cek apakah user punya following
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
    
    // Cleanup following list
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
        RecommendationCandidate *candidate = (RecommendationCandidate *)current->data;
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
        RecommendationCandidate *candidate = (RecommendationCandidate *)current->data;
        free(candidate);
        current = current->next;
    }
    list_delete(candidates);
}
