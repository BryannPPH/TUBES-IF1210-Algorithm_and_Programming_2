#ifndef POST_H
#define POST_H

#include "linked_list.h"
#include "time_stamp.h"
#include "subgroddit.h"
#include "voting.h"


#define TITLE_MAX_LENGTH 256
#define CONTENT_MAX_LENGTH 1024
#define POST_MAX_ID 1000

typedef struct Post {
    int id;
    int subgroddit_id;
    int author_id;
    char title[TITLE_MAX_LENGTH];
    char content[CONTENT_MAX_LENGTH];
    TimeStamp created_at;
    int upvotes;
    int downvotes;
    List *comments; // Hanya top level comment
    List *votes;
} Post;

/**
 * @brief Array of pointers ke objek Post.
 * Konsepnya postList[id] -> Post dengan id sesuai indexnya.
 * Kalau ga ada, postList[id] == NULL
 */
extern Post *postList[POST_MAX_ID];


// Konstruktor dan destruktor

/**
 * @brief Membuat objek Post baru dengan identitas dan metadata dasar.
 * @param id ID post unik yang akan dipakai sebagai indeks di postList.
 * @param subgroddit_id ID subgroddit tempat post dibuat.
 * @param author_id ID pengguna penulis post.
 * @param created_at Waktu pembuatan post.
 * @return Pointer ke Post baru, atau NULL jika alokasi gagal.
 */
Post *post_create(int id, int subgroddit_id, int author_id, TimeStamp created_at);

/**
 * @brief Menghapus Post beserta komentar dan vote yang melekat.
 * @param id ID post yang ingin dihapus dari postList.
 */
void post_delete(int id);

// Getter

/**
 * @brief Mengambil pointer Post berdasarkan ID pada array global.
 * @param id ID post yang ingin dicari.
 * @return Pointer ke Post bila ada, atau NULL bila belum dibuat.
 */
Post *post_getById(int id);

/**
 * @brief Menghasilkan list baru berisi semua Post yang ditulis oleh user tertentu.
 * @param user_id ID pengguna target.
 * @return Pointer ke List hasil filter (caller bertanggung jawab menghapusnya).
 */
List *post_filterByUserId(int user_id);

// Komparator

/**
 * @brief Membandingkan dua Post berdasarkan waktu, lebih baru dianggap lebih kecil.
 * @param a Pointer ke Post pertama.
 * @param b Pointer ke Post kedua.
 * @return Nilai negatif jika a lebih baru dari b, positif jika lebih lama, 0 bila sama.
 */
int post_compareNewer(const void *a, const void *b);

/**
 * @brief Membandingkan dua Post berdasarkan skor (upvote - downvote).
 * @param a Pointer ke Post pertama.
 * @param b Pointer ke Post kedua.
 * @return Nilai negatif jika a lebih hot dari b, positif jika sebaliknya, 0 bila sama.
 */
int post_compareHotter(const void *a, const void *b);

/**
 * @brief Membandingkan dua Post berdasarkan ID numeriknya.
 * @param a Pointer ke Post pertama.
 * @param b Pointer ke Post kedua.
 * @return Selisih a->id dan b->id.
 */
int post_compareId(const void *a, const void *b);


// Manipulator

/**
 * @brief Menautkan Post ke daftar post dalam subgroddit terkait.
 * @param post Pointer Post yang sudah terinisialisasi dengan subgroddit_id.
 */
void post_addToSubgroddit(Post *post);

/**
 * @brief Mengisi judul, konten, serta nilai upvote/downvote awal sebuah Post.
 * @param post Pointer Post tujuan.
 * @param title String judul.
 * @param content String konten.
 * @param upvotes Jumlah upvote awal.
 * @param downvotes Jumlah downvote awal.
 */
void post_addContent(Post *post, char *title, char *content, int upvotes, int downvotes);

/**
 * @brief Menambahkan atau memperbarui vote pengguna pada suatu Post.
 * @param post Pointer Post yang divote.
 * @param user_id ID pengguna yang memberi vote.
 * @param type Jenis vote (UPVOTE atau DOWNVOTE).
 */
void post_addVote(Post *post, int user_id, VoteType type);

/**
 * @brief Menghapus vote pengguna dari Post dan menyesuaikan statistik.
 * @param post Pointer Post yang ditargetkan.
 * @param user_id ID pengguna yang ingin dicabut votenya.
 */
void post_removeVote(Post *post, int user_id);

#endif