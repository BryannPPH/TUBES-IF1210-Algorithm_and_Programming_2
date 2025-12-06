#include "user_interface.h"

#include <stdio.h>
#include <sys/ioctl.h>
#include <unistd.h>

#include "user.h"
#include "auth_handler.h"
#include "social.h"

#ifdef _WIN32
    #include <windows.h>
#endif

void ui_printTitle() {
    if (ui_getWindowWidth() < 25) {
        printf("═════ GRODDIT ═════\n");
        return;
    } else

    if (ui_getWindowWidth() < 50) {
        printf("══════ WELCOME TO GRODDIT ═════\n");
        return;
    }

    printf(YELLOW);
    printf(BOLD);

    printf(" ██████╗ ██████╗  ██████╗ ██████╗ ██████╗ ██╗████████╗\n");
    printf("██╔════╝ ██╔══██╗██╔═══██╗██╔══██╗██╔══██╗██║╚══██╔══╝\n");
    printf("██║  ███╗██████╔╝██║   ██║██║  ██║██║  ██║██║   ██║   \n");
    printf("██║   ██║██╔══██╗██║   ██║██║  ██║██║  ██║██║   ██║   \n");
    printf("╚██████╔╝██║  ██║╚██████╔╝██████╔╝██████╔╝██║   ██║   \n");
    printf(" ╚═════╝ ╚═╝  ╚═╝ ╚═════╝ ╚═════╝ ╚═════╝ ╚═╝   ╚═╝   \n");
    printf("                                                      \n");

    printf(RESET);
}


void ui_commandHelper() {
    printf(CYAN BOLD "PANDUAN PERINTAH GRODDIT\n" RESET);

    printf(YELLOW "AUTHENTICATION\n" RESET);
    printf(BOLD"  REGISTER\n"RESET);
    printf(GREY"    Buat akun baru. Wajib sebelum LOGIN.\n"RESET);
    printf(BOLD"  LOGIN\n"RESET);
    printf(GREY"    Masuk ke akun yang sudah terdaftar.\n"RESET);
    printf(BOLD"  LOGOUT\n"RESET);
    printf(GREY"    Keluar dari akun yang sedang LOGIN.\n"RESET);
    printf(BOLD"  PROFILE <username>\n"RESET);
    printf(GREY"    Lihat profil user (harus sudah LOGIN).\n\n"RESET);

    printf(GREY "Catatan: Untuk menggunakan fitur POST, COMMENT, VOTE,\n");
    printf("FOLLOW, FEED, SUBGRODDIT, dan RECOMMENDATION kamu harus\n");
    printf("sudah REGISTER lalu LOGIN terlebih dahulu.\n\n" RESET);

    printf(YELLOW "SUBGRODDIT\n" RESET);
    printf(BOLD"  CREATE_SUBGRODDIT <name>\n"RESET);
    printf(GREY"    Membuat Subgroddit baru (HARUS LOGIN).\n"RESET);
    printf(BOLD"  VIEW_SUBGRODDIT <name> <mode> <order>\n"RESET);
    printf(GREY"    Lihat daftar post di Subgroddit (HARUS LOGIN).\n");
    printf("    mode  : HOT / NEW\n");
    printf("    order : INCR / DECR\n\n"RESET);

    printf(YELLOW "POST\n" RESET);
    printf(BOLD"  POST\n" RESET);
    printf(GREY"    Membuat post baru (HARUS LOGIN).\n"RESET);
    printf(BOLD"  VIEW_POST <post_id>\n" RESET);
    printf(GREY"    Melihat detail post dan komentarnya (HARUS LOGIN).\n"RESET);
    printf(BOLD"  DELETE_POST <post_id>\n"RESET);
    printf(GREY"    Menghapus post milik sendiri (HARUS LOGIN).\n\n");

    printf(YELLOW "COMMENT & REPLY\n" RESET);
    printf(BOLD"  COMMENT <post_id> <parent_comment_id>\n"RESET);
    printf(GREY"    Menambahkan komentar / balasan pada post(HARUS LOGIN)\n"RESET);
    printf(BOLD"  DELETE_COMMENT <post_id> <comment_id>\n"RESET);
    printf(GREY"    Menghapus komentar milik sendiri (HARUS LOGIN).\n\n"RESET);

    printf(YELLOW "VOTE\n" RESET);
    printf(BOLD"  UPVOTE_POST <post_id>\n");
    printf("  DOWNVOTE_POST <post_id>\n");
    printf("  UNDO_VOTE_POST <post_id>\n");
    printf("  UPVOTE_COMMENT <post_id> <comment_id>\n");
    printf("  DOWNVOTE_COMMENT <post_id> <comment_id>\n");
    printf("  UNDO_VOTE_COMMENT <post_id> <comment_id>\n"RESET);
    printf(GREY"    Memberi / membatalkan vote pada post/komentar (HARUS LOGIN)\n"RESET);

    printf(YELLOW "SOCIAL\n" RESET);
    printf(BOLD"  FOLLOW <username>\n"RESET);
    printf(GREY"    Mengikuti user lain (HARUS LOGIN, tidak bisa follow diri sendiri).\n"RESET);
    printf(BOLD"  UNFOLLOW <username>\n"RESET);
    printf(GREY"    Berhenti mengikuti user lain (HARUS LOGIN, tidak bisa unfollow orang yang belum difollow).\n"RESET);
    printf(BOLD"  FOLLOWERS <username>\n"RESET);
    printf(GREY"    Lihat siapa saja yang mengikuti <username> (HARUS LOGIN, tidak harus follow terlebih dahulu).\n"RESET);
    printf(BOLD"  FOLLOWING <username>\n"RESET);
    printf(GREY"    Lihat siapa saja yang diikuti <username> (HARUS LOGIN, tidak harus follow terlebih dahulu).\n\n"RESET);

    printf(YELLOW "FEED\n" RESET);
    printf(BOLD"  SHOW_FEED <LATEST/NEWEST> [LIMIT]\n"RESET);
    printf(GREY"    Menampilkan feed dari user yang kamu follow (HARUS LOGIN).\n\n"RESET);

    printf(YELLOW "SEARCH\n" RESET);
    printf(BOLD"  SEARCH_USER <prefix username>\n");
    printf("  SEARCH_POST <prefix judul post>\n");
    printf("  SEARCH_SUBGRODDIT <prefix subgroddit>\n"RESET);
    printf(GREY"    Mencari user/post/subgroddit berdasarkan prefix (HARUS LOGIN).\n\n"RESET);

    printf(YELLOW "RECOMMENDATION\n" RESET);
    printf(BOLD"  FRIEND_RECOMMENDATION\n"RESET);
    printf(GREY"    Rekomendasi teman berdasarkan mutual connection (HARUS LOGIN).\n\n"RESET);

    printf(YELLOW "DATA & SISTEM\n" RESET);
    printf(BOLD"  SAVE\n"RESET);
    printf(GREY"    Menyimpan seluruh data ke folder di dalam 'data/'.\n"RESET);
    printf(BOLD"  LOAD\n"RESET);
    printf(GREY"    Memuat data dari folder di 'data/'. Hanya bisa jika\n");
    printf("    TIDAK sedang LOGIN (pastikan LOGOUT dulu).\n"RESET);
    printf(BOLD"  q / QUIT\n"RESET);
    printf(GREY"    Keluar dari aplikasi.\n");
    printf("\n"RESET);
    printf(RED"Setiap input harus diakhir dengan tanda ';'\n"RESET);
}


int ui_getWindowWidth() {
    #ifdef _WIN32
        CONSOLE_SCREEN_BUFFER_INFO csbi;
        int columns;

        GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &csbi);
        columns = csbi.srWindow.Right - csbi.srWindow.Left + 1;

        return columns;
    #else
        struct winsize w;
        ioctl(STDOUT_FILENO, TIOCGWINSZ, &w);
        return w.ws_col;
    #endif
}

void ui_printSeparatorFull() {
    int width = ui_getWindowWidth();
    for (int i = 0; i < width; i++) {
        printf("═");
    }
    printf("\n");
}

void ui_printSeparatorHalf() {
    int width = ui_getWindowWidth() / 2;
    for (int i = 0; i < width; i++) {
        printf("═");
    }
    printf("\n");
}

void ui_printSeparator(int width) {
    for (int i = 0; i < width; i++) {
        printf("═");
    }
    printf("\n");
}

void ui_printUserInfo() {
    if (loggedInUser == NULL) {
        return;
    }

    int following = 0;
    int followers = 0;
    for (int i = 0; i < MAX_ID; i++) {
        if (socialList.matrix[loggedInUser->id][i]) {
            following++;
        }
        if (socialList.matrix[i][loggedInUser->id]) {
            followers++;
        }
    }

    int boxWidth = 50;
    int innerWidth = boxWidth - 4; 


    printf(BOLD CYAN "╔");
    for (int i = 0; i < boxWidth; i++) printf("═");
    printf("╗\n");

    char usernameLine[USERNAME_MAX_LENGTH + 20];
    snprintf(usernameLine, sizeof(usernameLine), "Username  : %s", loggedInUser->username);
    int usernameLen = 0;
    while (usernameLine[usernameLen] != '\0') usernameLen++;
    int usernamePad = innerWidth - usernameLen;
    printf("║  %s", usernameLine);
    for (int i = 0; i < usernamePad; i++) printf(" ");
    printf("  ║\n");

    char karmaLine[64];
    snprintf(karmaLine, sizeof(karmaLine), "Karma     : %d", loggedInUser->karma);
    int karmaLen = 0;
    while (karmaLine[karmaLen] != '\0') karmaLen++;
    int karmaPad = innerWidth - karmaLen;
    printf("║  %s", karmaLine);
    for (int i = 0; i < karmaPad; i++) printf(" ");
    printf("  ║\n");

    char socialLine[64];
    snprintf(socialLine, sizeof(socialLine), "Following : %d | Followers: %d", following, followers);
    int socialLen = 0;
    while (socialLine[socialLen] != '\0') socialLen++;
    int socialPad = innerWidth - socialLen;
    printf("║  %s", socialLine);
    for (int i = 0; i < socialPad; i++) printf(" ");
    printf("  ║\n");

    printf("╚");
    for (int i = 0; i < boxWidth; i++) printf("═");
    printf("╝\n" RESET);
}