#ifndef SOCIAL_H
#define SOCIAL_H

#include "boolean.h"
#include "linked_list.h"

# define MAX_ID 1000

typedef struct Social {
    boolean matrix[MAX_ID][MAX_ID];
} Social;

extern Social listSocial;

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