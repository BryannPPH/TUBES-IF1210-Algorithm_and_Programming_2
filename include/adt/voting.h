#ifndef VOTING_H
#define VOTING_H

typedef enum VoteType {
    UPVOTE,
    DOWNVOTE
} VoteType;

typedef enum VoteTarget {
    POST,
    COMMENT
} VoteTarget;

typedef struct Vote {
    int user_id;
    int target_id;
    VoteTarget target;
    VoteType type;
} Vote;

/**
 * @brief Membuat objek vote baru untuk target tertentu.
 * @param user_id ID pemberi vote.
 * @param target_id ID post/komentar.
 * @param target Jenis target.
 * @param type Jenis vote (UP/DOWN).
 * @return Pointer Vote atau NULL bila alokasi gagal.
 */
Vote *vote_create(int user_id, int target_id, VoteTarget target, VoteType type);

/**
 * @brief Menghapus objek vote dari memori.
 * @param vote Pointer vote yang akan dibebaskan.
 */
void vote_delete(Vote *vote);

/**
 * @brief Komparator vote berdasarkan user_id.
 * @param a Pointer Vote pertama.
 * @param b Pointer Vote kedua.
 * @return Selisih user_id untuk kebutuhan pencarian/sorting.
 */
int vote_cmpById(const void *a, const void *b);

#endif