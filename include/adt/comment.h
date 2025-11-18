#ifndef COMMENT_H
#define COMMENT_H

#include "linked_list.h"
#include "time_stamp.h"
#include "voting.h"
#include "post.h"

#define COMMENT_MAX_LENGTH 512

typedef struct Comment {
    // Metadata

    int id;
    int post_id;
    int author_id;
    int parent_comment_id;

    // Isinya

    int upvotes;
    int downvotes;
    char content[COMMENT_MAX_LENGTH];
    TimeStamp created_at;
    List *votes;

    // Implementasi tree

    List *replies; // Diurutkan dari terbaru -> terlama
    void *parent; // Bisa Post* atau Comment*
} Comment;

//  Konstruktor dan destruktor

Comment *comment_create(int id, int post_id, int author_id, int parent_comment_id, TimeStamp created_at);

void comment_delete(Comment *comment);

// Getter

Comment *comment_getFromPost(Post *post, int id); // Pakai DFS

// Manipulator

void comment_addContent(Comment *comment, char *content, int upvotes, int downvotes);

void comment_addToParent(Comment *comment, void *parent);

void comment_addVote(Comment *comment, int user_id, VoteType type);

void comment_removeVote(Comment *comment, int user_id);

#endif