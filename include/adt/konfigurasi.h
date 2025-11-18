#ifndef KONFIGURASI_H
#define KONFIGURASI_H

#include "boolean.h"
#include "linked_list.h"
#include "time_stamp.h"

#define DEFAULT_MAX_LENGTH 256
#define CONTENT_MAX_LENGTH 1024
#define PASWORD_MAX_LENGTH 21
#define TIME_STAMP_LENGTH 20
#define MAX_ID 1000

typedef struct User {
    int id;
    char username[DEFAULT_MAX_LENGTH]; 
    char password[PASWORD_MAX_LENGTH];
    TimeStamp created_at;
    int karma;
    time_t t;
    List *posts;
    List *votes;
} User;

typedef struct Subgroddit {
    int id;
    char name[DEFAULT_MAX_LENGTH];
    List *posts_new;
    List *posts_hot;
} Subgroddit;

typedef struct Post {
    int id;
    int post_id;
    int subgroddit_id;
    int author_id;
    char title[DEFAULT_MAX_LENGTH];
    char content[CONTENT_MAX_LENGTH];
    TimeStamp created_at;
    int upvotes;
    int downvotes;
    List *comments;
} Post;

typedef struct Comment {
    int id;
    int upvotes;
    int downvotes;
    int post_id;
    int author_id;
    int parent_comment_id;
    char content[CONTENT_MAX_LENGTH];
    TimeStamp created_at;
    List *replies;
} Comment;

typedef enum VoteType {
    UPVOTE,
    DOWNVOTE
} VoteType;

typedef struct Social {
    boolean matrix[MAX_ID][MAX_ID];
} Social;

// True jika x mengikuti y (x following y) [X -> Y]
boolean social_following(Social *social, int x, int y);

// True jika x mengikuti y (x is a follower of y) [X <- Y]
boolean social_follower(Social *social, int x, int y);

// True jika x dan y saling mengikuti  [X <-> Y]
boolean social_mutual(Social *social, int x, int y);

// Menambahkan x mengikuti y (x follows y) [X -> Y]
void social_follow(Social *social, int x, int y);

// Menambahkan x sebagai pengikut y (add x as y follower) [X <- Y]
void social_addFollower(Social *s, int x, int y);

// Membatalkan x mengikuti y (x unfollows y) [X -/-> Y]
void social_unfollow(Social *social, int x, int y);

// Menghapus y sebagai pengikut x (remove y as x follower) [X -/-> Y]
void social_removeFollower(Social *s, int x, int y);

// Mengembalikan daftar ID yang diikuti x (x following list) [X -> ...]
List *social_getFollowing(Social *social, int x);

// Mengembalikan daftar ID pengikut x (followers of x) [X <- ...]
List *social_getFollowers(Social *social, int x);

#endif