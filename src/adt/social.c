#include "social.h"

Social listSocial = { 0 };

// True jika x mengikuti y (x following y) [X -> Y]
boolean social_following(Social *social, int x, int y) {
    return social->matrix[x][y];
}

// True jika x mengikuti y (x is a follower of y) [X <- Y]
boolean social_follower(Social *social, int x, int y) {
    return social->matrix[y][x];
}

// True jika x dan y saling mengikuti [X <-> Y]
boolean social_mutual(Social *social, int x, int y) {
    return social_following(social, x, y) && social_follower(social, x, y);
}

// Menambahkan x mengikuti y (x follows y) [X -> Y]
void social_follow(Social *social, int x, int y) {
    social->matrix[x][y] = true;
}

// Menambahkan x sebagai pengikut y (add x as y follower) [X <- Y]
void social_addFollower(Social *s, int x, int y) {
    s->matrix[y][x] = true;
}

// Membatalkan x mengikuti y (x unfollows y) [X -/-> Y]
void social_unfollow(Social *social, int x, int y) {
    social->matrix[x][y] = false;
}

// Menghapus y sebagai pengikut x (remove y as x follower) [X <-/- Y]
void social_removeFollower(Social *s, int x, int y) {
    s->matrix[y][x] = false;
}

// Mengembalikan daftar ID yang diikuti x (x following list) [X -> ...]
List *social_getFollowing(Social *social, int x) {
    List *followingList = list_create();
    if (!followingList) {
        return NULL;
    }

    for (int y = 0; y < MAX_ID; y++) {
        if (social->matrix[x][y]) {
            int *id = malloc(sizeof(int));
            *id = y;
            list_insertLast(followingList, id);
        }
    }

    return followingList;
}

// Mengembalikan daftar ID pengikut x (followers of x) [X <- ...]
List *social_getFollowers(Social *social, int x) {
    List *followerList = list_create();
    if (!followerList) {
        return NULL;
    }

    for (int y = 0; y < MAX_ID; y++) {
        if (social->matrix[y][x]) {
            int *id = malloc(sizeof(int));
            *id = y;
            list_insertLast(followerList, id);
        }
    }

    return followerList;
}
