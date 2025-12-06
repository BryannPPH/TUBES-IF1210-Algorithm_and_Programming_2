#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <sys/types.h>

#include "load.h"
#include "auth_handler.h"
#include "color.h"
#include "cli_parser.h"
#include "csv_parser.h"
#include "save.h"
#include "security.h"


#include "user.h"
#include "social.h"
#include "voting.h"
#include "post.h"
#include "subgroddit.h"

#include "string_utils.h"
#include "search_handler.h"

void loadHandler() {
    if (loggedInUser != NULL) {
        printf(RED "Anda harus logout terlebih dahulu sebelum load data baru.\n" RESET);
        return;
    }

    printf("Sebelum load data baru, apakah anda ingin menyimpan data ini terlebih dahulu? (y/n): ");
    char choice[10];
    cli_getInput(choice, sizeof(choice));
    while(str_compare(choice, "y") != 0 && str_compare(choice, "n") != 0) {
        printf("Pilihan tidak valid. Silakan masukkan 'y' atau 'n': ");
        cli_getInput(choice, sizeof(choice));
    }

    if (str_compare(choice, "y") == 0) {
        saveDataHandler();
    }

    char folderName[256];
    printf("Masukkan nama folder yang ingin di load: ");
    cli_getInput(folderName, sizeof(folderName));

    char path[300];
    snprintf(path, sizeof(path), "data/%s", folderName);

    struct stat st = {0};
    if( stat(path, &st ) == -1 ) {
        printf(RED "\nFolder %s tidak ditemukan!\n\n" RESET, folderName);
        return;
    }

    printf("\nMemuat data dari %s...\n", folderName);
    printf("Mohon tunggu...\n1...\n2...\n3...\n");

    clearAllData();
    
    // Initialize search engine
    search_init();

    load(path);

    printf(GREEN "\nData berhasil dimuat dari %s!\n\n" RESET, folderName);
}

void clearAllData(){
    for (int i = 0; i < POST_MAX_ID; i++) {
        if (postList[i] != NULL) {
            post_delete(i);
        }
    }

    for (int i = 0; i < MAX_SUB_ID; i++) {
        if (subgrodditList[i] != NULL) {
            subgroddit_delete(i);
        }
    }

    for (int i = 0; i < MAX_USER_ID; i++) {
        if (userList[i] != NULL) {
            user_delete(i);
        }
    }

    for (int i = 0; i < MAX_ID; i++) {
        for (int j = 0; j < MAX_ID; j++) {
            socialList.matrix[i][j] = false;
        }
    }

    // Clear search engine
    search_destroy();
}   