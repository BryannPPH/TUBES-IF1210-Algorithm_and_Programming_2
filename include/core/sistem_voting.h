#ifndef SISTEM_VOTING_H
#define SISTEM_VOTING_H

#include "../adt/voting.h"
#include "../adt/linked_list.h"
#include "../adt/user.h"
#include "../adt/boolean.h"
#include "../adt/post.h"
#include "../adt/comment.h"

typedef struct SistemVoting
{
    List *votes;

} SistemVoting;

typedef struct VoteKeys
{
    int user_id;
    int target_id;
    VoteTarget target;
} VoteKeys;

/**
 * @brief Membuat sistem voting baru
 * @return Pointer ke sistemvoting yang baru
 */

SistemVoting *sistem_voting_create();

/**
 * @brief Menghapus sistem voting dan semua votes di dalamnya
 * @param sv SistemVoting yang akan dihapus
 */

void sistem_voting_delete(SistemVoting *sv);

/**
 * @brief fetch suatu vote baru
 * @param sv Sistem Voting
 * @param user_id ID user yang vote
 * @param target_id ID post/comment yang di vote
 * @param target Jenis target (post/comment)
 */
Vote *getVote(SistemVoting *sv, int user_id, int target_id, VoteTarget target);

/**
 * @brief Menambahkan vote baru
 * @param sv Sistem Voting
 * @param user_id ID user yang vote
 * @param target_id ID post/comment yang di-vote
 * @param target Jenis target (bisa post atau comment)
 * @param userList Array user untuk update karma
 * @param author_id ID pemilik konten (untuk update karma)
 * @return true jika berhasil, false jika gagal
 */

boolean addVote(SistemVoting *sv, int user_id, int target_id, VoteTarget target, VoteType type, User **userList, int author_id);

/**
 * @brief Mengubah vote yang udah ada
 * @param sv Sistem Voting
 * @param user_id ID User
 * @param target_id ID target
 * @param target Jenis target
 * @param new_type Vote type baru
 * @param userList Array user untuk update karma
 * @param author_id ID pemilik konten
 * @return true jika berhasil, false jika belum pernah vote
 */

boolean ubahVote(SistemVoting *sv, int user_id, int target_id, VoteTarget target,
                 VoteType typeBaru, User **userList, int author_id);

/**
 * @brief Fungsi comparator untuk mencari vote berdasarkan user_id, target_id, dan target
 * @param a Pointer ke Vote
 * @param b Pointer ke VoteKeys
 * @return 0 jika match, non-zero jika tidak match
 */
int cmpByUserAndTarget(const void *a, const void *b);

/**
 * @brief Membatalkan vote / remove vote
 * @param sv Sistem Voting
 * @param user_id ID user
 * @param target_id ID target
 * @param target Jenis Target
 * @param userList Array user untuk update karma
 * @param author_id ID pemilik konten
 * @return true jika berhasil, false jika belum pernah vote
 */
boolean removeVote(SistemVoting *sv, int user_id, int target_id, VoteTarget target,
                   User **userList, int author_id);

/**
 * @brief Menghitung total upvote untuk target tertentu
 * @param sv Sistem Voting
 * @param target_id ID target
 * @param target Jenis target
 * @return Jumlah upvote
 */

int countUpVotes(SistemVoting *sv, int target_id, VoteTarget target);

/**
 * @brief Menghitung total upvote untuk target tertentu
 * @param sv Sistem Voting
 * @param target_id ID target
 * @param target Jenis target
 * @return Jumlah upvote
 */

int countDownVotes(SistemVoting *sv, int target_id, VoteTarget target);

/**
 * @brief Handler untuk command UPVOTE_POST
 * @param sv Sistem Voting
 * @param current_user User yang sedang login
 * @param post_id ID post yang di-vote
 * @param postList List semua post untuk validasi
 * @param userList Array User
 */

void command_upVotePost(SistemVoting *sv, User *current_user, int post_id, Post **postList, User **userList);

/**
 * @brief Handler untuk command DOWNVOTE_POST
 * @param sv Sistem Voting
 * @param current_user User yang sedang login
 * @param post_id ID post yang di-vote
 * @param postList List semua post untuk validasi
 * @param userList Array User
 */

void command_downVotePost(SistemVoting *sv, User *current_user, int post_id, Post **postList, User **userList);

/**
 * @brief Handler untuk command UNDO_VOTE_POST
 * @param sv Sistem Voting
 * @param current_user User yang sedang login
 * @param post_id ID post yang di-vote
 * @param postList List semua post untuk validasi
 * @param userList Array User
 */

void command_undoVotePost(SistemVoting *sv, User *current_user, int post_id, Post **postList, User **userList);

/**
 * @brief Handler untuk command UPVOTE_COMMENT
 * @param sv Sistem Voting
 * @param current_user User yang sedang login
 * @param post_id ID post yang di-vote
 * @param comment_id ID comment
 * @param postList List semua post untuk validasi
 * @param userList Array User
 */

void command_upVoteComment(SistemVoting *sv, User *current_user, int post_id, int comment_id, Post **postList, User **userList);

/**
 * @brief Handler untuk command DOWNVOTE_COMMENT
 * @param sv Sistem Voting
 * @param current_user User yang sedang login
 * @param post_id ID post yang di-vote
 * @param comment_id ID comment
 * @param postList List semua post untuk validasi
 * @param userList Array User
 */

void command_downVoteComment(SistemVoting *sv, User *current_user, int post_id, int comment_id, Post **postList, User **userList);

/**
 * @brief Handler untuk command UNDO_VOTE_COMMENT
 * @param sv Sistem Voting
 * @param current_user User yang sedang login
 * @param post_id ID post yang di-vote
 * @param comment_id ID comment
 * @param postList List semua post untuk validasi
 * @param userList Array User
 */

void command_undoVoteComment(SistemVoting *sv, User *current_user, int post_id, int comment_id, Post **postList, User **userList);

#endif