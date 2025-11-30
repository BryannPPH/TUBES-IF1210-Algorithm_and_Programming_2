#include "social_handler.h"

#include "boolean.h"
#include "social.h"
#include "user.h"
#include "string_utils.h"
#include "linked_list.h"
#include "auth_handler.h"


void followUser(int targetID)
{
    if (targetID < 0 || targetID >= MAX_USER_ID)
    {
        printf("Tidak ada user dengan ID %d!\n", targetID);
    }
    User *targetUsername = user_getById(userList, targetID);
    if (loggedInUser->id == targetID)
    {
        printf("Anda tidak dapat mengikuti diri anda sendiri!\n");
    }
    if (social_following(&listSocial, loggedInUser->id, targetID))
    {
        printf("Anda sudah mengikuti %s\n", targetUsername->username);
    }

    social_follow(&listSocial, loggedInUser->id, targetUsername->id);

    printf("Anda berhasil mengikuti %s!\n", targetUsername->username);
}
void unfollowUser(int targetID)
{
    if (targetID < 0 || targetID >= MAX_USER_ID)
    {
        printf("Tidak ada user dengan ID %d!\n", targetID);
    }
    User *targetUsername = user_getById(userList, targetID);
    if (loggedInUser->id == targetID)
    {
        printf("Anda tidak dapat berhenti mengikuti diri anda sendiri!\n");
    }

    if (!social_following(&listSocial, loggedInUser->id, targetUsername->id))
    {
        printf("Anda belum mengikuti %s!\n", targetUsername->username);
    }
    social_unfollow(&listSocial, loggedInUser->id, targetUsername->id);
    printf("Anda berhasil tidak mengikuti %s lagi!", targetUsername->username);
}


void viewFollowers(int userID)
{
    if (userID < 0 || userID >= MAX_USER_ID)
    {
        printf("Tidak ada user dengan ID %d\n", userID);
    }
    User *user = user_getById(userList, userID);
    List *followerList = social_getFollowers(&listSocial, user->id);

    printf("Pengikut %s : ", user->username);

    if (followerList->length <= 0)
    {
        printf("Belum ada Followers!");
    }
    else
    {
        int count = 1;
        Node *current = followerList->first;

        while (current != NULL)
        {
            int followerID = *((int *)current->data);
            User *follower = user_getById(userList, followerID);
            if (follower != NULL)
            {
                printf("%d. %s\n", count++, follower->username);
            }
            current = current->next;
        }
    }
    list_delete(followerList);
}

void viewFollowing(int userID)
{
    if (userID < 0 || userID >= MAX_USER_ID)
    {
        printf("Tidak ada user dengan ID %d\n", userID);
    }
    User *user = user_getById(userList, userID);
    List *followingList = social_getFollowing(&listSocial, userID);

    printf("Following %s : ", user->username);

    if (followingList->length == 0)
    {
        printf("Tidak mengikuti siapa-siapa!\n");
    }
    else
    {
        int count = 1;
        Node *current = followingList->first;

        while (current != NULL)
        {
            int followingID = *((int *)current->data);
            User *following = user_getById(userList, followingID);

            if (following != NULL)
            {
                printf("%d. %s\n", count++, following->username);
            }
            current = current->next;
        }
    }

    list_delete(followingList);
}
