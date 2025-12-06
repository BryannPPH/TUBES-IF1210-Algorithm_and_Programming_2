#include "post.h"

#include <stdio.h>
#include <stdlib.h>

#include "comment.h"
#include "user.h"

#include "csv_parser.h"
#include "string_utils.h"
#include "search_handler.h"

Post *postList[POST_MAX_ID] = { NULL };

Post *post_create(int id, int subgroddit_id, int author_id, TimeStamp created_at) {
    Post *p = (Post *)malloc(sizeof(Post));
    if (p == NULL) {
        fprintf(stderr, "Memory allocation failed for Post\n");
        return NULL;
    }
    p->id = id;
    p->subgroddit_id = subgroddit_id;
    p->author_id = author_id;
    p->created_at = created_at;
    p->upvotes = 0;
    p->downvotes = 0;
    p->comments = list_create();
    p->votes = list_create();

    postList[id] = p;
    return p;
}

void post_delete(int id) {
    Post *post = post_getById(id);
    if (post == NULL) return;
    
    // Hapus dari subgroddit
    Subgroddit *parent = subgroddit_getById(post->subgroddit_id);
    int index = list_indexOf(parent->posts, &post, post_compareId);
    list_removeAt(parent->posts, index);

    // Hapus semua komentar
    Node *current = post->comments->first;
    while (current != NULL) {
        Comment *comment = (Comment *)current->data;
        comment_delete(comment);
        current = current->next;
    }
    list_delete(post->comments);
    
    // Hapus semua vote
    Node *voteCurrent = post->votes->first;
    while (voteCurrent != NULL) {
        Vote *vote = (Vote *)voteCurrent->data;
        vote_delete(vote);
        voteCurrent = voteCurrent->next;
    }
    list_delete(post->votes);

    free(post);
    postList[id] = NULL;
}

Post *post_getById(int id) {
    if (id >= 0 && id < POST_MAX_ID) {
        return postList[id];
    }
    return NULL;
}

List *post_filterByUserId(int user_id) {
    List *filteredPosts = list_create();
    for (int i = 0; i < POST_MAX_ID; i++) {
        Post *post = postList[i];
        if (post != NULL && post->author_id == user_id) {
            list_insertLast(filteredPosts, post);
        }
    }
    return filteredPosts;
}

int post_compareNewer(const void *a, const void *b) {
    Post *postA = (Post *)a;
    Post *postB = (Post *)b;
    return timeStamp_cmp(&postB->created_at, &postA->created_at);
}

int post_compareHotter(const void *a, const void *b) {
    Post *postA = (Post *)a;
    Post *postB = (Post *)b;
    int scoreA = postA->upvotes;
    int scoreB = postB->upvotes;
    return scoreB - scoreA; // A lebih hot dari B jika skornya lebih tinggi
}

int post_compareId(const void *a, const void *b) {
    Post *postA = (Post *)a;
    Post *postB = (Post *)b;
    return postA->id - postB->id;
}

void post_addToSubgroddit(Post *post) {
    Subgroddit *parent = subgroddit_getById(post->subgroddit_id);
    list_insertFirst(parent->posts, post);
}

void post_addContent(Post *post, char *title, char *content, int upvotes, int downvotes) {
    str_copy(post->title, title, TITLE_MAX_LENGTH);
    str_copy(post->content, content, CONTENT_MAX_LENGTH);
    post->upvotes = upvotes;
    post->downvotes = downvotes;
    
    search_indexPost(title, post);
}

void post_addVote(Post *post, int user_id, VoteType type) {
    User *hit = user_getById(userList, post->author_id);

    Vote *newVote = vote_create(user_id, post->id, POST, type);
    Vote *existingVote = list_find(post->votes, newVote, vote_cmpById);

    if (existingVote != NULL) {
        if (existingVote->type == type) {
            vote_delete(newVote);
            return;
        }
        existingVote->type = type;
        vote_delete(newVote);
        if(!isParsingData){
            if (type == UPVOTE) {
                post->upvotes++;
                post->downvotes--;
                hit->karma++;
            } else if (type == DOWNVOTE) {
                post->downvotes++;
                post->upvotes--;
                hit->karma--;
            }
        }
        
    } else {
        list_insertLast(post->votes, newVote);
        if(!isParsingData){
           if (type == UPVOTE) {
                post->upvotes++;
                hit->karma++;
            } else if (type == DOWNVOTE) {
                post->downvotes++;
                hit->karma--;
            } 
        }
        
    }    
}

void post_removeVote(Post *post, int user_id) {
    Vote tempVote;
    tempVote.user_id = user_id;

    Vote *existingVote = list_find(post->votes, &tempVote, vote_cmpById);
    if (existingVote != NULL) {
        User *hit = user_getById(userList, post->author_id);
        if(!isParsingData){
            if (existingVote->type == UPVOTE) {
                post->upvotes--;
                hit->karma--;
            } else if (existingVote->type == DOWNVOTE) {
                post->downvotes--;
                hit->karma++;
            }
        }
        
        int index = list_indexOf(post->votes, existingVote, vote_cmpById);
        list_removeAt(post->votes, index);
        vote_delete(existingVote);
    }
}