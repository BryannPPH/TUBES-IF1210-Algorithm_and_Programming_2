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
#include "color.h"
#include "string_utils.h"

User *loggedInUser = NULL;

// HELPER FUNCTIONS

boolean auth_validateUsername(char *username) {
    int len = str_length(username);

    for (int i = 0; i < len; i++) {
        char c = username[i];
        if (!((c >= 'a' && c <= 'z') || (c >= '0' && c <= '9') || c == '_')) {
            printf(RED "Username hanya boleh mengandung karakter alfanumerik huruf kecil atau _\n" RESET);
            return false;
        }
    }
    return true;
}

boolean auth_validatePassword(char *password) {
    int len = str_length(password);

    if (len < 8) {
        printf(RED "Password harus memiliki panjang minimal 8 karakter\n" RESET);
        return false;
    }

    for (int i = 0; i < len; i++) {
        char c = password[i];
        if (c == ' ' || c == '\t' || c == '\n') {
            printf(RED "Password tidak boleh mengandung whitespace\n" RESET);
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
        printf(RED "Tidak bisa menambahkan user baru. Jumlah user telah mencapai batas maksimum.\n" RESET);
        return;
    }
    if(loggedInUser != NULL) {
        printf(YELLOW "Anda sudah login sebagai " BOLD "%s" RESET YELLOW ", silakan logout terlebih dahulu untuk melakukan register.\n" RESET, loggedInUser->username);
        return;
    }

    char username[USERNAME_MAX_LENGTH];
    char password[PASSWORD_MAX_LENGTH];
    char passwordConfirm[PASSWORD_MAX_LENGTH];

    printf(CYAN "═══════════════════════════════════════════════════════════════════════════════════════\n" RESET);
    printf(BOLD "📝 KETENTUAN REGISTER\n" RESET);
    printf(CYAN "═══════════════════════════════════════════════════════════════════════════════════════\n" RESET);
    printf(WHITE "1. Username bersifat unik case-insensitive dengan panjang maksimum %d karakter.\n", USERNAME_MAX_LENGTH - 1);
    printf("2. Username hanya boleh mengandung karakter alfanumerik huruf kecil atau _.\n");
    printf("3. Password bersifat case-sensitive dengan panjang minimum 8 dan maksimum %d karakter.\n", PASSWORD_MAX_LENGTH - 1);
    printf("4. Password tidak boleh mengandung whitespace.\n");
    printf("5. Username dan password tidak boleh mengandung \";\"\n");
    printf("6. Selalu akhiri input dengan \";\"\n" RESET);
    printf(CYAN "═══════════════════════════════════════════════════════════════════════════════════════\n\n" RESET);
    
    printf(CYAN "Masukkan username: " RESET);
    cli_getInput(username, sizeof(username));
    if (!auth_validateUsername(username)) {
        return;
    }
    if (user_getByUsername(userList, (char *)username) != NULL) {
        printf(RED "Username " BOLD "%s" RESET RED " sudah terdaftar, silakan gunakan username lain.\n" RESET, username);
        return;
    }

    printf(CYAN "Masukkan password: " RESET);
    cli_getInput(password, sizeof(password));
    if (!auth_validatePassword(password)) {
        return;
    }

    printf(CYAN "Konfirmasi password: " RESET);
    cli_getInput(passwordConfirm, sizeof(passwordConfirm));
    if (str_compare(password, passwordConfirm) != 0) {
        printf(RED "Password dan konfirmasi password tidak sesuai.\n" RESET);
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
        printf(RED "Gagal mendaftarkan user baru.\n" RESET);
        return;
    } else {
        printf(GREEN "Akun " BOLD "%s" RESET GREEN " berhasil dibuat!\n" RESET, username);
        printf(MAGENTA "Silakan gunakan perintah LOGIN; untuk masuk ke akun Anda.\n" RESET);
        return;
    }
}

void auth_handleLogin() {
    if (loggedInUser != NULL) {
        printf(YELLOW "Anda sudah login sebagai " BOLD "%s" RESET YELLOW ", silakan logout terlebih dahulu.\n" RESET, loggedInUser->username);
        return;
    }

    char username[USERNAME_MAX_LENGTH];
    char password[PASSWORD_MAX_LENGTH];

    printf(CYAN "Masukkan username: " RESET);
    cli_getInput(username, sizeof(username));

    printf(CYAN "Masukkan password: " RESET);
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
    printf(GREEN "Login berhasil! Selamat datang, " BOLD "%s" RESET GREEN "!\n" RESET, user->username);
    return;
}


void auth_handleLogout() {
    if (loggedInUser == NULL) {
        printf(RED "Anda belum login, silakan login terlebih dahulu.\n" RESET);
        return;
    }
    
    printf(GREEN "Logout berhasil, sampai jumpa " BOLD "%s" RESET GREEN "!\n" RESET, loggedInUser->username);
    loggedInUser = NULL;
    return;
}

void auth_handleProfile(char *username) {
    if (loggedInUser == NULL) {
        printf(RED "Anda belum login, silakan login terlebih dahulu.\n" RESET);
        return;
    }

    User *viewedUser = user_getByUsername(userList, username);
    if (viewedUser == NULL) {
        printf(RED "User dengan username " BOLD "%s" RESET RED " tidak ditemukan.\n" RESET, username);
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

    printf(CYAN "══════════════════════════════════════════════════════════\n" RESET);
    printf(BOLD "PROFIL    : " YELLOW "%s\n" RESET, viewedUser->username);
    printf(CYAN "══════════════════════════════════════════════════════════\n" RESET);
    printf(WHITE "ID       : " BOLD "%d\n" RESET, viewedUser->id);
    printf(WHITE "Karma    : " BOLD "%d\n" RESET, viewedUser->karma);
    printf(WHITE "Dibuat   : " BOLD "%s\n" RESET, createdAtStr);
    printf(WHITE "Followers: " BOLD "%d\n" RESET, followers);
    printf(WHITE "Following: " BOLD "%d\n" RESET, following);

    if (!isSelf) {
        if (isFollowing) {
            printf(GREEN "\nAnda mengikuti pengguna ini.\n" RESET);
        } else {
            printf(GREY "\nAnda tidak mengikuti pengguna ini.\n" RESET);
        }
    } else {
        printf(MAGENTA "\nIni adalah profil Anda sendiri.\n" RESET);
    }

    printf(CYAN "\n──────────────────────────────────────────────────────────\n" RESET);
    printf(BOLD "📝 POSTINGAN TERBARU\n" RESET);
    printf(CYAN "──────────────────────────────────────────────────────────\n" RESET);

    if (userPosts->length == 0) {
        printf(GREY "  (Belum ada postingan)\n" RESET);
    } else {
        for (int i = 0; i < userPosts->length && i < 3; i++) {
            Post *p = (Post *)list_getAt(userPosts, i);
            
            char subgrodditName[MAX_NAME_LENGTH];
            str_copy(subgrodditName, subgroddit_getById(p->subgroddit_id)->name, sizeof(subgrodditName));

            char postTimeStr[TIME_STAMP_LENGTH];
            timeStamp_toString(p->created_at, postTimeStr);

            for (int k = 0; subgrodditName[k] != '\0'; k++) {
                if (subgrodditName[k] < 32) { 
                    subgrodditName[k] = '\0';
                    break;
                }
            }
            
            printf(WHITE "  %d. "RESET MAGENTA "[%s]"RESET BOLD "%s\n" RESET, i + 1, subgrodditName, p->title);
            printf(GREY "     ↑ %d | ↓ %d | 📅 %s\n" RESET, p->upvotes, p->downvotes, postTimeStr);
        }
    }

    printf(CYAN "══════════════════════════════════════════════════════════\n" RESET);

    list_delete(userPosts);
    return;
}