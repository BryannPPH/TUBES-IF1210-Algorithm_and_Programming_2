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
    
    search_destroy();
}   

void loadCSV_auto(const char *filepath, void (*parser)(const char *)) {
    if (!encryptionEnabled) {
        parser(filepath);
        return;
    }

    char *tempPath = security_loadCSV_Decrypted(filepath);
    if (tempPath == NULL) return;

    parser(tempPath);
}

void load(const char *folderName) {
    security_loadConfig(folderName);

    isParsingData = true;
    
    char pathUser[256];
    snprintf(pathUser, sizeof(pathUser), "%s/user.csv", folderName);
    loadCSV_auto(pathUser, parseUserCSV);

    char pathSubgroddit[256];
    snprintf(pathSubgroddit, sizeof(pathSubgroddit), "%s/subgroddit.csv", folderName);
    loadCSV_auto(pathSubgroddit, parseSubgrodditCSV);

    char pathPost[256];
    snprintf(pathPost, sizeof(pathPost), "%s/post.csv", folderName);
    loadCSV_auto(pathPost, parsePostCSV);

    char pathComment[256];
    snprintf(pathComment, sizeof(pathComment), "%s/comment.csv", folderName);
    loadCSV_auto(pathComment, parseCommentCSV);

    char pathVoting[256];
    snprintf(pathVoting, sizeof(pathVoting), "%s/voting.csv", folderName);
    loadCSV_auto(pathVoting, parseVotingCSV);

    char pathSocial[256];
    snprintf(pathSocial, sizeof(pathSocial), "%s/social.csv", folderName);
    loadCSV_auto(pathSocial, parseSocialCSV);

    isParsingData = false;
    if (hashingEnabled) {
        security_hashAllPlainPasswords();
    }

    security_cleanupTempDec();
}