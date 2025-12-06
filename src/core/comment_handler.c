#include "comment_handler.h"

#include <stdio.h>
#include <stdlib.h>

#include "boolean.h"
#include "comment.h"
#include "post.h"
#include "time_stamp.h"

#include "auth_handler.h"

#include "cli_parser.h"
#include "color.h"
#include "string_utils.h"

static boolean parsePostId(const char *token, int *postId) {
    if (token == NULL || token[0] == '\0') return false;
    if (token[0] != 'P' && token[0] != 'p') return false;

    int value = 0;
    for (int i = 1; token[i] != '\0'; i++) {
        char ch = token[i];
        if (ch < '0' || ch > '9') return false;
        value = value * 10 + (ch - '0');
    }

    *postId = value;
    return true;
}

static boolean parseInt(const char *text, int *value) {
    if (text == NULL || text[0] == '\0') return false;

    char *endptr;
    long parsed = strtol(text, &endptr, 10);
    if (*endptr != '\0') return false;

    *value = (int)parsed;
    return true;
}

void comment_handleCreate(char *postID, char *parentCommentID) {
    if (loggedInUser == NULL) {
        printf(RED "Anda belum login, silakan login terlebih dahulu.\n" RESET);
        return;
    }

    int postId = 0;
    if (!parsePostId(postID, &postId)) {
        printf(RED "ID post tidak valid.\n" RESET);
        return;
    }

    Post *post = post_getById(postId);
    if (post == NULL) {
        printf(RED "Post P%03d tidak ditemukan.\n" RESET, postId);
        return;
    }

    int parentId = -1;
    if (!parseInt(parentCommentID, &parentId)) {
        printf(RED "ID komentar tidak valid.\n" RESET);
        return;
    }

    Comment *parentComment = NULL;
    if (parentId != -1) {
        parentComment = comment_getFromPost(post, parentId);
        if (parentComment == NULL) {
            printf(RED "Komentar #%d tidak ditemukan pada post P%03d.\n" RESET, parentId, postId);
            return;
        }
    }

    char content[COMMENT_MAX_LENGTH];
    printf(CYAN "Masukkan isi komentar:\n>> " RESET);
    cli_getInput(content, COMMENT_MAX_LENGTH);
    str_trim(content);
    if (str_length(content) == 0) {
        printf(RED "Komentar tidak boleh kosong.\n" RESET);
        return;
    }

    int newId = nextCommentID;
    Comment *newComment = comment_create(newId, postId, loggedInUser->id, parentId, timeStamp_now());
    if (newComment == NULL) {
        printf(RED "Gagal membuat komentar baru.\n" RESET);
        return;
    }

    comment_addContent(newComment, content, 0, 0);
    if (parentComment != NULL) {
        comment_addToParent(newComment, parentComment);
    } else {
        comment_addToParent(newComment, post);
    }

    if (parentId == -1) {
        printf(GREEN "Komentar baru " BOLD "#%d" RESET GREEN " berhasil ditambahkan ke post " BOLD "P%03d" RESET GREEN ".\n" RESET, newId, postId);
    } else {
        printf(GREEN "Balasan dengan id " BOLD "#%d" RESET GREEN " berhasil ditambahkan ke komentar " BOLD "#%d" RESET GREEN ".\n" RESET, newId, parentId);
    }
}

void comment_handleDelete(char *postID, char *commentID) {
    if (loggedInUser == NULL) {
        printf(RED "Anda belum login, silakan login terlebih dahulu.\n" RESET);
        return;
    }

    int postId = 0;
    if (!parsePostId(postID, &postId)) {
        printf(RED "ID post tidak valid.\n" RESET);
        return;
    }

    Post *post = post_getById(postId);
    if (post == NULL) {
        printf(RED "Post P%03d tidak ditemukan.\n" RESET, postId);
        return;
    }

    int commentId = 0;
    if (!parseInt(commentID, &commentId)) {
        printf(RED "ID komentar tidak valid.\n" RESET);
        return;
    }

    Comment *target = comment_getFromPost(post, commentId);
    if (target == NULL) {
        printf(RED "Komentar #%d tidak ditemukan pada post P%03d.\n" RESET, commentId, postId);
        return;
    }

    if (target->author_id != loggedInUser->id) {
        printf(RED "Anda hanya dapat menghapus komentar milik Anda sendiri.\n" RESET);
        return;
    }

    printf(YELLOW "Yakin ingin menghapus komentar #%d dan semua balasan di bawahnya?\n" RESET, commentId);
    printf(CYAN "(Y/N) >> " RESET);
    char buff[4];
    cli_getInput(buff, sizeof(buff));
    str_trim(buff);
    if (buff[0] == 'Y' || buff[0] == 'y') {
        comment_removeFromParent(target);
        comment_delete(target);
        printf(GREEN "Komentar #%d dan semua reply di bawahnya berhasil dihapus.\n" RESET, commentId);
    } else {
        printf(CYAN "Penghapusan komentar dibatalkan.\n" RESET);
    }
}
