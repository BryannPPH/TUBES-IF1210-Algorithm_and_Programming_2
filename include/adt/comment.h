#ifndef COMMENT_H
#define COMMENT_H

#include "linked_list.h"
#include "time_stamp.h"
#include "voting.h"
#include "post.h"

#define COMMENT_MAX_LENGTH 512

typedef struct Comment {
    // Metadata

    int id;
    int post_id;
    int author_id;
    int parent_comment_id;

    // Isinya

    int upvotes;
    int downvotes;
    char content[COMMENT_MAX_LENGTH];
    TimeStamp created_at;
    List *votes;

    // Implementasi tree

    List *replies; // Diurutkan dari terbaru -> terlama
    void *parent; // Bisa Post* atau Comment*
} Comment;

/**
 * @brief ID komentar berikutnya yang akan dipakai saat parsing data atau membuat komentar baru.
 * @note akan diupdate otomatis setiap kali komentar baru dibuat.
 */
extern long long nextCommentID;

//  Konstruktor dan destruktor

/**
 * @brief Membuat objek komentar baru dengan metadata lengkap.
 * @param id ID komentar unik, gunakan `nextCommentID` untuk komentar baru.
 * @param post_id ID post tempat komentar berada.
 * @param author_id ID pengguna penulis komentar.
 * @param parent_comment_id ID komentar induk atau -1 bila komentar utama.
 * @param created_at Timestamp saat komentar dibuat.
 * @return Pointer ke objek Comment baru, atau NULL jika gagal.
 * @note nextCommentID akan diincrement otomatis bila pembuatan berhasil.
 */
Comment *comment_create(int id, int post_id, int author_id, int parent_comment_id, TimeStamp created_at);

/**
 * @brief Menghapus komentar beserta seluruh balasan dan vote-nya.
 * @param comment Pointer komentar yang ingin dihapus.
 */
void comment_delete(Comment *comment);

// Getter

/**
 * @brief Mencari komentar tertentu di dalam sebuah post menggunakan DFS.
 * @param post Pointer post sumber.
 * @param id ID komentar yang dicari.
 * @return Pointer ke komentar bila ditemukan, NULL jika tidak ada.
 */
Comment *comment_getFromPost(Post *post, int id);

// Manipulator

/**
 * @brief Mengisi konten komentar serta nilai upvote/downvote awal.
 * @param comment Pointer komentar tujuan.
 * @param content Teks isi komentar.
 * @param upvotes Jumlah upvote awal.
 * @param downvotes Jumlah downvote awal.
 */
void comment_addContent(Comment *comment, char *content, int upvotes, int downvotes);

/**
 * @brief Menautkan komentar ke parent-nya (post atau komentar lain).
 * @param comment Pointer komentar yang akan ditautkan.
 * @param parent Pointer post atau komentar induk.
 */
void comment_addToParent(Comment *comment, void *parent);

/**
 * @brief Melepas komentar dari parent saat ini tanpa menghapus objek.
 * @param comment Pointer komentar yang ingin dilepas.
 */
void comment_removeFromParent(Comment *comment);

/**
 * @brief Menambahkan atau memperbarui vote pengguna pada komentar.
 * @param comment Pointer komentar yang divote.
 * @param user_id ID pengguna yang memberi vote.
 * @param type Jenis vote (UPVOTE/DOWNVOTE).
 */
void comment_addVote(Comment *comment, int user_id, VoteType type);

/**
 * @brief Menghapus vote pengguna dari komentar dan menyesuaikan statistik.
 * @param comment Pointer komentar target.
 * @param user_id ID pengguna yang akan dicabut votenya.
 */
void comment_removeVote(Comment *comment, int user_id);

#endif