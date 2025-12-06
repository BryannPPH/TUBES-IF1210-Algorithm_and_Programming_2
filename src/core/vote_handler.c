#include "vote_handler.h"

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>

#include "boolean.h"
#include "comment.h"
#include "linked_list.h"
#include "post.h"

#include "auth_handler.h"
#include "color.h"

static boolean parsePostId(const char *token, int *postId) {
    if (token == NULL || token[0] == '\0') {
        return false;
    }

    if (token[0] != 'P' && token[0] != 'p') {
        return false;
    }

    int value = 0;
    boolean hasDigit = false;
    for (int i = 1; token[i] != '\0'; i++) {
        if (!isdigit((unsigned char)token[i])) {
            return false;
        }
        value = value * 10 + (token[i] - '0');
        hasDigit = true;
    }

    if (!hasDigit) {
        return false;
    }

    *postId = value;
    return true;
}

static boolean parseCommentId(const char *token, int *commentId) {
    if (token == NULL || token[0] == '\0') {
        return false;
    }

    boolean hasDigit = false;
    for (int i = 0; token[i] != '\0'; i++) {
        if (!isdigit((unsigned char)token[i])) {
            return false;
        }
        hasDigit = true;
    }

    if (!hasDigit) {
        return false;
    }

    *commentId = atoi(token);
    return true;
}

static Vote *findVote(List *voteList, int userId) {
    if (voteList == NULL) {
        return NULL;
    }

    Vote temp;
    temp.user_id = userId;
    temp.target_id = 0;
    temp.target = POST;
    temp.type = UPVOTE;

    return (Vote *)list_find(voteList, &temp, vote_cmpById);
}

void vote_handleVotePost(char *postIdToken, VoteType type) {
    if (loggedInUser == NULL) {
        printf(RED "Anda harus login terlebih dahulu!\n" RESET);
        return;
    }

    int postId = -1;
    if (!parsePostId(postIdToken, &postId)) {
        printf(RED "Format ID post salah! " RESET YELLOW "Harus diawali dengan 'P'.\n" RESET);
        return;
    }

    Post *post = post_getById(postId);
    if (post == NULL) {
        printf(RED "POST DENGAN ID [P%03d] TIDAK DITEMUKAN!\n" RESET, postId);
        return;
    }

    if (loggedInUser->id == post->author_id) {
        printf(YELLOW "Anda tidak dapat memberikan vote pada post milik sendiri.\n" RESET);
        return;
    }

    Vote *existing = findVote(post->votes, loggedInUser->id);

    if (existing == NULL) {
        post_addVote(post, loggedInUser->id, type);
        if (type == UPVOTE) {
            printf(GREEN "Berhasil " BOLD "UPVOTE" RESET GREEN " pada post [P%03d].\n" RESET, postId);
        } else {
            printf(GREEN "Berhasil " BOLD "DOWNVOTE" RESET GREEN " pada post [P%03d].\n" RESET, postId);
        }
        return;
    }

    if (existing->type == type) {
        if (type == UPVOTE) {
            printf(YELLOW "Anda sudah memberikan UPVOTE pada post [P%03d].\n" RESET, postId);
        } else {
            printf(YELLOW "Anda sudah memberikan DOWNVOTE pada post [P%03d].\n" RESET, postId);
        }
        return;
    }

    post_addVote(post, loggedInUser->id, type);
    if (type == UPVOTE) {
        printf(CYAN "DOWNVOTE Anda pada post [P%03d] berhasil diubah menjadi " BOLD "UPVOTE" RESET CYAN ".\n" RESET, postId);
    } else {
        printf(CYAN "UPVOTE Anda pada post [P%03d] berhasil diubah menjadi " BOLD "DOWNVOTE" RESET CYAN ".\n" RESET, postId);
    }
}

void vote_handleUndoVotePost(char *postIdToken) {
    if (loggedInUser == NULL) {
        printf(RED "Anda harus login terlebih dahulu!\n" RESET);
        return;
    }

    int postId = -1;
    if (!parsePostId(postIdToken, &postId)) {
        printf(RED "Format ID post salah! " RESET YELLOW "Harus diawali dengan 'P'.\n" RESET);
        return;
    }

    Post *post = post_getById(postId);
    if (post == NULL) {
        printf(RED "Post dengan ID [P%03d] tidak ditemukan!\n" RESET, postId);
        return;
    }

    Vote *existing = findVote(post->votes, loggedInUser->id);
    if (existing == NULL) {
        printf(YELLOW "Anda belum memberikan vote pada post [P%03d].\n" RESET, postId);
        return;
    }

    post_removeVote(post, loggedInUser->id);
    printf(GREEN "Vote Anda pada post [P%03d] berhasil dibatalkan!\n" RESET, postId);
}

void vote_handleVoteComment(char *postIdToken, char *commentIdToken, VoteType type) {
    if (loggedInUser == NULL) {
        printf(RED "Anda harus login terlebih dahulu!\n" RESET);
        return;
    }

    int postId = -1;
    if (!parsePostId(postIdToken, &postId)) {
        printf(RED "Format ID post salah! " RESET YELLOW "Harus diawali dengan 'P'.\n" RESET);
        return;
    }

    int commentId = -1;
    if (!parseCommentId(commentIdToken, &commentId)) {
        printf(RED "ID komentar tidak valid.\n" RESET);
        return;
    }

    Post *post = post_getById(postId);
    if (post == NULL) {
        printf(RED "Post dengan ID [P%03d] tidak ditemukan!\n" RESET, postId);
        return;
    }

    Comment *comment = comment_getFromPost(post, commentId);
    if (comment == NULL) {
        printf(RED "Komentar #%d di post [P%03d] tidak ditemukan!\n" RESET, commentId, postId);
        return;
    }

    if (loggedInUser->id == comment->author_id) {
        printf(YELLOW "Anda tidak dapat memberikan vote pada komentar milik sendiri.\n" RESET);
        return;
    }

    Vote *existing = findVote(comment->votes, loggedInUser->id);

    if (existing == NULL) {
        comment_addVote(comment, loggedInUser->id, type);
        if (type == UPVOTE) {
            printf(GREEN "Anda berhasil memberikan " BOLD "UPVOTE" RESET GREEN " pada komentar #%d di post [P%03d].\n" RESET, commentId, postId);
        } else {
            printf(GREEN "Anda berhasil memberikan " BOLD "DOWNVOTE" RESET GREEN " pada komentar #%d di post [P%03d].\n" RESET, commentId, postId);
        }
        return;
    }

    if (existing->type == type) {
        if (type == UPVOTE) {
            printf(YELLOW "Anda sudah memberikan UPVOTE pada komentar #%d di post [P%03d].\n" RESET, commentId, postId);
        } else {
            printf(YELLOW "Anda sudah memberikan DOWNVOTE pada komentar #%d di post [P%03d].\n" RESET, commentId, postId);
        }
        return;
    }

    comment_addVote(comment, loggedInUser->id, type);
    if (type == UPVOTE) {
        printf(CYAN "DOWNVOTE Anda pada komentar #%d di post [P%03d] berhasil diubah menjadi " BOLD "UPVOTE" RESET CYAN ".\n" RESET, commentId, postId);
    } else {
        printf(CYAN "UPVOTE Anda pada komentar #%d di post [P%03d] berhasil diubah menjadi " BOLD "DOWNVOTE" RESET CYAN ".\n" RESET, commentId, postId);
    }
}

void vote_handleUndoVoteComment(char *postIdToken, char *commentIdToken) {
    if (loggedInUser == NULL) {
        printf(RED "Anda harus login terlebih dahulu!\n" RESET);
        return;
    }

    int postId = -1;
    if (!parsePostId(postIdToken, &postId)) {
        printf(RED "Format ID post salah! " RESET YELLOW "Harus diawali dengan 'P'.\n" RESET);
        return;
    }

    int commentId = -1;
    if (!parseCommentId(commentIdToken, &commentId)) {
        printf(RED "ID komentar tidak valid.\n" RESET);
        return;
    }

    Post *post = post_getById(postId);
    if (post == NULL) {
        printf(RED "Post dengan ID [P%03d] tidak ditemukan!\n" RESET, postId);
        return;
    }

    Comment *comment = comment_getFromPost(post, commentId);
    if (comment == NULL) {
        printf(RED "Komentar #%d di post [P%03d] tidak ditemukan!\n" RESET, commentId, postId);
        return;
    }

    Vote *existing = findVote(comment->votes, loggedInUser->id);
    if (existing == NULL) {
        printf(YELLOW "Anda belum memberikan vote pada komentar #%d di post [P%03d].\n" RESET, commentId, postId);
        return;
    }

    comment_removeVote(comment, loggedInUser->id);
    printf(GREEN "Vote Anda pada komentar #%d di post [P%03d] berhasil dibatalkan!\n" RESET, commentId, postId);
}
