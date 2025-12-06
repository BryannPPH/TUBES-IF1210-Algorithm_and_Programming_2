#include "comment.h"

#include <stdio.h>
#include <stdlib.h>

#include "user.h"

#include "csv_parser.h"
#include "string_utils.h"


long long nextCommentID = 1;


Comment *comment_create(int id, int post_id, int author_id, int parent_comment_id, TimeStamp created_at) {
    Comment *c = (Comment *)malloc(sizeof(Comment));
    if (c == NULL) {
        fprintf(stderr, "Memory allocation failed for Comment\n");
        return NULL;
    }
    if (nextCommentID <= id) {
        nextCommentID = id + 1;
    }

    c->id = id;
    c->post_id = post_id;
    c->author_id = author_id;
    c->parent_comment_id = parent_comment_id;
    c->upvotes = 0;
    c->downvotes = 0;
    c->created_at = created_at;
    c->replies = list_create();
    c->votes = list_create();
    return c;
}

void comment_delete(Comment *comment) {
    if (comment == NULL) return;

    // Cascading delete replies
    Node *current = comment->replies ? comment->replies->first : NULL;
    while (current != NULL) {
        Comment *reply = (Comment *)current->data;
        current = current->next;
        comment_delete(reply);
    }

    if (comment->replies != NULL) {
        list_delete(comment->replies);
    }

    Node *voteCurrent = comment->votes ? comment->votes->first : NULL;
    while (voteCurrent != NULL) {
        Vote *vote = (Vote *)voteCurrent->data;
        voteCurrent = voteCurrent->next;
        vote_delete(vote);
    }

    if (comment->votes != NULL) {
        list_delete(comment->votes);
    }

    free(comment);
}

Comment *comment_getFromPost(Post *post, int id) {
    // Pakai DFS
    List *stack = list_create();
    Node *current = post->comments->first;
    while (current != NULL) {
        list_insertLast(stack, current->data);
        current = current->next;
    }

    while (stack->length > 0) {
        Comment *comment = (Comment *)list_removeLast(stack);
        if (comment == NULL) {
            continue;
        }
        if (comment->id == id) {
            list_delete(stack);
            return comment;
        }
        if (comment->replies == NULL) {
            continue;
        }
        Node *replyCurrent = comment->replies->first;
        while (replyCurrent != NULL) {
            list_insertLast(stack, replyCurrent->data);
            replyCurrent = replyCurrent->next;
        }
    }

    list_delete(stack);
    return NULL; // Tidak ditemukan
}

void comment_addContent(Comment *comment, char *content, int upvotes, int downvotes) {
    str_copy(comment->content, content, COMMENT_MAX_LENGTH);
    comment->upvotes = upvotes;
    comment->downvotes = downvotes;
}

void comment_addToParent(Comment *comment, void *parent) {
    comment->parent = parent;
    if (parent != NULL) {
        if (comment->parent_comment_id != -1) {
            Comment *parentComment = (Comment *)parent;
            if (parentComment->replies == NULL) {
                parentComment->replies = list_create();
            }
            list_insertFirst(parentComment->replies, comment);
        } else {
            Post *parentPost = (Post *)parent;
            if (parentPost->comments == NULL) {
                parentPost->comments = list_create();
            }
            list_insertFirst(parentPost->comments, comment);
        }
    }
}

void comment_removeFromParent(Comment *comment) {
    if (comment == NULL) return;

    List *parentList;
    if (comment->parent_comment_id == -1) {
        Post *parentPost = (Post *)comment->parent;
        if (parentPost == NULL) {
            parentPost = post_getById(comment->post_id);
        }
        parentList = parentPost ? parentPost->comments : NULL;
    } else {
        Comment *parentComment = (Comment *)comment->parent;
        if (parentComment == NULL) {
            Post *post = post_getById(comment->post_id);
            if (post != NULL) {
                parentComment = comment_getFromPost(post, comment->parent_comment_id);
            }
        }
        parentList = parentComment ? parentComment->replies : NULL;
    }

    Node *current = parentList->first;
    while (current != NULL) {
        if (current->data == comment) {
            if (current->prev) current->prev->next = current->next;
            else parentList->first = current->next;

            if (current->next) current->next->prev = current->prev;
            else parentList->last = current->prev;

            node_delete(current);
            parentList->length--;
            return;
        }
        current = current->next;
    }
}

void comment_addVote(Comment *comment, int user_id, VoteType type) {
    if (comment->votes == NULL) {
        comment->votes = list_create();
    }
    User *hit = user_getById(userList, comment->author_id);

    Vote *newVote = vote_create(user_id, comment->id, COMMENT, type);
    Vote *existingVote = list_find(comment->votes, newVote, vote_cmpById);

    if (existingVote != NULL) {
        if (existingVote->type == type) {
            vote_delete(newVote);
            return;
        }
        existingVote->type = type;
        vote_delete(newVote);
        if(!isParsingData){
            if (type == UPVOTE) {
                comment->upvotes++;
                comment->downvotes--;
                hit->karma++;
            } else if (type == DOWNVOTE) {
                comment->downvotes++;
                comment->upvotes--;
                hit->karma--;
            }
        }
        
    } else {
        list_insertLast(comment->votes, newVote);
        if(!isParsingData){
            if (type == UPVOTE) {
            comment->upvotes++;
            hit->karma++;
            } else if (type == DOWNVOTE) {
                comment->downvotes++;
                hit->karma--;
            } 
        }
        
    }
}

void comment_removeVote(Comment *comment, int user_id) {
    Vote tempVote;
    tempVote.user_id = user_id;

    Vote *existingVote = list_find(comment->votes, &tempVote, vote_cmpById);
    if (existingVote != NULL) {
        User *hit = user_getById(userList, comment->author_id);
        if(!isParsingData){
            if (existingVote->type == UPVOTE) {
                comment->upvotes--;
                hit->karma--;
            } else if (existingVote->type == DOWNVOTE) {
                comment->downvotes--;
                hit->karma++;
            }
        }
        
        int index = list_indexOf(comment->votes, existingVote, vote_cmpById);
        list_removeAt(comment->votes, index);
        vote_delete(existingVote);
    }
}