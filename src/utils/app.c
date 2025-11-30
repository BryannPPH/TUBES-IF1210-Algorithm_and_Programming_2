#include "app.h"

#include <stdio.h>
#include "mesin_kata.h"
#include "auth_handler.h"
#include "subgroddit_handler.h"
#include "post_handler.h"
#include "comment_handler.h"
#include "vote_handler.h"
#include "social_handler.h"
#include "save.h"
#include "csv_parser.h"
#include "cli_parser.h"
#include "string_utils.h"
#include "user_interface.h"

boolean run = true;

boolean isParsingData = true;

void processCommand(char *args, int argsCount) {
    char mainCommand[MAX_INPUT];
    cli_getKata(args, 0, mainCommand);

    if (str_compare(mainCommand, "q") == 0 || str_compare(mainCommand, "QUIT") == 0) run = false;

    // AUTHENTICATION COMMANDS
    // --------------------------------------------------

    else if ((str_compare(mainCommand, "LOGIN") == 0)) {
        if (argsCount > 1) {
            printf(RED "Perintah '%s' tidak dikenali.\n" RESET, args);
            printf("Apakah maksudmu '%sLOGIN%s'?\n", YELLOW, RESET);
            return;
        }
        auth_handleLogin();
    }

    else if ((str_compare(mainCommand, "LOGOUT") == 0)) {
        if (argsCount > 1) {
            printf(RED "Perintah '%s' tidak dikenali.\n" RESET, args);
            printf("Apakah maksudmu '%sLOGOUT%s'?\n", YELLOW, RESET);
            return;
        }
        auth_handleLogout();
    }

    else if ((str_compare(mainCommand, "REGISTER") == 0)) {
        if (argsCount > 1) {
            printf(RED "Perintah '%s' tidak dikenali.\n" RESET, args);
            printf("Apakah maksudmu '%sREGISTER%s'?\n", YELLOW, RESET);
            return;
        }
        auth_handleRegister();
    }

    else if ((str_compare(mainCommand, "PROFILE") == 0)) {
        if (argsCount != 2) {
            if (argsCount == 1) {
                printf(RED "Perintah '%s' tidak dikenali.\n" RESET, args);
                printf("Apakah maksudmu '%sPROFILE <username>%s'?\n", YELLOW, RESET);
            }
            
            else {
                printf(RED "Perintah '%s' tidak dikenali.\n" RESET, args);
                char tempUsername[USERNAME_MAX_LENGTH];
                cli_getKata(args, 1, tempUsername);

                printf("Apakah maksudmu '%sPROFILE %s%s'?\n", YELLOW, tempUsername, RESET);
            }
            return;
        }
        char username[USERNAME_MAX_LENGTH];
        cli_getKata(args, 1, username);

        auth_handleProfile(username);
    }

    // POST COMMANDS
    // --------------------------------------------------


    else if (str_compare(mainCommand, "POST") == 0) {
        if (argsCount > 1) {
            printf(RED "Perintah '%s' tidak dikenali.\n" RESET, args);
            printf("Apakah maksudmu '%sPOST%s'?\n", YELLOW, RESET);
            return;
        }
        post_handleCreate();
    }

    else if (str_compare(mainCommand, "VIEW_POST") == 0) {
        if (argsCount != 2) {
            if (argsCount == 1) {
                printf(RED "Perintah '%s' tidak dikenali.\n" RESET, args);
                printf("Apakah maksudmu '%sVIEW_POST <post_id>%s'?\n", YELLOW, RESET);
            }
            
            else {
                printf(RED "Perintah '%s' tidak dikenali.\n" RESET, args);
                char tempUsername[USERNAME_MAX_LENGTH];
                cli_getKata(args, 1, tempUsername);

                printf("Apakah maksudmu '%sVIEW_POST %s%s'?\n", YELLOW, tempUsername, RESET);
            }
            return;
        }
        char postId[8];
        cli_getKata(args, 1, postId);
        post_handleView(postId);
    }

    else if (str_compare(mainCommand, "DELETE_POST") == 0) {
        if (argsCount != 2) {
            if (argsCount == 1) {
                printf(RED "Perintah '%s' tidak dikenali.\n" RESET, args);
                printf("Apakah maksudmu '%sDELETE_POST <post_id>%s'?\n", YELLOW, RESET);
            }
            
            else {
                printf(RED "Perintah '%s' tidak dikenali.\n" RESET, args);
                char tempUsername[USERNAME_MAX_LENGTH];
                cli_getKata(args, 1, tempUsername);

                printf("Apakah maksudmu '%sDELETE_POST %s%s'?\n", YELLOW, tempUsername, RESET);
            }
            return;
        }
        char idToken[20];
        cli_getKata(args, 1, idToken);
        post_handleDelete(idToken);
    } 
    
    // SUBGRODDIT COMMANDS
    // --------------------------------------------------

    else if (str_compare(mainCommand, "CREATE_SUBGRODDIT") == 0) {
        if (argsCount != 2) {
            if (argsCount == 1) {
                printf(RED "Perintah '%s' tidak dikenali.\n" RESET, args);
                printf("Apakah maksudmu '%sCREATE_SUBGRODDIT <name>%s'?\n", YELLOW, RESET);
            }
            
            else {
                printf(RED "Perintah '%s' tidak dikenali.\n" RESET, args);
                char tempUsername[USERNAME_MAX_LENGTH];
                cli_getKata(args, 1, tempUsername);

                printf("Apakah maksudmu '%sCREATE_SUBGRODDIT %s%s'?\n", YELLOW, tempUsername, RESET);
            }
            return;
        }
        char name[MAX_NAME_LENGTH];
        cli_getKata(args, 1, name);
        subgroddit_handleCreate(name);
    }

    else if (str_compare(mainCommand, "VIEW_SUBGRODDIT") == 0) {
        if (argsCount != 4) {
            if (argsCount == 1) {
                printf(RED "Perintah '%s' tidak dikenali.\n" RESET, args);
                printf("Apakah maksudmu '%sVIEW_SUBGRODDIT <name> <mode> <order>%s'?\n", YELLOW, RESET);
            }
            
            else if (argsCount == 2) {
                printf(RED "Perintah '%s' tidak dikenali.\n" RESET, args);
                char tempUsername[USERNAME_MAX_LENGTH];
                cli_getKata(args, 1, tempUsername);

                printf("Apakah maksudmu '%sVIEW_SUBGRODDIT %s <mode> <order>%s'?\n", YELLOW, tempUsername, RESET);
            }

            else if (argsCount == 3) {
                printf(RED "Perintah '%s' tidak dikenali.\n" RESET, args);
                char tempUsername[USERNAME_MAX_LENGTH];
                char tempMode[10];
                cli_getKata(args, 1, tempUsername);
                cli_getKata(args, 2, tempMode);

                printf("Apakah maksudmu '%sVIEW_SUBGRODDIT %s %s <order>%s'?\n", YELLOW, tempUsername, tempMode, RESET);
            }

            else {
                printf(RED "Perintah '%s' tidak dikenali.\n" RESET, args);
                char tempUsername[USERNAME_MAX_LENGTH];
                cli_getKata(args, 1, tempUsername);

                printf("Apakah maksudmu '%sVIEW_SUBGRODDIT %s%s'?\n", YELLOW, tempUsername, RESET);
            }
            return;
        }
        char name[MAX_NAME_LENGTH];
        cli_getKata(args, 1, name);
        char mode[10];
        cli_getKata(args, 2, mode);
        char order[10];
        cli_getKata(args, 3, order);
        subgroddit_handleView(name, mode, order);
    }

    // COMMENT AND REPLY COMMANDS
    // --------------------------------------------------

    else if ((str_compare(mainCommand, "COMMENT") == 0)){
        if (argsCount != 3) {
            if (argsCount == 1) {
                printf(RED "Perintah '%s' tidak dikenali.\n" RESET, args);
                printf("Apakah maksudmu '%sCOMMENT <post_id> <parent_comment_id>%s'?\n", YELLOW, RESET);
            }
            
            else if (argsCount == 2) {
                printf(RED "Perintah '%s' tidak dikenali.\n" RESET, args);
                char tempUsername[USERNAME_MAX_LENGTH];
                cli_getKata(args, 1, tempUsername);

                printf("Apakah maksudmu '%sCOMMENT %s <parent_comment_id>%s'?\n", YELLOW, tempUsername, RESET);
            }

            else {
                printf(RED "Perintah '%s' tidak dikenali.\n" RESET, args);
                char tempUsername[USERNAME_MAX_LENGTH];
                cli_getKata(args, 1, tempUsername);

                printf("Apakah maksudmu '%sCOMMENT %s%s'?\n", YELLOW, tempUsername, RESET);
            }
            return;
        }
        char postID[10];
        char parentCommentID[10];
        cli_getKata(args, 1, postID);
        cli_getKata(args, 2, parentCommentID);
        comment_handleCreate(postID, parentCommentID);
    }

    else if ((str_compare(mainCommand, "DELETE_COMMENT") == 0)){
        if (argsCount != 3) {
            if (argsCount == 1) {
                printf(RED "Perintah '%s' tidak dikenali.\n" RESET, args);
                printf("Apakah maksudmu '%sDELETE_COMMENT <post_id> <comment_id>%s'?\n", YELLOW, RESET);
            }
            
            else if (argsCount == 2) {
                printf(RED "Perintah '%s' tidak dikenali.\n" RESET, args);
                char tempUsername[USERNAME_MAX_LENGTH];
                cli_getKata(args, 1, tempUsername);

                printf("Apakah maksudmu '%sDELETE_COMMENT %s <comment_id>%s'?\n", YELLOW, tempUsername, RESET);
            }

            else {
                printf(RED "Perintah '%s' tidak dikenali.\n" RESET, args);
                char tempUsername[USERNAME_MAX_LENGTH];
                cli_getKata(args, 1, tempUsername);

                printf("Apakah maksudmu '%sDELETE_COMMENT %s%s'?\n", YELLOW, tempUsername, RESET);
            }
            return;
        }
        char postID[10];
        char commentID[10];
        cli_getKata(args, 1, postID);
        cli_getKata(args, 2, commentID);
        comment_handleDelete(postID, commentID);
    }

    // VOTING COMMANDS
    // --------------------------------------------------

    else if (str_compare(mainCommand, "UPVOTE_POST") == 0) {
        if (argsCount != 2) {
            if (argsCount == 1) {
                printf(RED "Perintah '%s' tidak dikenali.\n" RESET, args);
                printf("Apakah maksudmu '%sUPVOTE_POST <post_id>%s'?\n", YELLOW, RESET);
            }
            
            else {
                printf(RED "Perintah '%s' tidak dikenali.\n" RESET, args);
                char tempUsername[USERNAME_MAX_LENGTH];
                cli_getKata(args, 1, tempUsername);

                printf("Apakah maksudmu '%sUPVOTE_POST %s%s'?\n", YELLOW, tempUsername, RESET);
            }
            return;
        }

        char postIdStr[10];
        cli_getKata(args, 1, postIdStr);

        vote_handleVotePost(postIdStr, UPVOTE);
    }

    else if (str_compare(mainCommand, "DOWNVOTE_POST") == 0) {
        if (argsCount != 2) {
            if (argsCount == 1) {
                printf(RED "Perintah '%s' tidak dikenali.\n" RESET, args);
                printf("Apakah maksudmu '%sDOWNVOTE_POST <post_id>%s'?\n", YELLOW, RESET);
            }
            
            else {
                printf(RED "Perintah '%s' tidak dikenali.\n" RESET, args);
                char tempUsername[USERNAME_MAX_LENGTH];
                cli_getKata(args, 1, tempUsername);

                printf("Apakah maksudmu '%sDOWNVOTE_POST %s%s'?\n", YELLOW, tempUsername, RESET);
            }
            return;
        }

        char postIdStr[10];
        cli_getKata(args, 1, postIdStr);

        vote_handleVotePost(postIdStr, DOWNVOTE);
    }

    else if (str_compare(mainCommand, "UNDO_VOTE_POST") == 0) {
        if (argsCount != 2) {
            if (argsCount == 1) {
                printf(RED "Perintah '%s' tidak dikenali.\n" RESET, args);
                printf("Apakah maksudmu '%sUNDO_VOTE_POST <post_id>%s'?\n", YELLOW, RESET);
            }
            
            else {
                printf(RED "Perintah '%s' tidak dikenali.\n" RESET, args);
                char tempUsername[USERNAME_MAX_LENGTH];
                cli_getKata(args, 1, tempUsername);

                printf("Apakah maksudmu '%sUNDO_VOTE_POST %s%s'?\n", YELLOW, tempUsername, RESET);
            }
            return;
        }

        char postIdStr[10];
        cli_getKata(args, 1, postIdStr);

        vote_handleUndoVotePost(postIdStr);
    }

    else if (str_compare(mainCommand, "UPVOTE_COMMENT") == 0) {
        char postIdStr[10];
        char commentIdStr[10];
        cli_getKata(args, 1, postIdStr);
        cli_getKata(args, 2, commentIdStr);

        vote_handleVoteComment(postIdStr, commentIdStr, UPVOTE);
    }

    else if (str_compare(mainCommand, "DOWNVOTE_COMMENT") == 0) {
        if (argsCount != 3) {
            if (argsCount == 1) {
                printf(RED "Perintah '%s' tidak dikenali.\n" RESET, args);
                printf("Apakah maksudmu '%sDOWNVOTE_COMMENT <post_id> <comment_id>%s'?\n", YELLOW, RESET);
            }
            
            else if (argsCount == 2) {
                printf(RED "Perintah '%s' tidak dikenali.\n" RESET, args);
                char tempUsername[USERNAME_MAX_LENGTH];
                cli_getKata(args, 1, tempUsername);

                printf("Apakah maksudmu '%sDOWNVOTE_COMMENT %s <comment_id>%s'?\n", YELLOW, tempUsername, RESET);
            }

            else {
                printf(RED "Perintah '%s' tidak dikenali.\n" RESET, args);
                char tempUsername[USERNAME_MAX_LENGTH];
                cli_getKata(args, 1, tempUsername);

                printf("Apakah maksudmu '%sDOWNVOTE_COMMENT %s%s'?\n", YELLOW, tempUsername, RESET);
            }
            return;
        }

        char postIdStr[10];
        char commentIdStr[10];
        cli_getKata(args, 1, postIdStr);
        cli_getKata(args, 2, commentIdStr);

        vote_handleVoteComment(postIdStr, commentIdStr, DOWNVOTE);
    }

    else if (str_compare(mainCommand, "UNDO_VOTE_COMMENT") == 0) {
        if (argsCount != 3) {
            if (argsCount == 1) {
                printf(RED "Perintah '%s' tidak dikenali.\n" RESET, args);
                printf("Apakah maksudmu '%sUNDO_VOTE_COMMENT <post_id> <comment_id>%s'?\n", YELLOW, RESET);
            }
            
            else if (argsCount == 2) {
                printf(RED "Perintah '%s' tidak dikenali.\n" RESET, args);
                char tempUsername[USERNAME_MAX_LENGTH];
                cli_getKata(args, 1, tempUsername);

                printf("Apakah maksudmu '%sUNDO_VOTE_COMMENT %s <comment_id>%s'?\n", YELLOW, tempUsername, RESET);
            }

            else {
                printf(RED "Perintah '%s' tidak dikenali.\n" RESET, args);
                char tempUsername[USERNAME_MAX_LENGTH];
                cli_getKata(args, 1, tempUsername);

                printf("Apakah maksudmu '%sUNDO_VOTE_COMMENT %s%s'?\n", YELLOW, tempUsername, RESET);
            }
            return;
        }

        char postIdStr[10];
        char commentIdStr[10];
        cli_getKata(args, 1, postIdStr);
        cli_getKata(args, 2, commentIdStr);

        vote_handleUndoVoteComment(postIdStr, commentIdStr);
    }

    // SOCIAL COMMANDS
    // --------------------------------------------------

    else if ((str_compare(mainCommand, "FOLLOW") == 0)) {
        if (argsCount != 2) {
            if (argsCount == 1) {
                printf(RED "Perintah '%s' tidak dikenali.\n" RESET, args);
                printf("Apakah maksudmu '%sFOLLOW <username>%s'?\n", YELLOW, RESET);
            }
            
            else {
                printf(RED "Perintah '%s' tidak dikenali.\n" RESET, args);
                char tempUsername[USERNAME_MAX_LENGTH];
                cli_getKata(args, 1, tempUsername);

                printf("Apakah maksudmu '%sFOLLOW %s%s'?\n", YELLOW, tempUsername, RESET);
            }
            return;
        }
        char username[USERNAME_MAX_LENGTH];
        cli_getKata(args, 1, username);
        social_handleFollow(username);
    }

    else if ((str_compare(mainCommand, "UNFOLLOW") == 0)) {
        if (argsCount != 2) {
            if (argsCount == 1) {
                printf(RED "Perintah '%s' tidak dikenali.\n" RESET, args);
                printf("Apakah maksudmu '%sUNFOLLOW <username>%s'?\n", YELLOW, RESET);
            }
            
            else {
                printf(RED "Perintah '%s' tidak dikenali.\n" RESET, args);
                char tempUsername[USERNAME_MAX_LENGTH];
                cli_getKata(args, 1, tempUsername);

                printf("Apakah maksudmu '%sUNFOLLOW %s%s'?\n", YELLOW, tempUsername, RESET);
            }
            return;
        }
        char username[USERNAME_MAX_LENGTH];
        cli_getKata(args, 1, username);
        social_handleUnfollow(username);
    }

    else if ((str_compare(mainCommand, "FOLLOWERS") == 0)) {
        if (argsCount != 2) {
            if (argsCount == 1) {
                printf(RED "Perintah '%s' tidak dikenali.\n" RESET, args);
                printf("Apakah maksudmu '%sFOLLOWERS <username>%s'?\n", YELLOW, RESET);
            }
            
            else {
                printf(RED "Perintah '%s' tidak dikenali.\n" RESET, args);
                char tempUsername[USERNAME_MAX_LENGTH];
                cli_getKata(args, 1, tempUsername);

                printf("Apakah maksudmu '%sFOLLOWERS %s%s'?\n", YELLOW, tempUsername, RESET);
            }
            return;
        }
        char username[USERNAME_MAX_LENGTH];
        cli_getKata(args, 1, username);
        social_handleViewFollowers(username);
    }

    else if ((str_compare(mainCommand, "FOLLOWING") == 0)) {
        if (argsCount != 2) {
            if (argsCount == 1) {
                printf(RED "Perintah '%s' tidak dikenali.\n" RESET, args);
                printf("Apakah maksudmu '%sFOLLOWING <username>%s'?\n", YELLOW, RESET);
            }
            
            else {
                printf(RED "Perintah '%s' tidak dikenali.\n" RESET, args);
                char tempUsername[USERNAME_MAX_LENGTH];
                cli_getKata(args, 1, tempUsername);

                printf("Apakah maksudmu '%sFOLLOWING %s%s'?\n", YELLOW, tempUsername, RESET);
            }
            return;
        }
        char username[USERNAME_MAX_LENGTH];
        cli_getKata(args, 1, username);
        social_handleViewFollowing(username);
    }

    else if ((str_compare(mainCommand, "SAVE") == 0) && argsCount == 1) {
        saveDataHandler();
    }
    
    else {
        printf(RED"Perintah '%s' tidak dikenali.\n"RESET, args);
    }
}

void initializeData(const char *folderName)
{

    char pathUser[256];
    snprintf(pathUser, sizeof(pathUser), "%s/user.csv", folderName);
    parseUserCSV(pathUser);

    char pathSubgroddit[256];
    snprintf(pathSubgroddit, sizeof(pathSubgroddit), "%s/subgroddit.csv", folderName);
    parseSubgrodditCSV(pathSubgroddit);

    char pathPost[256];
    snprintf(pathPost, sizeof(pathPost), "%s/post.csv", folderName);
    parsePostCSV(pathPost);

    char pathComment[256];
    snprintf(pathComment, sizeof(pathComment), "%s/comment.csv", folderName);
    parseCommentCSV(pathComment);

    char pathVoting[256];
    snprintf(pathVoting, sizeof(pathVoting), "%s/voting.csv", folderName);
    parseVotingCSV(pathVoting);

    char pathSocial[256];
    snprintf(pathSocial, sizeof(pathSocial), "%s/social.csv", folderName);
    parseSocialCSV(pathSocial);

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
            if (socialList.matrix[i][j])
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
            if (socialList.matrix[i][j] && socialList.matrix[j][i])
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