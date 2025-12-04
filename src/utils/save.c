#include "save.h"

#include <stdio.h>
#include <sys/stat.h>
#include <sys/types.h>

#include "comment.h"
#include "post.h"
#include "social.h"
#include "subgroddit.h"
#include "time_stamp.h"
#include "user.h"

#include "string_utils.h"
#include "cli_parser.h"

int createDirectory(const char *path) {
#ifdef _WIN32
    return mkdir(path);
#else
    return mkdir(path, 0777);
#endif
}

static void saveUserCSV(const char *folderName) {
    char path[256];
    snprintf(path, sizeof(path), "%s/user.csv", folderName);
    FILE *fuser = fopen(path, "w");
    if (!fuser) return;
    fprintf(fuser, "user_id,username,password,karma,created_at\n");
    for (int i = 0; i < MAX_USER_ID; i++) {
        if (userList[i] == NULL) continue;
        char buf[20];
        timeStamp_toString(userList[i]->created_at, buf);
        fprintf(fuser, "USER%03d,%s,%s,%d,%s\n", i, userList[i]->username, userList[i]->password, userList[i]->karma, buf);
    }
    fclose(fuser);
}

static void saveSubgrodditCSV(const char *folderName) {
    char path[256];
    snprintf(path, sizeof(path), "%s/subgroddit.csv", folderName);
    FILE *fsub = fopen(path, "w");
    if (!fsub) return;
    fprintf(fsub, "subgroddit_id,name\n");
    for (int i = 0; i < MAX_SUB_ID; i++) {
        if (subgrodditList[i] == NULL) continue;
        fprintf(fsub, "S%03d,%s\n", i, subgrodditList[i]->name);
    }
    fclose(fsub);
}

static void savePostCSV(const char *folderName) {
    char path[256];
    snprintf(path, sizeof(path), "%s/post.csv", folderName);
    FILE *fpost = fopen(path, "w");
    if (!fpost) return;
    fprintf(fpost, "post_id,subgroddit_id,author_id,title,content,created_at,upvotes,downvotes\n");
    for (int i = 0; i < POST_MAX_ID; i++) {
        Post *p = postList[i];
        if (p == NULL) continue;
        char buf[20];
        timeStamp_toString(p->created_at, buf);
        fprintf(fpost, "P%03d,S%03d,USER%03d,\"%s\",\"%s\",%s,%d,%d\n", i, p->subgroddit_id, p->author_id, p->title, p->content, buf, p->upvotes, p->downvotes);
    }
    fclose(fpost);
}

static void saveCommentCSV(const char *folderName) {
    char path[256];
    snprintf(path, sizeof(path), "%s/comment.csv", folderName);
    FILE *fcomment = fopen(path, "w");
    if (!fcomment) return;
    fprintf(fcomment, "comment_id,post_id,author_id,parent_comment_id,content,upvotes,downvotes\n");
    for (int i = 0; i < POST_MAX_ID; i++) {
        Post *p = postList[i];
        if (p == NULL) continue;
        Node *cNode = p->comments->first;
        while (cNode) {
            Node *stack[1000];
            int top = 0;
            stack[top++] = cNode;
            while (top > 0) {
                Node *node = stack[--top];
                Comment *cc = (Comment *)node->data;
                fprintf(fcomment, "%d,P%03d,USER%03d,%d,\"%s\",%d,%d\n", cc->id, cc->post_id, cc->author_id, cc->parent_comment_id, cc->content, cc->upvotes, cc->downvotes);
                Node *rNode = cc->replies ? cc->replies->first : NULL;
                while (rNode) {
                    stack[top++] = rNode;
                    rNode = rNode->next;
                }
            }
            cNode = cNode->next;
        }
    }
    fclose(fcomment);
}

static void saveVotingCSV(const char *folderName) {
    char path[256];
    snprintf(path, sizeof(path), "%s/voting.csv", folderName);
    FILE *fvote = fopen(path, "w");
    if (!fvote) return;
    fprintf(fvote, "user_id,target_type,target_id,vote_type\n");
    for (int i = 0; i < POST_MAX_ID; i++) {
        Post *p = postList[i];
        if (p == NULL) continue;
        Node *vNode = p->votes->first;
        while (vNode) {
            Vote *v = (Vote *)vNode->data;
            fprintf(fvote, "USER%03d,POST,P%03d,%s\n", v->user_id, v->target_id, v->type == UPVOTE ? "UPVOTE" : "DOWNVOTE");
            vNode = vNode->next;
        }
        Node *cNode = p->comments->first;
        while (cNode) {
            Node *stack[1000];
            int top = 0;
            stack[top++] = cNode;
            while (top > 0) {
                Node *node = stack[--top];
                Comment *cc = (Comment *)node->data;
                Node *cvNode = cc->votes ? cc->votes->first : NULL;
                while (cvNode) {
                    Vote *v = (Vote *)cvNode->data;
                    fprintf(fvote, "USER%03d,COMMENT,%d,%s\n", v->user_id, v->target_id, v->type == UPVOTE ? "UPVOTE" : "DOWNVOTE");
                    cvNode = cvNode->next;
                }
                Node *rNode = cc->replies ? cc->replies->first : NULL;
                while (rNode) {
                    stack[top++] = rNode;
                    rNode = rNode->next;
                }
            }
            cNode = cNode->next;
        }
    }
    fclose(fvote);
}

static void saveSocialCSV(const char *folderName) {
    char path[256];
    snprintf(path, sizeof(path), "%s/social.csv", folderName);
    FILE *fsocial = fopen(path, "w");
    if (!fsocial) return;
    fprintf(fsocial, "user_id,following_id\n");
    for (int i = 0; i < MAX_ID; i++) {
        for (int j = 0; j < MAX_ID; j++) {
            if (socialList.matrix[i][j]) {
                fprintf(fsocial, "USER%03d,USER%03d\n", i, j);
            }
        }
    }
    fclose(fsocial);
}

void saveData(const char *folderName) {
    saveUserCSV(folderName);
    saveSubgrodditCSV(folderName);
    savePostCSV(folderName);
    saveCommentCSV(folderName);
    saveVotingCSV(folderName);
    saveSocialCSV(folderName);
}

void saveDataHandler() {
    char folderName[256];
    printf("Masukkan nama folder penyimpanan: ");
    
    cli_getInput(folderName, sizeof(folderName));

    char path[300];
    snprintf(path, sizeof(path), "data/%s", folderName);

    struct stat st = {0};
    int folderExists = (stat(path, &st) == 0);

    if (!folderExists) {
        printf("\nBelum terdapat %s. Akan dilakukan pembuatan %s terlebih dahulu.\n", folderName, folderName);
        printf("\nMohon tunggu...\n1...\n2...\n3...\n");
        if (createDirectory(path) == 0) {
            printf("\n%s sudah berhasil dibuat.\n", folderName);
        } else {
            printf("\nGagal membuat folder %s!\n", folderName);
            return;
        }
    }

    printf("\nAnda akan melakukan penyimpanan di %s.\n", folderName);
    printf("\nMohon tunggu...\n1...\n2...\n3...\n");

    saveData(path);

    printf("\nPenyimpanan telah berhasil dilakukan!\n\n");
}