#include "vote_handler.h"

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>

#include "boolean.h"
#include "comment.h"
#include "linked_list.h"
#include "post.h"

#include "auth_handler.h"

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
        printf("Anda harus login terlebih dahulu!\n");
        return;
    }

    int postId = -1;
    if (!parsePostId(postIdToken, &postId)) {
        printf("Format ID post salah! Harus diawali dengan 'P'.\n");
        return;
    }

    Post *post = post_getById(postId);
    if (post == NULL) {
        printf("POST DENGAN ID [P%03d] TIDAK DITEMUKAN!\n", postId);
        return;
    }

    if (loggedInUser->id == post->author_id) {
        printf("Anda tidak dapat memberikan vote pada post milik sendiri.\n");
        return;
    }

    Vote *existing = findVote(post->votes, loggedInUser->id);

    if (existing == NULL) {
        post_addVote(post, loggedInUser->id, type);
        if (type == UPVOTE) {
            printf("Berhasil UPVOTE pada post [P%03d].\n", postId);
        } else {
            printf("Berhasil DOWNVOTE pada post [P%03d].\n", postId);
        }
        return;
    }

    if (existing->type == type) {
        if (type == UPVOTE) {
            printf("Anda sudah memberikan UPVOTE pada post [P%03d].\n", postId);
        } else {
            printf("Anda sudah memberikan DOWNVOTE pada post [P%03d].\n", postId);
        }
        return;
    }

    post_addVote(post, loggedInUser->id, type);
    if (type == UPVOTE) {
        printf("DOWNVOTE Anda pada post [P%03d] berhasil diubah menjadi UPVOTE.\n", postId);
    } else {
        printf("UPVOTE Anda pada post [P%03d] berhasil diubah menjadi DOWNVOTE.\n", postId);
    }
}

void vote_handleUndoVotePost(char *postIdToken) {
    if (loggedInUser == NULL) {
        printf("Anda harus login terlebih dahulu!\n");
        return;
    }

    int postId = -1;
    if (!parsePostId(postIdToken, &postId)) {
        printf("Format ID post salah! Harus diawali dengan 'P'.\n");
        return;
    }

    Post *post = post_getById(postId);
    if (post == NULL) {
        printf("Post dengan ID [P%03d] tidak ditemukan!\n", postId);
        return;
    }

    Vote *existing = findVote(post->votes, loggedInUser->id);
    if (existing == NULL) {
        printf("Anda belum memberikan vote pada post [P%03d].\n", postId);
        return;
    }

    post_removeVote(post, loggedInUser->id);
    printf("Vote Anda pada post [P%03d] berhasil dibatalkan!\n", postId);
}

void vote_handleVoteComment(char *postIdToken, char *commentIdToken, VoteType type) {
    if (loggedInUser == NULL) {
        printf("Anda harus login terlebih dahulu!\n");
        return;
    }

    int postId = -1;
    if (!parsePostId(postIdToken, &postId)) {
        printf("Format ID post salah! Harus diawali dengan 'P'.\n");
        return;
    }

    int commentId = -1;
    if (!parseCommentId(commentIdToken, &commentId)) {
        printf("ID komentar tidak valid.\n");
        return;
    }

    Post *post = post_getById(postId);
    if (post == NULL) {
        printf("Post dengan ID [P%03d] tidak ditemukan!\n", postId);
        return;
    }

    Comment *comment = comment_getFromPost(post, commentId);
    if (comment == NULL) {
        printf("Komentar #%d di post [P%03d] tidak ditemukan!\n", commentId, postId);
        return;
    }

    if (loggedInUser->id == comment->author_id) {
        printf("Anda tidak dapat memberikan vote pada komentar milik sendiri.\n");
        return;
    }

    Vote *existing = findVote(comment->votes, loggedInUser->id);

    if (existing == NULL) {
        comment_addVote(comment, loggedInUser->id, type);
        if (type == UPVOTE) {
            printf("Anda berhasil memberikan UPVOTE pada komentar #%d di post [P%03d].\n", commentId, postId);
        } else {
            printf("Anda berhasil memberikan DOWNVOTE pada komentar #%d di post [P%03d].\n", commentId, postId);
        }
        return;
    }

    if (existing->type == type) {
        if (type == UPVOTE) {
            printf("Anda sudah memberikan UPVOTE pada komentar #%d di post [P%03d].\n", commentId, postId);
        } else {
            printf("Anda sudah memberikan DOWNVOTE pada komentar #%d di post [P%03d].\n", commentId, postId);
        }
        return;
    }

    comment_addVote(comment, loggedInUser->id, type);
    if (type == UPVOTE) {
        printf("DOWNVOTE Anda pada komentar #%d di post [P%03d] berhasil diubah menjadi UPVOTE.\n", commentId, postId);
    } else {
        printf("UPVOTE Anda pada komentar #%d di post [P%03d] berhasil diubah menjadi DOWNVOTE.\n", commentId, postId);
    }
}

void vote_handleUndoVoteComment(char *postIdToken, char *commentIdToken) {
    if (loggedInUser == NULL) {
        printf("Anda harus login terlebih dahulu!\n");
        return;
    }

    int postId = -1;
    if (!parsePostId(postIdToken, &postId)) {
        printf("Format ID post salah! Harus diawali dengan 'P'.\n");
        return;
    }

    int commentId = -1;
    if (!parseCommentId(commentIdToken, &commentId)) {
        printf("ID komentar tidak valid.\n");
        return;
    }

    Post *post = post_getById(postId);
    if (post == NULL) {
        printf("Post dengan ID [P%03d] tidak ditemukan!\n", postId);
        return;
    }

    Comment *comment = comment_getFromPost(post, commentId);
    if (comment == NULL) {
        printf("Komentar #%d di post [P%03d] tidak ditemukan!\n", commentId, postId);
        return;
    }

    Vote *existing = findVote(comment->votes, loggedInUser->id);
    if (existing == NULL) {
        printf("Anda belum memberikan vote pada komentar #%d di post [P%03d].\n", commentId, postId);
        return;
    }

    comment_removeVote(comment, loggedInUser->id);
    printf("Vote Anda pada komentar #%d di post [P%03d] berhasil dibatalkan!\n", commentId, postId);
}
