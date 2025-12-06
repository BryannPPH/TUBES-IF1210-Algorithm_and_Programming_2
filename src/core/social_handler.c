#include "social_handler.h"

#include <stdio.h>

#include "linked_list.h"
#include "social.h"
#include "user.h"

#include "auth_handler.h"


void social_handleFollow(char *username) {
    if (loggedInUser == NULL) {
        printf("Anda harus login terlebih dahulu untuk mengikuti user lain.\n");
        return;
    }

    User *targetUsername = user_getByUsername(userList, username);
    if (targetUsername == NULL) {
        printf("User dengan username %s tidak ditemukan.\n", username);
        return;
    }
    if (loggedInUser->id == targetUsername->id) {
        printf("Anda tidak dapat mengikuti diri anda sendiri!\n");
        return;
    }

    if (social_following(loggedInUser->id, targetUsername->id)) {
        printf("Anda sudah mengikuti %s\n", targetUsername->username);
        return;
    }

    social_follow(loggedInUser->id, targetUsername->id);
    printf("Anda berhasil mengikuti %s!\n", targetUsername->username);
}

void social_handleUnfollow(char *username) {
    if (username == NULL) {
        printf("Username tidak valid!\n");
        return;
    }

    User *targetUsername = user_getByUsername(userList, username);
    if (targetUsername == NULL) {
        printf("User dengan username %s tidak ditemukan.\n", username);
        return;
    }
    if (loggedInUser->id == targetUsername->id) {
        printf("Anda tidak dapat berhenti mengikuti diri anda sendiri!\n");
        return;
    }
    if (!social_following(loggedInUser->id, targetUsername->id)) {
        printf("Anda belum mengikuti %s!\n", targetUsername->username);
        return;
    }

    social_unfollow(loggedInUser->id, targetUsername->id);
    printf("Anda berhasil tidak mengikuti %s lagi!\n", targetUsername->username);
}

void social_handleViewFollowers(char *username) {
    if (username == NULL) {
        printf("Username tidak valid!\n");
        return;
    }

    User *user = user_getByUsername(userList, username);
    if (user == NULL) {
        printf("User dengan username %s tidak ditemukan.\n", username);
        return;
    }

    List *followerList = social_getFollowers(user->id);
    if (followerList == NULL) {
        printf("Gagal memuat daftar followers.\n");
        return;
    }

    if (followerList->length <= 0) {
        printf("%s tidak memiliki pengikut.\n", user->username);
    } else {
        printf("PENGIKUT %s [%d]\n", user->username, followerList->length);
        int count = 1;
        Node *current = followerList->first;

        while (current != NULL) {
            int followerID = *((int *)current->data);
            User *follower = user_getById(userList, followerID);
            if (follower != NULL) {
                printf("%d. %s\n", count++, follower->username);
            }
            current = current->next;
        }
    }

    list_delete(followerList);
}

void social_handleViewFollowing(char *username) {
    if (username == NULL) {
        printf("Username tidak valid!\n");
        return;
    }

    User *user = user_getByUsername(userList, username);
    if (user == NULL) {
        printf("User dengan username %s tidak ditemukan.\n", username);
        return;
    }

    List *followingList = social_getFollowing(user->id);
    if (followingList == NULL) {
        printf("Gagal memuat daftar following.\n");
        return;
    }

    if (followingList->length == 0) {
        printf("%s tidak mengikuti siapa pun.\n", user->username);
    } else {
        printf("%s MENGIKUTI [%d]\n", user->username, followingList->length);

        int count = 1;
        Node *current = followingList->first;

        while (current != NULL) {
            int followingID = *((int *)current->data);
            User *following = user_getById(userList, followingID);

            if (following != NULL) {
                printf("%d. %s\n", count++, following->username);
            }
            current = current->next;
        }
    }

    list_delete(followingList);
}
