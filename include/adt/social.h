#ifndef SOCIAL_H
#define SOCIAL_H

#include "boolean.h"
#include "linked_list.h"

# define MAX_ID 1000

typedef struct Social {
    boolean matrix[MAX_ID][MAX_ID];
} Social;

/**
 * @brief Struktur global relasi antar pengguna.
 */
extern Social socialList;

/**
 * @brief Mengecek apakah pengguna x sedang mengikuti pengguna y. [X -> Y]
 * @param x ID pengguna yang diduga mengikuti.
 * @param y ID pengguna yang diduga diikuti.
 * @return true bila x mengikuti y, false bila tidak.
 */
boolean social_following(int x, int y);

/**
 * @brief Mengecek apakah x tercatat sebagai follower dari y. [X <- Y]
 * @param x ID calon follower.
 * @param y ID pengguna yang diikuti.
 * @return true bila x adalah follower y, false bila tidak.
 */
boolean social_follower(int x, int y);

/**
 * @brief Mengecek apakah x dan y saling mengikuti. [X <-> Y]
 * @param x ID pengguna pertama.
 * @param y ID pengguna kedua.
 * @return true bila keduanya follow satu sama lain, false bila tidak.
 */
boolean social_mutual(int x, int y);

/**
 * @brief Menambahkan relasi follow dari x ke y di struktur global. [X -> Y]
 * @param x ID pengguna yang akan mengikuti.
 * @param y ID pengguna yang akan diikuti.
 */
void social_follow(int x, int y);

/**
 * @brief Menandai x sebagai follower y pada struktur tertentu. [X <- Y]
 * @param s Pointer ke struktur Social target.
 * @param x ID follower baru.
 * @param y ID pengguna yang mendapat follower.
 */
void social_addFollower(Social *s, int x, int y);

/**
 * @brief Menghapus relasi follow dari x ke y di struktur global. [X -> Y]
 * @param x ID pengguna yang berhenti mengikuti.
 * @param y ID pengguna yang tidak lagi diikuti.
 */
void social_unfollow(int x, int y);

/**
 * @brief Menghapus y sebagai follower x pada struktur tertentu. [X <- Y]
 * @param s Pointer ke struktur Social target.
 * @param x ID pengguna yang followernya dicabut.
 * @param y ID follower yang dihapus.
 */
void social_removeFollower(Social *s, int x, int y);

/**
 * @brief Mengambil daftar ID pengguna yang diikuti oleh x. [X -> ?]
 * @param x ID pengguna sumber.
 * @return List berisi ID target yang diikuti x (perlu dibebaskan caller).
 */
List *social_getFollowing(int x);

/**
 * @brief Mengambil daftar ID pengguna yang mengikuti x. [X <- ?]
 * @param x ID pengguna sumber.
 * @return List berisi ID follower x (perlu dibebaskan caller).
 */
List *social_getFollowers(int x);

#endif