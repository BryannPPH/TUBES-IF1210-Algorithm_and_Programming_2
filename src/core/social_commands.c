#include "../include/core/social_command.h"

void followUser(User currentUser, User targetUser)
{
    if (targetUser.id < 0 || targetUser.id >= MAX_USER_ID)
    {
        printf("Tidak ada user dengan ID %d!\n", targetUser.id);
        return;
    }

    if (currentUser.id == targetUser.id)
    {
        printf("Anda tidak dapat mengikuti diri anda sendiri!\n");
        return false;
    }
    if (social_following(&listSocial, currentUser.id, targetUser.id))
    {
        printf("Anda sudah mengikuti %s\n", targetUser.username);
        return false;
    }

    social_addFollower(&listSocial, currentUser.id, targetUser.id);
    printf("Anda berhasil mengikuti %s!\n", targetUser.username);
    return true;
}
void unfollowUser(User currentUser, User targetUser)
{
    if (targetUser.id < 0 || targetUser.id >= MAX_USER_ID)
    {
        printf("Tidak ada user dengan ID %d!\n", targetUser.id);
        return;
    }

    if (currentUser.id == targetUser.id)
    {
        printf("Anda tidak dapat berhenti mengikuti diri anda sendiri!\n");
        return false;
    }

    if (!social_following(&listSocial, currentUser.id, targetUser.id))
    {
        printf("Anda belum mengikuti %s!\n", targetUser.username);
        return false;
    }
    social_unfollow(&listSocial, currentUser.id, targetUser.id);
    printf("Anda berhasil tidak mengikuti %s lagi!", targetUser.username);
    return true;
}
void removeFollower(User currentUser, User targetUser)
{
    if (targetUser.id < 0 || targetUser.id >= MAX_USER_ID)
    {
        printf("Tidak ada user dengan ID %d!\n", targetUser.id);
        return;
    }

    if (currentUser.id == targetUser.id)
    {
        printf("Anda tidak dapat meniadakan anda sendiri!\n");
        return false;
    }

    social_removeFollower(&listSocial, currentUser.id, targetUser.id);
    printf("Anda berhasil remove %s dari pengikut anda!\n", targetUser.username);
    return true;
}

void viewFollowers(User user)
{
    if (user.id < 0 || user.id >= MAX_USER_ID)
    {
        printf("Tidak ada user dengan ID %d\n", user.id);
        return;
    }
    List *followerList = social_getFollowers(&listSocial, user.id);

    printf("Pengikut %s : ", user.username);

    if (followerList->length == 0)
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
    return true;
}
void viewFollowing(User user)
{
    if (user.id < 0 || user.id >= MAX_USER_ID)
    {
        printf("Tidak ada user dengan ID %d\n", user.id);
        return;
    }
    List *followingList = social_getFollowing(&listSocial, user.id);

    printf("Following %s : ", user.username);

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
    return true;
}

// belum di test
