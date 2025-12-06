#include "auth_handler.h"

#include <stdio.h>

#include "boolean.h"
#include "linked_list.h"
#include "post.h"
#include "social.h"
#include "subgroddit.h"
#include "time_stamp.h"

#include "cli_parser.h"
#include "security.h"
#include "string_utils.h"

User *loggedInUser = NULL;

// HELPER FUNCTIONS

boolean auth_validateUsername(char *username) {
    int len = str_length(username);

    for (int i = 0; i < len; i++) {
        char c = username[i];
        if (!((c >= 'a' && c <= 'z') || (c >= '0' && c <= '9') || c == '_')) {
            printf("Username hanya boleh mengandung karakter alfanumerik huruf kecil atau _\n");
            return false;
        }
    }
    return true;
}

boolean auth_validatePassword(char *password) {
    int len = str_length(password);

    if (len < 8) {
        printf("Password harus memiliki panjang minimal 8 karakter\n");
        return false;
    }

    for (int i = 0; i < len; i++) {
        char c = password[i];
        if (c == ' ' || c == '\t' || c == '\n') {
            printf("Password tidak boleh mengandung whitespace\n");
            return false;
        }
    }
    return true;
}

// MAIN FUNCTIONS

void auth_handleRegister() {
    int id = 1;
    while (user_getById(userList, id) != NULL && id < MAX_USER_ID) id++;
    if (id == MAX_USER_ID) {
        printf("Tidak bisa menambahkan user baru. Jumlah user telah mencapai batas maksimum.\n");
        return;
    }

    char username[USERNAME_MAX_LENGTH];
    char password[PASSWORD_MAX_LENGTH];
    char passwordConfirm[PASSWORD_MAX_LENGTH];


    printf("Ketentuan REGISTER:\n");
    printf("1. Username bersifat unik case-insensitive dengan panjang maksimum %d karakter.\n", USERNAME_MAX_LENGTH - 1);
    printf("2. Username hanya boleh mengandung karakter alfanumerik huruf kecil atau _.\n");
    printf("3. Password bersifat case-sensitive dengan panjang minimum 8 dan maksimum %d karakter.\n", PASSWORD_MAX_LENGTH - 1);
    printf("4. Password tidak boleh mengandung whitespace.\n");
    printf("5. Username dan password tidak boleh mengandung \";\"\n");
    printf("6. Selalu akhiri input dengan \";\"\n\n");
    
    printf("Masukkan username: ");
    cli_getInput(username, sizeof(username));
    if (!auth_validateUsername(username)) {
        return;
    }
    if (user_getByUsername(userList, (char *)username) != NULL) {
        printf("Username %s sudah terdaftar, silakan gunakan username lain.\n", username);
        return;
    }

    printf("Masukkan password: ");
    cli_getInput(password, sizeof(password));
    if (!auth_validatePassword(password)) {
        return;
    }

    printf("Konfirmasi password: ");
    cli_getInput(passwordConfirm, sizeof(passwordConfirm));
    if (str_compare(password, passwordConfirm) != 0) {
        printf("Password dan konfirmasi password tidak sesuai.\n");
        return;
    }
    char finalPassword[MAX_HASH_LENGTH];
    
    if (hashingEnabled) {
        security_hashPassword(password, finalPassword);
        printf("Password akan disimpan dengan aman (hashed).\n");
    } else {
        str_copy(finalPassword, password, PASSWORD_MAX_LENGTH);
    }

    User *newUser = user_create(userList, id, username, finalPassword, timeStamp_now(), 0);
    if (newUser == NULL) {
        printf("Gagal mendaftarkan user baru.\n");
        return;
    } else {
        printf("Akun %s berhasil dibuat! Silakan gunakan perintah LOGIN; untuk masuk ke akun Anda.\n", username);
        return;
    }
}

void auth_handleLogin() {
    if (loggedInUser != NULL) {
        printf("Anda sudah login sebagai %s, silakan logout terlebih dahulu.\n", loggedInUser->username);
        return;
    }

    char username[USERNAME_MAX_LENGTH];
    char password[PASSWORD_MAX_LENGTH];

    printf("Masukkan username: ");
    cli_getInput(username, sizeof(username));

    printf("Masukkan password: ");
    cli_getInput(password, sizeof(password));

    User *user = user_getByUsername(userList, username);
    if (user == NULL ) {
        printf("Username atau password salah. Silakan coba lagi.\n");
        return;
    }
    if (!security_verifyPassword(password, user->password)) {
        printf("Username atau password salah. Silakan coba lagi.\n");
        return;
    }

    loggedInUser = user;
    printf("Login berhasil! Selamat datang, %s.\n", user->username);
    return;
}


void auth_handleLogout() {
    if (loggedInUser == NULL) {
        printf("Anda belum login, silakan login terlebih dahulu.\n");
        return;
    }
    
    printf("Logout berhasil, sampai jumpa %s!\n", loggedInUser->username);
    loggedInUser = NULL;
    return;
}

void auth_handleProfile(char *username) {
    if (loggedInUser == NULL) {
        printf("Anda belum login, silakan login terlebih dahulu.\n");
        return;
    }

    User *viewedUser = user_getByUsername(userList, username);
    if (viewedUser == NULL) {
        printf("User dengan username %s tidak ditemukan.\n", username);
        return;
    }

    char createdAtStr[TIME_STAMP_LENGTH];
    timeStamp_toString(viewedUser->created_at, createdAtStr);

    List *userPosts = post_filterByUserId(viewedUser->id);
    list_sort(userPosts, post_compareNewer, true);

    int followers = social_getFollowers(viewedUser->id)->length;
    int following = social_getFollowing(viewedUser->id)->length;

    boolean isSelf = (str_compare(loggedInUser->username, viewedUser->username) == 0);
    boolean isFollowing = social_following(loggedInUser->id, viewedUser->id);

    printf("=== Profil %s ===\n", viewedUser->username);
    printf("ID: %d\n", viewedUser->id);
    printf("Karma: %d\n", viewedUser->karma);
    printf("Created At: %s\n", createdAtStr);
    printf("Followers: %d\n", followers);
    printf("Following: %d\n", following);

    if (!isSelf) {
        if (isFollowing) {
            printf("\nAnda mengikuti pengguna ini.\n");
        } else {
            printf("\nAnda tidak mengikuti pengguna ini.\n");
        }
    } else {
        printf("\nIni adalah profil Anda sendiri.\n");
    }

    printf("\nPostingan Terbaru:\n");
    for (int i = 0; i < userPosts->length && i < 3; i++) {
        Post *p = (Post *)list_getAt(userPosts, i);
        
        char subgrodditName[MAX_NAME_LENGTH];
        str_copy(subgrodditName, subgroddit_getById(p->subgroddit_id)->name, sizeof(subgrodditName));

        char postTimeStr[TIME_STAMP_LENGTH];
        timeStamp_toString(p->created_at, postTimeStr);

        printf("%d. [%s] %s\nUpvotes: %d | Downvotes: %d | Created At: %s\n", 
               i + 1, subgrodditName, p->title, p->upvotes, p->downvotes, postTimeStr);
    }

    list_delete(userPosts);
    return;
}