#include "social.h"

#include <stdlib.h>

Social socialList = { 0 };

boolean social_following(int x, int y) {
    return socialList.matrix[x][y];
}

boolean social_follower(int x, int y) {
    return socialList.matrix[y][x];
}

boolean social_mutual(int x, int y) {
    return social_following(x, y) && social_follower(x, y);
}

void social_follow(int x, int y) {
    socialList.matrix[x][y] = true;
}

void social_addFollower(Social *s, int x, int y) {
    s->matrix[y][x] = true;
}

void social_unfollow(int x, int y) {
    socialList.matrix[x][y] = false;
}

void social_removeFollower(Social *s, int x, int y) {
    s->matrix[y][x] = false;
}

List *social_getFollowing(int x) {
    List *followingList = list_create();
    if (!followingList) {
        return NULL;
    }

    for (int y = 0; y < MAX_ID; y++) {
        if (socialList.matrix[x][y]) {
            int *id = malloc(sizeof(int));
            *id = y;
            list_insertLast(followingList, id);
        }
    }

    return followingList;
}

List *social_getFollowers(int x) {
    List *followerList = list_create();
    if (!followerList) {
        return NULL;
    }

    for (int y = 0; y < MAX_ID; y++) {
        if (socialList.matrix[y][x]) {
            int *id = malloc(sizeof(int));
            *id = y;
            list_insertLast(followerList, id);
        }
    }

    return followerList;
}
