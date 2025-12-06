#ifndef VOTE_HANDLER_H
#define VOTE_HANDLER_H

#include "voting.h"

/**
 * @brief Memberi atau mengubah vote pada post tertentu.
 * Menangani perintah UPVOTE_POST atau DOWNVOTE_POST.
 * @param postId ID post dalam format string.
 * @param type Jenis vote yang diinginkan.
 */
void vote_handleVotePost(char *postId, VoteType type);

/**
 * @brief Memberi atau mengubah vote pada komentar.
 * Menangani perintah UPVOTE_COMMENT atau DOWNVOTE_COMMENT.
 * @param postId ID post tempat komentar berada.
 * @param commentId ID komentar (string angka).
 * @param type Jenis vote baru.
 */
void vote_handleVoteComment(char *postId, char *commentId, VoteType type);

/**
 * @brief Mencabut vote user dari sebuah post.
 * Menanggani perintah UNDO_VOTE_POST.
 * @param postId ID post target.
 */
void vote_handleUndoVotePost(char *postId);

/**
 * @brief Mencabut vote user dari komentar.
 * Menangani perintah UNDO_VOTE_COMMENT.
 * @param postId ID post induk.
 * @param commentId ID komentar target.
 */
void vote_handleUndoVoteComment(char *postId, char *commentId);

#endif