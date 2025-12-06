#include "feed_handler.h"

#include <stdio.h>
#include <stdlib.h>

#include "heap.h"
#include "post.h"
#include "social.h"
#include "user.h"
#include "time_stamp.h"

#include "auth_handler.h"
#include "color.h"
#include "string_utils.h"
#include "user_interface.h"

static int post_compareForLatest(const void *a, const void *b) {
    Post *postA = (Post *)a;
    Post *postB = (Post *)b;
    return timeStamp_cmp(&postA->created_at, &postB->created_at);
}

static List *feed_filterPostsFromFollowing() {
    if (loggedInUser == NULL) {
        return NULL;
    }
    
    List *followingList = social_getFollowing(loggedInUser->id);
    if (followingList == NULL || followingList->length == 0) {
        if (followingList != NULL) {
            list_delete(followingList);
        }
        return NULL;
    }
    
    List *filteredPosts = list_create();
    if (filteredPosts == NULL) {
        list_delete(followingList);
        return NULL;
    }
    
    Node *current = followingList->first;
    while (current != NULL) {
        int *followingUserId = (int *)current->data;
        
        for (int i = 0; i < POST_MAX_ID; i++) {
            Post *post = postList[i];
            if (post != NULL && post->author_id == *followingUserId) {
                list_insertLast(filteredPosts, post);
            }
        }
        
        current = current->next;
    }
    
    list_delete(followingList);
    
    return filteredPosts;
}

void feed_handleShow(const char *mode, int limit) {
    if (loggedInUser == NULL) {
        printf(RED "Anda harus login terlebih dahulu!\n" RESET);
        return;
    }
    
    boolean isLatest = (str_compare(mode, "LATEST") == 0);
    
    List *filteredPosts = feed_filterPostsFromFollowing();
    
    printf(CYAN "══════════════════════════════════════════════════════════\n" RESET);
    printf(BOLD "📰 FEED: " YELLOW "%s" RESET GREY " (sorted by %s — %s first)\n" RESET, 
           loggedInUser->username, 
           mode,
           isLatest ? "newest" : "oldest");
    printf(CYAN "══════════════════════════════════════════════════════════\n" RESET);
    
    if (filteredPosts == NULL || filteredPosts->length == 0) {
        printf(YELLOW "Feed kosong. Kamu belum mengikuti siapa pun.\n" RESET);
        printf(MAGENTA "💡 Gunakan FOLLOW <username> untuk mengikuti user lain.\n" RESET);
        printf(CYAN "══════════════════════════════════════════════════════════\n" RESET);
        if (filteredPosts != NULL) {
            list_delete(filteredPosts);
        }
        return;
    }
    
    Heap *feedHeap = heap_create(filteredPosts->length, post_compareForLatest, isLatest);
    if (feedHeap == NULL) {
        printf(RED "Gagal membuat heap untuk feed.\n" RESET);
        list_delete(filteredPosts);
        return;
    }
    
    Node *current = filteredPosts->first;
    while (current != NULL) {
        heap_push(feedHeap, current->data);
        current = current->next;
    }
    
    int displayCount = (limit > 0 && limit < feedHeap->size) ? limit : feedHeap->size;
    
    for (int i = 1; i <= displayCount && !heap_isEmpty(feedHeap); i++) {
        Post *post = (Post *)heap_pop(feedHeap);
        if (post == NULL) break;
        
        User *author = user_getById(userList, post->author_id);
        char tsBuf[TIME_STAMP_LENGTH];
        timeStamp_toString(post->created_at, tsBuf);
        
        printf(WHITE "%d. " BOLD YELLOW "[P%03d] " RESET WHITE "%s\n" RESET, 
               i, 
               post->id, 
               post->title);
        printf(GREY "   📅 %s | oleh " BOLD "%s\n" RESET,
               tsBuf,
               author ? author->username : "Unknown");
    }
    
    printf(CYAN "══════════════════════════════════════════════════════════\n" RESET);
    printf(MAGENTA "💡 Gunakan VIEW_POST <ID> untuk melihat detail postingan.\n" RESET);
    
    heap_delete(feedHeap);
    list_delete(filteredPosts);
}
