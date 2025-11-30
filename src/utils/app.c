#include <stdio.h>

#include "string_utils.h"
#include "feature_post.h"
#include "sistem_voting.h"
#include "feature_post.h"
#include "app.h"
#include "cliParser.h"
#include "auth.h"
#include "save.h"
#include "user_interface.h"

boolean run = true;

boolean isParsingData = true;

void processCommand(char *command, int commandLength)
{
    char mainCommand[MAX_COMMAND];
    getWord(command, 0, mainCommand);

    if (str_compare(mainCommand, "q") == 0)
    {
        run = false;
    }

    else if ((str_compare(mainCommand, "LOGIN") == 0))
    {
        if (commandLength > 1)
        {
            printf(RED "Perintah '%s' tidak dikenali.\n" RESET, command);
            printf("Apakah maksudmu '%sLOGIN%s'?\n", YELLOW, RESET);
            return;
        }

        auth_handleLogin(userList);
    }

    else if ((str_compare(mainCommand, "LOGOUT") == 0) && commandLength == 1)
    {
        if (commandLength > 1)
        {
            printf(RED "Perintah '%s' tidak dikenali.\n" RESET, command);
            printf("Apakah maksudmu '%sLOGOUT%s'?\n", YELLOW, RESET);
            return;
        }

        auth_handleLogout();
    }

    else if ((str_compare(mainCommand, "REGISTER") == 0) && commandLength == 1)
    {
        if (commandLength > 1)
        {
            printf(RED "Perintah '%s' tidak dikenali.\n" RESET, command);
            printf("Apakah maksudmu '%sREGISTER%s'?\n", YELLOW, RESET);
            return;
        }

        auth_handleRegister(userList);
    }

    else if ((str_compare(mainCommand, "PROFILE") == 0))
    {
        if (commandLength != 2)
        {
            if (commandLength == 1)
            {
                printf(RED "Perintah '%s' tidak dikenali.\n" RESET, command);
                printf("Apakah maksudmu '%sPROFILE <username>%s'?\n", YELLOW, RESET);
            }
            else
            {
                printf(RED "Perintah '%s' tidak dikenali.\n" RESET, command);
                char tempUsername[USERNAME_MAX_LENGTH];
                getWord(command, 1, tempUsername);

                printf("Apakah maksudmu '%sPROFILE %s%s'?\n", YELLOW, tempUsername, RESET);
            }
            return;
        }
        char username[USERNAME_MAX_LENGTH];
        getWord(command, 1, username);

        auth_handleProfile(userList, username);
    }

    else if (str_compare(mainCommand, "POST") == 0)
    {
        command_post();
    }

    else if (str_compare(mainCommand, "VIEW_POST") == 0)
    {
        if (commandLength < 2)
        {
            printf("ID post tidak boleh kosong!\n");
        }
        else
        {
            char tempPostId[10];
            getWord(command, 1, tempPostId);
            command_view_post(tempPostId);
        }
    }

    else if (str_compare(mainCommand, "DELETE_POST") == 0)
    {
        if (commandLength < 2)
        {
            printf("ID post tidak boleh kosong!\n");
        }
        else
        {
            char tempPostId[10];
            getWord(command, 1, tempPostId);
            command_delete_post(tempPostId);
        }
    }
    else if (str_compare(mainCommand, "UPVOTE_POST") == 0)
    {
        if (loggedInUser == NULL)
        {
            printf(RED "Anda harus login terlebih dahulu!\n" RESET);
            return;
        }

        if (commandLength != 2)
        {
            printf(RED "Format: UPVOTE_POST <post_id>\n" RESET);
            printf("Contoh: UPVOTE_POST P001\n");
            return;
        }

        char postIdStr[10];
        getWord(command, 1, postIdStr);

        // Parse P001 -> 1
        int post_id = -1;
        if (postIdStr[0] == 'P' || postIdStr[0] == 'p')
        {
            post_id = atoi(&postIdStr[1]);
        }
        else
        {
            printf(RED "Format ID post salah! Harus diawali dengan 'P'\n" RESET);
            return;
        }

        command_upVotePost(post_id);
    }

    else if (str_compare(mainCommand, "DOWNVOTE_POST") == 0)
    {
        if (loggedInUser == NULL)
        {
            printf(RED "Anda harus login terlebih dahulu!\n" RESET);
            return;
        }

        if (commandLength != 2)
        {
            printf(RED "Format: DOWNVOTE_POST <post_id>\n" RESET);
            printf("Contoh: DOWNVOTE_POST P001\n");
            return;
        }

        char postIdStr[10];
        getWord(command, 1, postIdStr);

        int post_id = -1;
        if (postIdStr[0] == 'P' || postIdStr[0] == 'p')
        {
            post_id = atoi(&postIdStr[1]);
        }
        else
        {
            printf(RED "Format ID post salah! Harus diawali dengan 'P'\n" RESET);
            return;
        }

        command_downVotePost(post_id);
    }

    else if (str_compare(mainCommand, "UNDO_VOTE_POST") == 0)
    {
        if (loggedInUser == NULL)
        {
            printf(RED "Anda harus login terlebih dahulu!\n" RESET);
            return;
        }

        if (commandLength != 2)
        {
            printf(RED "Format: UNDO_VOTE_POST <post_id>\n" RESET);
            printf("Contoh: UNDO_VOTE_POST P001\n");
            return;
        }

        char postIdStr[10];
        getWord(command, 1, postIdStr);

        int post_id = -1;
        if (postIdStr[0] == 'P' || postIdStr[0] == 'p')
        {
            post_id = atoi(&postIdStr[1]);
        }
        else
        {
            printf(RED "Format ID post salah! Harus diawali dengan 'P'\n" RESET);
            return;
        }

        command_undoVotePost(post_id);
    }

    else if (str_compare(mainCommand, "UPVOTE_COMMENT") == 0)
    {
        if (loggedInUser == NULL)
        {
            printf(RED "Anda harus login terlebih dahulu!\n" RESET);
            return;
        }

        if (commandLength != 3)
        {
            printf(RED "Format: UPVOTE_COMMENT <post_id> <comment_id>\n" RESET);
            printf("Contoh: UPVOTE_COMMENT P001 3\n");
            return;
        }

        char postIdStr[10];
        char commentIdStr[10];
        getWord(command, 1, postIdStr);
        getWord(command, 2, commentIdStr);

        int post_id = -1;
        if (postIdStr[0] == 'P' || postIdStr[0] == 'p')
        {
            post_id = atoi(&postIdStr[1]);
        }
        else
        {
            printf(RED "Format ID post salah! Harus diawali dengan 'P'\n" RESET);
            return;
        }

        int comment_id = atoi(commentIdStr);

        command_upVoteComment(post_id, comment_id);
    }

    else if (str_compare(mainCommand, "DOWNVOTE_COMMENT") == 0)
    {
        if (loggedInUser == NULL)
        {
            printf(RED "Anda harus login terlebih dahulu!\n" RESET);
            return;
        }

        if (commandLength != 3)
        {
            printf(RED "Format: DOWNVOTE_COMMENT <post_id> <comment_id>\n" RESET);
            printf("Contoh: DOWNVOTE_COMMENT P001 3\n");
            return;
        }

        char postIdStr[10];
        char commentIdStr[10];
        getWord(command, 1, postIdStr);
        getWord(command, 2, commentIdStr);

        int post_id = -1;
        if (postIdStr[0] == 'P' || postIdStr[0] == 'p')
        {
            post_id = atoi(&postIdStr[1]);
        }
        else
        {
            printf(RED "Format ID post salah! Harus diawali dengan 'P'\n" RESET);
            return;
        }

        int comment_id = atoi(commentIdStr);

        command_downVoteComment(post_id, comment_id);
    }

    else if (str_compare(mainCommand, "UNDO_VOTE_COMMENT") == 0)
    {
        if (loggedInUser == NULL)
        {
            printf(RED "Anda harus login terlebih dahulu!\n" RESET);
            return;
        }

        if (commandLength != 3)
        {
            printf(RED "Format: UNDO_VOTE_COMMENT <post_id> <comment_id>\n" RESET);
            printf("Contoh: UNDO_VOTE_COMMENT P001 3\n");
            return;
        }

        char postIdStr[10];
        char commentIdStr[10];
        getWord(command, 1, postIdStr);
        getWord(command, 2, commentIdStr);

        int post_id = -1;
        if (postIdStr[0] == 'P' || postIdStr[0] == 'p')
        {
            post_id = atoi(&postIdStr[1]);
        }
        else
        {
            printf(RED "Format ID post salah! Harus diawali dengan 'P'\n" RESET);
            return;
        }

        int comment_id = atoi(commentIdStr);

        command_undoVoteComment(post_id, comment_id);
    }

    else if ((str_compare(mainCommand, "SAVE") == 0) && commandLength == 1)
    {
        saveDataHandler();
    }
    else if (str_compare(mainCommand, "FOLLOW") == 0)
    {
        if (commandLength != 2)
        {
            if (commandLength == 1)
            {
                printf(RED "Perintah '%s' tidak lengkap.\n" RESET, command);
                printf("Apakah maksudmu '%sFOLLOW <username>%s'?\n", YELLOW, RESET);
            }
            else
            {
                printf(RED "Perintah '%s' tidak dikenali.\n" RESET, command);
                char tempUsername[USERNAME_MAX_LENGTH];
                getWord(command, 1, tempUsername);
                printf("Apakah maksudmu '%sFOLLOW %s%s'?\n", YELLOW, tempUsername, RESET);
            }
            return;
        }

        if (loggedInUser == NULL)
        {
            printf(RED "Anda harus login terlebih dahulu!\n" RESET);
            return;
        }

        char targetusername[USERNAME_MAX_LENGTH];
        getWord(command, 1, targetusername);

        User *targetUser = user_getByUsername(userList, targetusername);

        if (targetUser == NULL)
        {
            printf(RED "Tidak ada pengguna dengan username %s.\n" RESET, targetusername);
            return;
        }

        followUser(targetUser->id);
    }
    else if (str_compare(mainCommand, "UNFOLLOW") == 0)
    {
        if (commandLength != 2)
        {
            if (commandLength == 1)
            {
                printf(RED "Perintah '%s' tidak lengkap.\n" RESET, command);
                printf("Apakah maksudmu '%sUNFOLLOW <username>%s'?\n", YELLOW, RESET);
            }
            else
            {
                printf(RED "Perintah '%s' tidak dikenali.\n" RESET, command);
                char tempUsername[USERNAME_MAX_LENGTH];
                getWord(command, 1, tempUsername);
                printf("Apakah maksudmu '%sUNFOLLOW %s%s'?\n", YELLOW, tempUsername, RESET);
            }
            return;
        }
        if (loggedInUser == NULL)
        {
            printf(RED "Anda harus login terlebih dahulu!\n" RESET);
            return;
        }
        char targetusername[USERNAME_MAX_LENGTH];
        getWord(command, 1, targetusername);

        User *targetUser = user_getByUsername(userList, targetusername);

        if (targetUser == NULL)
        {
            printf(RED "Tidak ada pengguna dengan username %s.\n" RESET, targetusername);
            return;
        }
        unfollowUser(targetUser->id);
    }
    else if (str_compare(mainCommand, "FOLLOWERS") == 0)
    {
        if (commandLength != 2)
        {
            if (commandLength == 1)
            {
                printf(RED "Perintah '%s' tidak lengkap.\n" RESET, command);
                printf("Apakah maksudmu '%sFOLLOWERS <username>%s'?\n", YELLOW, RESET);
            }
            else
            {
                printf(RED "Perintah '%s' tidak dikenali.\n" RESET, command);
                char tempUsername[USERNAME_MAX_LENGTH];
                getWord(command, 1, tempUsername);
                printf("Apakah maksudmu '%sFOLLOWERS %s%s'?\n", YELLOW, tempUsername, RESET);
            }
            return;
        }
        if (loggedInUser == NULL)
        {
            printf(RED "Anda harus login terlebih dahulu!\n" RESET);
            return;
        }
        char targetusername[USERNAME_MAX_LENGTH];
        getWord(command, 1, targetusername);

        User *targetUser = user_getByUsername(userList, targetusername);

        if (targetUser == NULL)
        {
            printf(RED "Tidak ada pengguna dengan username %s.\n" RESET, targetusername);
            return;
        }
        viewFollowers(targetUser->id);
    }
    else if (str_compare(mainCommand, "FOLLOWING") == 0)
    {
        if (commandLength != 2)
        {
            if (commandLength == 1)
            {
                printf(RED "Perintah '%s' tidak lengkap.\n" RESET, command);
                printf("Apakah maksudmu '%sFOLLOWING <username>%s'?\n", YELLOW, RESET);
            }
            else
            {
                printf(RED "Perintah '%s' tidak dikenali.\n" RESET, command);
                char tempUsername[USERNAME_MAX_LENGTH];
                getWord(command, 1, tempUsername);
                printf("Apakah maksudmu '%sFOLLOWING %s%s'?\n", YELLOW, tempUsername, RESET);
            }
            return;
        }
        if (loggedInUser == NULL)
        {
            printf(RED "Anda harus login terlebih dahulu!\n" RESET);
            return;
        }
        char targetusername[USERNAME_MAX_LENGTH];
        getWord(command, 1, targetusername);

        User *targetUser = user_getByUsername(userList, targetusername);

        if (targetUser == NULL)
        {
            printf(RED "Tidak ada pengguna dengan username %s.\n" RESET, targetusername);
            return;
        }
        viewFollowing(targetUser->id);
    }

    else
    {
        printf(RED "Perintah '%s' tidak dikenali.\n" RESET, command);
    }
}

void initializeData(const char *folderName)
{

    char pathUser[256];
    snprintf(pathUser, sizeof(pathUser), "%s/user.csv", folderName);
    parseUserCSV(pathUser, userList);

    char pathSubgroddit[256];
    snprintf(pathSubgroddit, sizeof(pathSubgroddit), "%s/subgroddit.csv", folderName);
    parseSubgrodditCSV(pathSubgroddit, subgrodditList);

    char pathPost[256];
    snprintf(pathPost, sizeof(pathPost), "%s/post.csv", folderName);
    parsePostCSV(pathPost, postList);

    char pathComment[256];
    snprintf(pathComment, sizeof(pathComment), "%s/comment.csv", folderName);
    parseCommentCSV(pathComment, postList);

    char pathVoting[256];
    snprintf(pathVoting, sizeof(pathVoting), "%s/voting.csv", folderName);
    parseVotingCSV(pathVoting, postList);

    char pathSocial[256];
    snprintf(pathSocial, sizeof(pathSocial), "%s/social.csv", folderName);
    parseSocialCSV(pathSocial, &listSocial);

    isParsingData = false;
}

void printCommentRecursive(Comment *c, int indent)
{
    for (int i = 0; i < indent; i++)
        printf("  ");
    printf("Comment ID: %d\n", c->id);
    for (int i = 0; i < indent; i++)
        printf("  ");
    printf("Author ID: %d\n", c->author_id);
    for (int i = 0; i < indent; i++)
        printf("  ");
    printf("Content: %s\n", c->content);
    for (int i = 0; i < indent; i++)
        printf("  ");
    printf("Upvotes: %d\n", c->upvotes);
    for (int i = 0; i < indent; i++)
        printf("  ");
    printf("Downvotes: %d\n", c->downvotes);
    printf("\n");

    Node *rNode = c->replies ? c->replies->first : NULL;
    while (rNode)
    {
        printCommentRecursive((Comment *)rNode->data, indent + 1);
        rNode = rNode->next;
    }
}

void printCommentVotesRecursive(Comment *c)
{
    Node *vNode = c->votes ? c->votes->first : NULL;
    while (vNode)
    {
        Vote *v = (Vote *)vNode->data;
        printf("Comment ID: %d, User ID: %d, Type: %s\n", v->target_id, v->user_id, v->type == UPVOTE ? "UPVOTE" : "DOWNVOTE");
        vNode = vNode->next;
    }
    Node *rNode = c->replies ? c->replies->first : NULL;
    while (rNode)
    {
        printCommentVotesRecursive((Comment *)rNode->data);
        rNode = rNode->next;
    }
}

void printData()
{
    for (int i = 0; i < MAX_USER_ID; i++)
    {
        if (userList[i] == NULL)
            continue;
        printf("ID: %d\n", userList[i]->id);
        printf("Username: %s\n", userList[i]->username);
        printf("Password: %s\n", userList[i]->password);
        printf("Karma: %d\n", userList[i]->karma);
        char buf[20];
        timeStamp_toString(userList[i]->created_at, buf);
        printf("Created At: %s\n", buf);
        printf("\n");
    }

    // Print all posts
    printf("=== POSTS ===\n");
    for (int i = 0; i < POST_MAX_ID; i++)
    {
        Post *p = postList[i];
        if (p == NULL)
            continue;
        printf("Post ID: %d\n", p->id);
        printf("Subgroddit ID: %d\n", p->subgroddit_id);
        printf("Author ID: %d\n", p->author_id);
        printf("Title: %s\n", p->title);
        printf("Content: %s\n", p->content);
        char buf[20];
        timeStamp_toString(p->created_at, buf);
        printf("Created At: %s\n", buf);
        printf("Upvotes: %d\n", p->upvotes);
        printf("Downvotes: %d\n", p->downvotes);
        printf("\n");
    }

    // Print all comments
    printf("=== COMMENTS ===\n");
    for (int i = 0; i < POST_MAX_ID; i++)
    {
        Post *p = postList[i];
        if (p == NULL)
            continue;
        Node *cNode = p->comments->first;
        while (cNode)
        {
            printCommentRecursive((Comment *)cNode->data, 0);
            cNode = cNode->next;
        }
    }

    // Print all votes for posts
    printf("=== POST VOTES ===\n");
    for (int i = 0; i < POST_MAX_ID; i++)
    {
        Post *p = postList[i];
        if (p == NULL)
            continue;
        Node *vNode = p->votes->first;
        while (vNode)
        {
            Vote *v = (Vote *)vNode->data;
            printf("Post ID: %d, User ID: %d, Type: %s\n", v->target_id, v->user_id, v->type == UPVOTE ? "UPVOTE" : "DOWNVOTE");
            vNode = vNode->next;
        }
    }

    // Print all votes for comments
    printf("=== COMMENT VOTES ===\n");
    for (int i = 0; i < POST_MAX_ID; i++)
    {
        Post *p = postList[i];
        if (p == NULL)
            continue;
        Node *cNode = p->comments->first;
        while (cNode)
        {
            printCommentVotesRecursive((Comment *)cNode->data);
            cNode = cNode->next;
        }
    }

    printf("=== SOCIAL ===\n");
    for (int i = 0; i < MAX_ID; i++)
    {
        for (int j = 0; j < MAX_ID; j++)
        {
            if (listSocial.matrix[i][j])
            {
                printf("User ID %d follows User ID %d\n", i, j);
            }
        }
    }

    // Print mutual follows (opsional)
    printf("=== MUTUAL FOLLOWS ===\n");
    for (int i = 0; i < MAX_ID; i++)
    {
        for (int j = i + 1; j < MAX_ID; j++)
        {
            if (listSocial.matrix[i][j] && listSocial.matrix[j][i])
            {
                printf("User ID %d and User ID %d are mutual followers\n", i, j);
            }
        }
    }

    printf("=== SUBGRODDITS ===\n");
    for (int i = 0; i < MAX_SUB_ID; i++)
    {
        Subgroddit *sg = subgrodditList[i];
        if (sg == NULL)
            continue;
        printf("Subgroddit ID: %d\n", sg->id);
        printf("Name: %s\n", sg->name);
        printf("Jumlah Post: %d\n", sg->posts ? sg->posts->length : 0);
        printf("\n");
    }
}