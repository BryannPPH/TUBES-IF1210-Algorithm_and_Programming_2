#include "csv_parser.h"

#include <stdio.h>
#include <stdlib.h>

#include "comment.h"
#include "mesin_karakter.h"
#include "mesin_kata.h"
#include "post.h"
#include "social.h"
#include "subgroddit.h"
#include "time_stamp.h"
#include "user.h"
#include "voting.h"
#include "security.h"

#include "string_utils.h"

boolean isParsingData = true;

void parseUserCSV(const char *filename) {
    karakter_start(filename);
    kata_setCSVMode(true);

    /* Skip header */
    kata_start();         
    kata_advance();       
    kata_advance();       
    kata_advance();       
    kata_advance();
    kata_advance();

    while (!EOP)
    {
        char idbuf[10];
        kata_toString(kata_current, idbuf, sizeof(idbuf));

        int id = 0;
        for (int i = 4; idbuf[i] != '\0'; i++)
            id = id * 10 + (idbuf[i] - '0');

        kata_advance();

        char username[USERNAME_MAX_LENGTH];
        kata_toString(kata_current, username, USERNAME_MAX_LENGTH);
        kata_advance();

        char password[PASSWORD_MAX_LENGTH];
        kata_toString(kata_current, password, PASSWORD_MAX_LENGTH);
        kata_advance();

        int karma = kata_toInteger(kata_current);
        kata_advance();

        char tsbuf[25];
        kata_toString(kata_current, tsbuf, sizeof(tsbuf));
        TimeStamp ts = timeStamp_fromString(tsbuf);

        if (id >= 0 && id < MAX_USER_ID) {
            user_create(userList, id, username, password, ts, karma);
        }
        kata_start();
    }
}

void parsePostCSV(const char *filename) {
    karakter_start(filename);
    kata_setCSVMode(true);

    // Skip header
    kata_start(); 
    kata_advance(); 
    kata_advance(); 
    kata_advance(); 
    kata_advance(); 
    kata_advance();
    kata_advance();
    kata_advance();
    kata_advance();

    while (!EOP) {
        char post_id_buf[10];
        kata_toString(kata_current, post_id_buf, sizeof(post_id_buf));
        int post_id = 0;
        for (int i = 1; post_id_buf[i] != '\0'; i++)
            post_id = post_id * 10 + (post_id_buf[i] - '0');
        kata_advance();

        char subgroddit_id_buf[10];
        kata_toString(kata_current, subgroddit_id_buf, sizeof(subgroddit_id_buf));
        int subgroddit_id = 0;
        for (int i = 1; subgroddit_id_buf[i] != '\0'; i++)
            subgroddit_id = subgroddit_id * 10 + (subgroddit_id_buf[i] - '0');
        kata_advance();

        char author_id_buf[10];
        kata_toString(kata_current, author_id_buf, sizeof(author_id_buf));
        int author_id = 0;
        for (int i = 4; author_id_buf[i] != '\0'; i++)
            author_id = author_id * 10 + (author_id_buf[i] - '0');
        kata_advance();

        char title[TITLE_MAX_LENGTH];
        kata_toString(kata_current, title, TITLE_MAX_LENGTH);
        kata_advance();

        char content[CONTENT_MAX_LENGTH];
        kata_toString(kata_current, content, CONTENT_MAX_LENGTH);
        kata_advance();

        char tsbuf[25];
        kata_toString(kata_current, tsbuf, sizeof(tsbuf));
        TimeStamp ts = timeStamp_fromString(tsbuf);
        kata_advance();

        int upvotes = kata_toInteger(kata_current);
        kata_advance();

        int downvotes = kata_toInteger(kata_current);

        if (post_id >= 0 && post_id < POST_MAX_ID) {
            Post *p = post_create(post_id, subgroddit_id, author_id, ts);
            post_addContent(p, title, content, upvotes, downvotes);

            Subgroddit *sg = subgroddit_getById(subgroddit_id);
            if (sg != NULL) {
                list_insertLast(sg->posts, p);
            }
        }
        kata_start();
    }
}

void parseCommentCSV(const char *filename) {
    karakter_start(filename);
    kata_setCSVMode(true);

    // Skip header
    kata_start(); 
    kata_advance(); 
    kata_advance();
    kata_advance(); 
    kata_advance(); 
    kata_advance(); 
    kata_advance();
    kata_advance();

    while (!EOP) {
        int comment_id = kata_toInteger(kata_current);
        kata_advance();

        char post_id_buf[10];
        kata_toString(kata_current, post_id_buf, sizeof(post_id_buf));
        int post_id = 0;
        for (int i = 1; post_id_buf[i] != '\0'; i++)
            post_id = post_id * 10 + (post_id_buf[i] - '0');
        kata_advance();

        char author_id_buf[10];
        kata_toString(kata_current, author_id_buf, sizeof(author_id_buf));
        int author_id = 0;
        for (int i = 4; author_id_buf[i] != '\0'; i++)
            author_id = author_id * 10 + (author_id_buf[i] - '0');
        kata_advance();

        int parent_comment_id = kata_toInteger(kata_current);
        kata_advance();

        char content[COMMENT_MAX_LENGTH];
        kata_toString(kata_current, content, COMMENT_MAX_LENGTH);
        kata_advance();

        int upvotes = kata_toInteger(kata_current);
        kata_advance();

        int downvotes = kata_toInteger(kata_current);

        // Buat comment dan masukkan ke post terkait
        Post *parentPost = post_getById(post_id);
        if (parentPost != NULL) {
            Comment *c = comment_create(comment_id, post_id, author_id, parent_comment_id, parentPost->created_at);
            comment_addContent(c, content, upvotes, downvotes);

            if (parent_comment_id == -1) {
                comment_addToParent(c, parentPost);
            } else {
                Comment *parentComment = comment_getFromPost(parentPost, parent_comment_id);
                if (parentComment != NULL) {
                    comment_addToParent(c, parentComment);
                } 
            }
        }
        kata_start();
    }
}

void parseVotingCSV(const char *filename) {
    karakter_start(filename);
    kata_setCSVMode(true);

    // Skip header
    kata_start(); 
    kata_advance(); 
    kata_advance(); 
    kata_advance();
    kata_advance();

    while (!EOP) {
        char user_id_buf[10];
        kata_toString(kata_current, user_id_buf, sizeof(user_id_buf));
        int user_id = 0;
        for (int i = 4; user_id_buf[i] != '\0'; i++)
            user_id = user_id * 10 + (user_id_buf[i] - '0');
        kata_advance();

        char target_type_buf[10];
        kata_toString(kata_current, target_type_buf, sizeof(target_type_buf));
        VoteTarget target = (str_compare(target_type_buf, "POST") == 0) ? POST : COMMENT;
        kata_advance();

        char target_id_buf[10];
        kata_toString(kata_current, target_id_buf, sizeof(target_id_buf));
        int target_id = 0;
        if (target == POST) {
            for (int i = 1; target_id_buf[i] != '\0'; i++)
                target_id = target_id * 10 + (target_id_buf[i] - '0');
        } else {
            int i = 0;
            while (target_id_buf[i] >= '0' && target_id_buf[i] <= '9') {
                target_id = target_id * 10 + (target_id_buf[i] - '0');
                i++;
            }
        }
        kata_advance();

        char vote_type_buf[10];
        kata_toString(kata_current, vote_type_buf, sizeof(vote_type_buf));
        VoteType type = (str_compare(vote_type_buf, "UPVOTE") == 0) ? UPVOTE : DOWNVOTE;


        if (target == POST) {
            Post *p = post_getById(target_id);
            if (p == NULL) {
                printf("WARNING: Post ID %d not found for vote\n", target_id);
            } else {
                post_addVote(p, user_id, type);
            }
        } else if (target == COMMENT) {
            int found = 0;
            for (int i = 0; i < POST_MAX_ID; i++) {
                Post *p = postList[i];
                if (p != NULL) {
                    Comment *c = comment_getFromPost(p, target_id);
                    if (c != NULL) {
                        comment_addVote(c, user_id, type);
                        found = 1;
                        break;
                    }
                }
            }
            if (!found) {
                printf("WARNING: Comment ID %d not found for vote\n", target_id);
            }
        }
        kata_start();
    }
}

void parseSocialCSV(const char *filename) {
    karakter_start(filename);
    kata_setCSVMode(true);

    // Skip header
    kata_start(); // user_id
    kata_advance();
    kata_advance();

    while (!EOP) {
        char user_id_buf[16];
        kata_toString(kata_current, user_id_buf, sizeof(user_id_buf));
        int user_id = 0;
        for (int i = 4; user_id_buf[i] != '\0'; i++)
            user_id = user_id * 10 + (user_id_buf[i] - '0');
        kata_advance();

        char following_id_buf[16];
        kata_toString(kata_current, following_id_buf, sizeof(following_id_buf));
        int following_id = 0;
        for (int i = 4; following_id_buf[i] != '\0'; i++)
            following_id = following_id * 10 + (following_id_buf[i] - '0');

        // Tambahkan hubungan sosial
        social_follow(user_id, following_id);
        kata_start();
    }
}

void parseSubgrodditCSV(const char *filename) {
    karakter_start(filename);
    kata_setCSVMode(true);

    // Skip header
    kata_start();
    kata_advance(); 
    kata_advance();

    while (!EOP) {
        char sub_id_buf[10];
        kata_toString(kata_current, sub_id_buf, sizeof(sub_id_buf));
        int sub_id = 0;
        for (int i = 1; sub_id_buf[i] != '\0'; i++)
            sub_id = sub_id * 10 + (sub_id_buf[i] - '0');
        kata_advance();

        char name[MAX_NAME_LENGTH];
        kata_toString(kata_current, name, MAX_NAME_LENGTH);

        if (sub_id >= 0 && sub_id < MAX_SUB_ID) {
            subgroddit_create(sub_id, name);
        }

        kata_start();
    }
}

static void loadCSV_auto(const char *filepath, void (*parser)(const char *)) {
    if (!encryptionEnabled) {
        parser(filepath);
        return;
    }

    char *tempPath = security_loadCSV_Decrypted(filepath);
    if (tempPath == NULL) return;

    parser(tempPath);
}

void load(const char *folderName) {
    security_loadConfig(folderName);

    isParsingData = true;
    
    char pathUser[256];
    snprintf(pathUser, sizeof(pathUser), "%s/user.csv", folderName);
    loadCSV_auto(pathUser, parseUserCSV);

    char pathSubgroddit[256];
    snprintf(pathSubgroddit, sizeof(pathSubgroddit), "%s/subgroddit.csv", folderName);
    loadCSV_auto(pathSubgroddit, parseSubgrodditCSV);

    char pathPost[256];
    snprintf(pathPost, sizeof(pathPost), "%s/post.csv", folderName);
    loadCSV_auto(pathPost, parsePostCSV);

    char pathComment[256];
    snprintf(pathComment, sizeof(pathComment), "%s/comment.csv", folderName);
    loadCSV_auto(pathComment, parseCommentCSV);

    char pathVoting[256];
    snprintf(pathVoting, sizeof(pathVoting), "%s/voting.csv", folderName);
    loadCSV_auto(pathVoting, parseVotingCSV);

    char pathSocial[256];
    snprintf(pathSocial, sizeof(pathSocial), "%s/social.csv", folderName);
    loadCSV_auto(pathSocial, parseSocialCSV);

    isParsingData = false;
    if (hashingEnabled) {
        security_hashAllPlainPasswords();
    }

    printData();
    security_cleanupTempDec();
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

void printData() {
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