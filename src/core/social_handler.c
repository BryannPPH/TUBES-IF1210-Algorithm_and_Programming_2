#include "social_handler.h"

#include <stdio.h>

#include "linked_list.h"
#include "social.h"
#include "user.h"

#include "auth_handler.h"
#include "color.h"


void social_handleFollow(char *username) {
    if (loggedInUser == NULL) {
        printf(RED "Anda harus login terlebih dahulu untuk mengikuti user lain.\n" RESET);
        return;
    }

    User *targetUsername = user_getByUsername(userList, username);
    if (targetUsername == NULL) {
        printf(RED "User dengan username " BOLD "%s" RESET RED " tidak ditemukan.\n" RESET, username);
        return;
    }
    if (loggedInUser->id == targetUsername->id) {
        printf(YELLOW "Anda tidak dapat mengikuti diri anda sendiri!\n" RESET);
        return;
    }

    if (social_following(loggedInUser->id, targetUsername->id)) {
        printf(YELLOW "Anda sudah mengikuti " BOLD "%s" RESET "\n", targetUsername->username);
        return;
    }

    social_follow(loggedInUser->id, targetUsername->id);
    printf(GREEN "Anda berhasil mengikuti " BOLD "%s" RESET GREEN "!\n" RESET, targetUsername->username);
}

void social_handleUnfollow(char *username) {
    if (username == NULL) {
        printf(RED "Username tidak valid!\n" RESET);
        return;
    }

    User *targetUsername = user_getByUsername(userList, username);
    if (targetUsername == NULL) {
        printf(RED "User dengan username " BOLD "%s" RESET RED " tidak ditemukan.\n" RESET, username);
        return;
    }
    if (loggedInUser->id == targetUsername->id) {
        printf(YELLOW "Anda tidak dapat berhenti mengikuti diri anda sendiri!\n" RESET);
        return;
    }
    if (!social_following(loggedInUser->id, targetUsername->id)) {
        printf(YELLOW "Anda belum mengikuti " BOLD "%s" RESET YELLOW "!\n" RESET, targetUsername->username);
        return;
    }

    social_unfollow(loggedInUser->id, targetUsername->id);
    printf(GREEN "Anda berhasil tidak mengikuti " BOLD "%s" RESET GREEN " lagi!\n" RESET, targetUsername->username);
}

void social_handleViewFollowers(char *username) {
    if (username == NULL) {
        printf(RED "Username tidak valid!\n" RESET);
        return;
    }

    User *user = user_getByUsername(userList, username);
    if (user == NULL) {
        printf(RED "User dengan username " BOLD "%s" RESET RED " tidak ditemukan.\n" RESET, username);
        return;
    }

    List *followerList = social_getFollowers(user->id);
    if (followerList == NULL) {
        printf(RED "Gagal memuat daftar followers.\n" RESET);
        return;
    }

    if (followerList->length <= 0) {
        printf(YELLOW "%s tidak memiliki pengikut.\n" RESET, user->username);
    } else {
        printf(CYAN "══════════════════════════════════════\n" RESET);
        printf(BOLD "PENGIKUT %s " RESET CYAN "[%d]\n" RESET, user->username, followerList->length);
        printf(CYAN "══════════════════════════════════════\n" RESET);
        int count = 1;
        Node *current = followerList->first;

        while (current != NULL) {
            int followerID = *((int *)current->data);
            User *follower = user_getById(userList, followerID);
            if (follower != NULL) {
                printf(WHITE "  %d. " BOLD "%s\n" RESET, count++, follower->username);
            }
            current = current->next;
        }
        printf(CYAN "══════════════════════════════════════\n" RESET);
    }

    list_delete(followerList);
}

void social_handleViewFollowing(char *username) {
    if (username == NULL) {
        printf(RED "Username tidak valid!\n" RESET);
        return;
    }

    User *user = user_getByUsername(userList, username);
    if (user == NULL) {
        printf(RED "User dengan username " BOLD "%s" RESET RED " tidak ditemukan.\n" RESET, username);
        return;
    }

    List *followingList = social_getFollowing(user->id);
    if (followingList == NULL) {
        printf(RED "Gagal memuat daftar following.\n" RESET);
        return;
    }

    if (followingList->length == 0) {
        printf(YELLOW "%s tidak mengikuti siapa pun.\n" RESET, user->username);
    } else {
        printf(CYAN "══════════════════════════════════════\n" RESET);
        printf(BOLD "%s MENGIKUTI " RESET CYAN "[%d]\n" RESET, user->username, followingList->length);
        printf(CYAN "══════════════════════════════════════\n" RESET);

        int count = 1;
        Node *current = followingList->first;

        while (current != NULL) {
            int followingID = *((int *)current->data);
            User *following = user_getById(userList, followingID);

            if (following != NULL) {
                printf(WHITE "  %d. " BOLD "%s\n" RESET, count++, following->username);
            }
            current = current->next;
        }
        printf(CYAN "══════════════════════════════════════\n" RESET);
    }

    list_delete(followingList);
}
