#ifndef USER_H
#define USER_H

#include "time_stamp.h"
#include "linked_list.h"

#define USERNAME_MAX_LENGTH 256
#define PASSWORD_MAX_LENGTH 256
#define TIME_STAMP_LENGTH 20
#define MAX_USER_ID 1000

typedef struct User {
    int id;
    char username[USERNAME_MAX_LENGTH]; 
    char password[PASSWORD_MAX_LENGTH];
    TimeStamp created_at;
    int karma;
} User;

/**
 * @brief Array of pointers ke objek User.
 * Konsepnya userList[id] -> User dengan id sesuai indexnya.
 * 
 * Kalau ga ada, userList[id] == NULL
 */
extern User *userList[MAX_USER_ID];

/**
 * @brief Membuat user baru dan menaruhnya pada slot id tertentu.
 * @param userList Array global user.
 * @param id ID yang akan dipakai.
 * @param username Username unik.
 * @param password Password tersimpan.
 * @param created_at Timestamp pembuatan.
 * @param karma Nilai karma awal.
 * @return Pointer ke User baru atau NULL jika gagal.
 */
User *user_create(User **userList, int id, char *username, char *password, TimeStamp created_at, int karma);

/**
 * @brief Mengecek apakah username masih tersedia (case-insensitive).
 * @param userList Array global user.
 * @param username Kandidat username.
 * @return true jika belum dipakai.
 */
boolean user_usernameAvailable(User **userList, char *username);

/**
 * @brief Mengambil user berdasarkan username.
 * @param userList Array global user.
 * @param username Username yang dicari.
 * @return Pointer ke User atau NULL.
 */
User *user_getByUsername(User **userList, char *username);

/**
 * @brief Mengambil user berdasarkan ID.
 * @param userList Array global user.
 * @param id ID target.
 * @return Pointer ke User atau NULL.
 */
User *user_getById(User **userList, int id);

/**
 * @brief Menghapus user dari memori dan membersihkan slot di userList.
 * @param user_id ID user yang ingin dihapus.
 */
void user_delete(int user_id);

#endif