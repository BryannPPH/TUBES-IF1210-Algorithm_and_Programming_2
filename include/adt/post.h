#ifndef POST_COMMENT_H
#define POST_COMMENT_H

#include "linked_list.h"
#include "time_stamp.h"
#include "subgroddit.h"
#include "voting.h"

#define TITLE_MAX_LENGTH 256
#define CONTENT_MAX_LENGTH 1024
#define POST_MAX_ID 1000

typedef struct Post {
    int id;
    int subgroddit_id;
    int author_id;
    char title[TITLE_MAX_LENGTH];
    char content[CONTENT_MAX_LENGTH];
    TimeStamp created_at;
    int upvotes;
    int downvotes;
    List *comments; // Hanya top level comment
    List *votes;
} Post;

/**
 * @brief Array of pointers ke objek Post.
 * Konsepnya postList[id] -> Post dengan id sesuai indexnya.
 * Kalau ga ada, postList[id] == NULL
 */
extern Post *postList[POST_MAX_ID];


// Konstruktor dan destruktor

Post *post_create(Post **postList, int id, int subgroddit_id, int author_id, TimeStamp created_at);

void post_delete(Post **postList, int id);

// Getter

Post *post_getById(Post **postList, int id);

List *post_filterByUserId(Post **postList, int user_id);

// Komparator

// a lebih baru dari b
int post_compareNewer(const void *a, const void *b);

// a lebih hot dari b
int post_compareHotter(const void *a, const void *b);

int post_compareId(const void *a, const void *b);


// Manipulator

void post_addToSubgroddit(Post *post, Subgroddit **subgrodditList);

void post_addContent(Post *post, char *title, char *content, int upvotes, int downvotes);

void post_addVote(Post *post, int user_id, VoteType type);

void post_removeVote(Post *post, int user_id);

#endif