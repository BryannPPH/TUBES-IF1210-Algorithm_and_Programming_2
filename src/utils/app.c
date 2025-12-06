#include "app.h"

#include <stdio.h>

#include "mesin_kata.h"
#include "subgroddit.h"
#include "post.h"

#include "auth_handler.h"
#include "comment_handler.h"
#include "post_handler.h"
#include "social_handler.h"
#include "subgroddit_handler.h"
#include "vote_handler.h"
#include "feed_handler.h"
#include "search_handler.h"
#include "recommendation_handler.h"
#include "security.h"

#include "cli_parser.h"
#include "csv_parser.h"
#include "save.h"
#include "string_utils.h"
#include "user_interface.h"
#include "load.h"

boolean run = true;

void app_handleCommand(char *args, int argsCount) {
    char mainCommand[MAX_INPUT];
    cli_getKata(args, 0, mainCommand);

    if (str_compare(mainCommand, "q") == 0 || str_compare(mainCommand, "QUIT") == 0){
        printf(YELLOW "Terima kasih telah menggunakan Groddit! Sampai jumpa lagi!\n" RESET);
        run = false;
    }
    // AUTHENTICATION COMMANDS
    // --------------------------------------------------

    else if ((str_compare(mainCommand, "LOGIN") == 0)) {
        if (argsCount > 1) {
            printf(RED "Perintah '%s' tidak dikenali.\n" RESET, args);
            printf("Apakah maksudmu '%sLOGIN%s'?\n", YELLOW, RESET);
            return;
        }
        auth_handleLogin();
    }

    else if ((str_compare(mainCommand, "LOGOUT") == 0)) {
        if (argsCount > 1) {
            printf(RED "Perintah '%s' tidak dikenali.\n" RESET, args);
            printf("Apakah maksudmu '%sLOGOUT%s'?\n", YELLOW, RESET);
            return;
        }
        auth_handleLogout();
    }

    else if ((str_compare(mainCommand, "REGISTER") == 0)) {
        if (argsCount > 1) {
            printf(RED "Perintah '%s' tidak dikenali.\n" RESET, args);
            printf("Apakah maksudmu '%sREGISTER%s'?\n", YELLOW, RESET);
            return;
        }
        auth_handleRegister();
    }

    else if ((str_compare(mainCommand, "PROFILE") == 0)) {
        if (argsCount != 2) {
            if (argsCount == 1) {
                printf(RED "Perintah '%s' tidak dikenali.\n" RESET, args);
                printf("Apakah maksudmu '%sPROFILE <username>%s'?\n", YELLOW, RESET);
            }
            
            else {
                printf(RED "Perintah '%s' tidak dikenali.\n" RESET, args);
                char tempUsername[USERNAME_MAX_LENGTH];
                cli_getKata(args, 1, tempUsername);

                printf("Apakah maksudmu '%sPROFILE %s%s'?\n", YELLOW, tempUsername, RESET);
            }
            return;
        }
        char username[USERNAME_MAX_LENGTH];
        cli_getKata(args, 1, username);

        auth_handleProfile(username);
    }

    // POST COMMANDS
    // --------------------------------------------------


    else if (str_compare(mainCommand, "POST") == 0) {
        if (argsCount > 1) {
            printf(RED "Perintah '%s' tidak dikenali.\n" RESET, args);
            printf("Apakah maksudmu '%sPOST%s'?\n", YELLOW, RESET);
            return;
        }
        post_handleCreate();
    }

    else if (str_compare(mainCommand, "VIEW_POST") == 0) {
        if (argsCount != 2) {
            if (argsCount == 1) {
                printf(RED "Perintah '%s' tidak dikenali.\n" RESET, args);
                printf("Apakah maksudmu '%sVIEW_POST <post_id>%s'?\n", YELLOW, RESET);
            }
            
            else {
                printf(RED "Perintah '%s' tidak dikenali.\n" RESET, args);
                char tempUsername[USERNAME_MAX_LENGTH];
                cli_getKata(args, 1, tempUsername);

                printf("Apakah maksudmu '%sVIEW_POST %s%s'?\n", YELLOW, tempUsername, RESET);
            }
            return;
        }
        char postId[8];
        cli_getKata(args, 1, postId);
        post_handleView(postId);
    }

    else if (str_compare(mainCommand, "DELETE_POST") == 0) {
        if (argsCount != 2) {
            if (argsCount == 1) {
                printf(RED "Perintah '%s' tidak dikenali.\n" RESET, args);
                printf("Apakah maksudmu '%sDELETE_POST <post_id>%s'?\n", YELLOW, RESET);
            }
            
            else {
                printf(RED "Perintah '%s' tidak dikenali.\n" RESET, args);
                char tempUsername[USERNAME_MAX_LENGTH];
                cli_getKata(args, 1, tempUsername);

                printf("Apakah maksudmu '%sDELETE_POST %s%s'?\n", YELLOW, tempUsername, RESET);
            }
            return;
        }
        char idToken[20];
        cli_getKata(args, 1, idToken);
        post_handleDelete(idToken);
    } 
    
    // SUBGRODDIT COMMANDS
    // --------------------------------------------------

    else if (str_compare(mainCommand, "CREATE_SUBGRODDIT") == 0) {
        if (argsCount != 2) {
            if (argsCount == 1) {
                printf(RED "Perintah '%s' tidak dikenali.\n" RESET, args);
                printf("Apakah maksudmu '%sCREATE_SUBGRODDIT <name>%s'?\n", YELLOW, RESET);
            }
            
            else {
                printf(RED "Perintah '%s' tidak dikenali.\n" RESET, args);
                char tempUsername[USERNAME_MAX_LENGTH];
                cli_getKata(args, 1, tempUsername);

                printf("Apakah maksudmu '%sCREATE_SUBGRODDIT %s%s'?\n", YELLOW, tempUsername, RESET);
            }
            return;
        }
        char name[MAX_NAME_LENGTH];
        cli_getKata(args, 1, name);
        subgroddit_handleCreate(name);
    }

    else if (str_compare(mainCommand, "VIEW_SUBGRODDIT") == 0) {
        if (argsCount != 4) {
            if (argsCount == 1) {
                printf(RED "Perintah '%s' tidak dikenali.\n" RESET, args);
                printf("Apakah maksudmu '%sVIEW_SUBGRODDIT <name> <mode> <order>%s'?\n", YELLOW, RESET);
            }
            
            else if (argsCount == 2) {
                printf(RED "Perintah '%s' tidak dikenali.\n" RESET, args);
                char tempUsername[USERNAME_MAX_LENGTH];
                cli_getKata(args, 1, tempUsername);

                printf("Apakah maksudmu '%sVIEW_SUBGRODDIT %s <mode> <order>%s'?\n", YELLOW, tempUsername, RESET);
            }

            else if (argsCount == 3) {
                printf(RED "Perintah '%s' tidak dikenali.\n" RESET, args);
                char tempUsername[USERNAME_MAX_LENGTH];
                char tempMode[10];
                cli_getKata(args, 1, tempUsername);
                cli_getKata(args, 2, tempMode);

                printf("Apakah maksudmu '%sVIEW_SUBGRODDIT %s %s <order>%s'?\n", YELLOW, tempUsername, tempMode, RESET);
            }

            else {
                printf(RED "Perintah '%s' tidak dikenali.\n" RESET, args);
                char tempUsername[USERNAME_MAX_LENGTH];
                cli_getKata(args, 1, tempUsername);

                printf("Apakah maksudmu '%sVIEW_SUBGRODDIT %s%s'?\n", YELLOW, tempUsername, RESET);
            }
            return;
        }
        char name[MAX_NAME_LENGTH];
        cli_getKata(args, 1, name);
        char mode[10];
        cli_getKata(args, 2, mode);
        char order[10];
        cli_getKata(args, 3, order);
        subgroddit_handleView(name, mode, order);
    }

    // COMMENT AND REPLY COMMANDS
    // --------------------------------------------------

    else if ((str_compare(mainCommand, "COMMENT") == 0)){
        if (argsCount != 3) {
            if (argsCount == 1) {
                printf(RED "Perintah '%s' tidak dikenali.\n" RESET, args);
                printf("Apakah maksudmu '%sCOMMENT <post_id> <parent_comment_id>%s'?\n", YELLOW, RESET);
            }
            
            else if (argsCount == 2) {
                printf(RED "Perintah '%s' tidak dikenali.\n" RESET, args);
                char tempUsername[USERNAME_MAX_LENGTH];
                cli_getKata(args, 1, tempUsername);

                printf("Apakah maksudmu '%sCOMMENT %s <parent_comment_id>%s'?\n", YELLOW, tempUsername, RESET);
            }

            else {
                printf(RED "Perintah '%s' tidak dikenali.\n" RESET, args);
                char tempUsername[USERNAME_MAX_LENGTH];
                cli_getKata(args, 1, tempUsername);

                printf("Apakah maksudmu '%sCOMMENT %s%s'?\n", YELLOW, tempUsername, RESET);
            }
            return;
        }
        char postID[10];
        char parentCommentID[10];
        cli_getKata(args, 1, postID);
        cli_getKata(args, 2, parentCommentID);
        comment_handleCreate(postID, parentCommentID);
    }

    else if ((str_compare(mainCommand, "DELETE_COMMENT") == 0)){
        if (argsCount != 3) {
            if (argsCount == 1) {
                printf(RED "Perintah '%s' tidak dikenali.\n" RESET, args);
                printf("Apakah maksudmu '%sDELETE_COMMENT <post_id> <comment_id>%s'?\n", YELLOW, RESET);
            }
            
            else if (argsCount == 2) {
                printf(RED "Perintah '%s' tidak dikenali.\n" RESET, args);
                char tempUsername[USERNAME_MAX_LENGTH];
                cli_getKata(args, 1, tempUsername);

                printf("Apakah maksudmu '%sDELETE_COMMENT %s <comment_id>%s'?\n", YELLOW, tempUsername, RESET);
            }

            else {
                printf(RED "Perintah '%s' tidak dikenali.\n" RESET, args);
                char tempUsername[USERNAME_MAX_LENGTH];
                cli_getKata(args, 1, tempUsername);

                printf("Apakah maksudmu '%sDELETE_COMMENT %s%s'?\n", YELLOW, tempUsername, RESET);
            }
            return;
        }
        char postID[10];
        char commentID[10];
        cli_getKata(args, 1, postID);
        cli_getKata(args, 2, commentID);
        comment_handleDelete(postID, commentID);
    }

    // VOTING COMMANDS
    // --------------------------------------------------

    else if (str_compare(mainCommand, "UPVOTE_POST") == 0) {
        if (argsCount != 2) {
            if (argsCount == 1) {
                printf(RED "Perintah '%s' tidak dikenali.\n" RESET, args);
                printf("Apakah maksudmu '%sUPVOTE_POST <post_id>%s'?\n", YELLOW, RESET);
            }
            
            else {
                printf(RED "Perintah '%s' tidak dikenali.\n" RESET, args);
                char tempUsername[USERNAME_MAX_LENGTH];
                cli_getKata(args, 1, tempUsername);

                printf("Apakah maksudmu '%sUPVOTE_POST %s%s'?\n", YELLOW, tempUsername, RESET);
            }
            return;
        }

        char postIdStr[10];
        cli_getKata(args, 1, postIdStr);

        vote_handleVotePost(postIdStr, UPVOTE);
    }

    else if (str_compare(mainCommand, "DOWNVOTE_POST") == 0) {
        if (argsCount != 2) {
            if (argsCount == 1) {
                printf(RED "Perintah '%s' tidak dikenali.\n" RESET, args);
                printf("Apakah maksudmu '%sDOWNVOTE_POST <post_id>%s'?\n", YELLOW, RESET);
            }
            
            else {
                printf(RED "Perintah '%s' tidak dikenali.\n" RESET, args);
                char tempUsername[USERNAME_MAX_LENGTH];
                cli_getKata(args, 1, tempUsername);

                printf("Apakah maksudmu '%sDOWNVOTE_POST %s%s'?\n", YELLOW, tempUsername, RESET);
            }
            return;
        }

        char postIdStr[10];
        cli_getKata(args, 1, postIdStr);

        vote_handleVotePost(postIdStr, DOWNVOTE);
    }

    else if (str_compare(mainCommand, "UNDO_VOTE_POST") == 0) {
        if (argsCount != 2) {
            if (argsCount == 1) {
                printf(RED "Perintah '%s' tidak dikenali.\n" RESET, args);
                printf("Apakah maksudmu '%sUNDO_VOTE_POST <post_id>%s'?\n", YELLOW, RESET);
            }
            
            else {
                printf(RED "Perintah '%s' tidak dikenali.\n" RESET, args);
                char tempUsername[USERNAME_MAX_LENGTH];
                cli_getKata(args, 1, tempUsername);

                printf("Apakah maksudmu '%sUNDO_VOTE_POST %s%s'?\n", YELLOW, tempUsername, RESET);
            }
            return;
        }

        char postIdStr[10];
        cli_getKata(args, 1, postIdStr);

        vote_handleUndoVotePost(postIdStr);
    }

    else if (str_compare(mainCommand, "UPVOTE_COMMENT") == 0) {
        char postIdStr[10];
        char commentIdStr[10];
        cli_getKata(args, 1, postIdStr);
        cli_getKata(args, 2, commentIdStr);

        vote_handleVoteComment(postIdStr, commentIdStr, UPVOTE);
    }

    else if (str_compare(mainCommand, "DOWNVOTE_COMMENT") == 0) {
        if (argsCount != 3) {
            if (argsCount == 1) {
                printf(RED "Perintah '%s' tidak dikenali.\n" RESET, args);
                printf("Apakah maksudmu '%sDOWNVOTE_COMMENT <post_id> <comment_id>%s'?\n", YELLOW, RESET);
            }
            
            else if (argsCount == 2) {
                printf(RED "Perintah '%s' tidak dikenali.\n" RESET, args);
                char tempUsername[USERNAME_MAX_LENGTH];
                cli_getKata(args, 1, tempUsername);

                printf("Apakah maksudmu '%sDOWNVOTE_COMMENT %s <comment_id>%s'?\n", YELLOW, tempUsername, RESET);
            }

            else {
                printf(RED "Perintah '%s' tidak dikenali.\n" RESET, args);
                char tempUsername[USERNAME_MAX_LENGTH];
                cli_getKata(args, 1, tempUsername);

                printf("Apakah maksudmu '%sDOWNVOTE_COMMENT %s%s'?\n", YELLOW, tempUsername, RESET);
            }
            return;
        }

        char postIdStr[10];
        char commentIdStr[10];
        cli_getKata(args, 1, postIdStr);
        cli_getKata(args, 2, commentIdStr);

        vote_handleVoteComment(postIdStr, commentIdStr, DOWNVOTE);
    }

    else if (str_compare(mainCommand, "UNDO_VOTE_COMMENT") == 0) {
        if (argsCount != 3) {
            if (argsCount == 1) {
                printf(RED "Perintah '%s' tidak dikenali.\n" RESET, args);
                printf("Apakah maksudmu '%sUNDO_VOTE_COMMENT <post_id> <comment_id>%s'?\n", YELLOW, RESET);
            }
            
            else if (argsCount == 2) {
                printf(RED "Perintah '%s' tidak dikenali.\n" RESET, args);
                char tempUsername[USERNAME_MAX_LENGTH];
                cli_getKata(args, 1, tempUsername);

                printf("Apakah maksudmu '%sUNDO_VOTE_COMMENT %s <comment_id>%s'?\n", YELLOW, tempUsername, RESET);
            }

            else {
                printf(RED "Perintah '%s' tidak dikenali.\n" RESET, args);
                char tempUsername[USERNAME_MAX_LENGTH];
                cli_getKata(args, 1, tempUsername);

                printf("Apakah maksudmu '%sUNDO_VOTE_COMMENT %s%s'?\n", YELLOW, tempUsername, RESET);
            }
            return;
        }

        char postIdStr[10];
        char commentIdStr[10];
        cli_getKata(args, 1, postIdStr);
        cli_getKata(args, 2, commentIdStr);

        vote_handleUndoVoteComment(postIdStr, commentIdStr);
    }

    // SOCIAL COMMANDS
    // --------------------------------------------------

    else if ((str_compare(mainCommand, "FOLLOW") == 0)) {
        if (argsCount != 2) {
            if (argsCount == 1) {
                printf(RED "Perintah '%s' tidak dikenali.\n" RESET, args);
                printf("Apakah maksudmu '%sFOLLOW <username>%s'?\n", YELLOW, RESET);
            }
            
            else {
                printf(RED "Perintah '%s' tidak dikenali.\n" RESET, args);
                char tempUsername[USERNAME_MAX_LENGTH];
                cli_getKata(args, 1, tempUsername);

                printf("Apakah maksudmu '%sFOLLOW %s%s'?\n", YELLOW, tempUsername, RESET);
            }
            return;
        }
        char username[USERNAME_MAX_LENGTH];
        cli_getKata(args, 1, username);
        social_handleFollow(username);
    }

    else if ((str_compare(mainCommand, "UNFOLLOW") == 0)) {
        if (argsCount != 2) {
            if (argsCount == 1) {
                printf(RED "Perintah '%s' tidak dikenali.\n" RESET, args);
                printf("Apakah maksudmu '%sUNFOLLOW <username>%s'?\n", YELLOW, RESET);
            }
            
            else {
                printf(RED "Perintah '%s' tidak dikenali.\n" RESET, args);
                char tempUsername[USERNAME_MAX_LENGTH];
                cli_getKata(args, 1, tempUsername);

                printf("Apakah maksudmu '%sUNFOLLOW %s%s'?\n", YELLOW, tempUsername, RESET);
            }
            return;
        }
        char username[USERNAME_MAX_LENGTH];
        cli_getKata(args, 1, username);
        social_handleUnfollow(username);
    }

    else if ((str_compare(mainCommand, "FOLLOWERS") == 0)) {
        if (argsCount != 2) {
            if (argsCount == 1) {
                printf(RED "Perintah '%s' tidak dikenali.\n" RESET, args);
                printf("Apakah maksudmu '%sFOLLOWERS <username>%s'?\n", YELLOW, RESET);
            }
            
            else {
                printf(RED "Perintah '%s' tidak dikenali.\n" RESET, args);
                char tempUsername[USERNAME_MAX_LENGTH];
                cli_getKata(args, 1, tempUsername);

                printf("Apakah maksudmu '%sFOLLOWERS %s%s'?\n", YELLOW, tempUsername, RESET);
            }
            return;
        }
        char username[USERNAME_MAX_LENGTH];
        cli_getKata(args, 1, username);
        social_handleViewFollowers(username);
    }

    else if ((str_compare(mainCommand, "FOLLOWING") == 0)) {
        if (argsCount != 2) {
            if (argsCount == 1) {
                printf(RED "Perintah '%s' tidak dikenali.\n" RESET, args);
                printf("Apakah maksudmu '%sFOLLOWING <username>%s'?\n", YELLOW, RESET);
            }
            
            else {
                printf(RED "Perintah '%s' tidak dikenali.\n" RESET, args);
                char tempUsername[USERNAME_MAX_LENGTH];
                cli_getKata(args, 1, tempUsername);

                printf("Apakah maksudmu '%sFOLLOWING %s%s'?\n", YELLOW, tempUsername, RESET);
            }
            return;
        }
        char username[USERNAME_MAX_LENGTH];
        cli_getKata(args, 1, username);
        social_handleViewFollowing(username);
    }

    // FEED COMMANDS
    // --------------------------------------------------

    else if (str_compare(mainCommand, "SHOW_FEED") == 0) {
        if (argsCount < 2 || argsCount > 3) {
            printf(RED "Perintah '%s' tidak dikenali.\n" RESET, args);
            printf("Apakah maksudmu '%sSHOW_FEED <LATEST/NEWEST> [LIMIT]%s'?\n", YELLOW, RESET);
            return;
        }
        
        char mode[10];
        cli_getKata(args, 1, mode);
        
        if (str_compare(mode, "LATEST") != 0 && str_compare(mode, "NEWEST") != 0) {
            printf(RED "Mode tidak valid. Gunakan LATEST atau NEWEST.\n" RESET);
            return;
        }
        
        int limit = 0;
        if (argsCount == 3) {
            char limitStr[10];
            cli_getKata(args, 2, limitStr);
            
            for (int i = 0; limitStr[i] != '\0'; i++) {
                if (limitStr[i] < '0' || limitStr[i] > '9') {
                    printf(RED "LIMIT harus berupa angka.\n" RESET);
                    return;
                }
                limit = limit * 10 + (limitStr[i] - '0');
            }
        }
        
        feed_handleShow(mode, limit);
    }

    // SEARCH COMMANDS
    // --------------------------------------------------

    else if (str_compare(mainCommand, "SEARCH_USER") == 0) {
        if (argsCount != 2) {
            if (argsCount == 1) {
                printf(RED "Perintah '%s' tidak dikenali.\n" RESET, args);
                printf("Apakah maksudmu '%sSEARCH_USER <prefix>%s'?\n", YELLOW, RESET);
            } else {
                printf(RED "Perintah '%s' tidak dikenali.\n" RESET, args);
                char tempPrefix[256];
                cli_getKata(args, 1, tempPrefix);
                printf("Apakah maksudmu '%sSEARCH_USER %s%s'?\n", YELLOW, tempPrefix, RESET);
            }
            return;
        }

        char prefix[256];
        cli_getKata(args, 1, prefix);
        search_handleUser(prefix);
    }

    else if (str_compare(mainCommand, "SEARCH_POST") == 0) {
        if (argsCount != 2) {
            if (argsCount == 1) {
                printf(RED "Perintah '%s' tidak dikenali.\n" RESET, args);
                printf("Apakah maksudmu '%sSEARCH_POST <prefix>%s'?\n", YELLOW, RESET);
            } else {
                printf(RED "Perintah '%s' tidak dikenali.\n" RESET, args);
                char tempPrefix[256];
                cli_getKata(args, 1, tempPrefix);
                printf("Apakah maksudmu '%sSEARCH_POST %s%s'?\n", YELLOW, tempPrefix, RESET);
            }
            return;
        }

        char prefix[256];
        cli_getKata(args, 1, prefix);
        search_handlePost(prefix);
    }

    else if (str_compare(mainCommand, "SEARCH_SUBGRODDIT") == 0) {
        if (argsCount != 2) {
            if (argsCount == 1) {
                printf(RED "Perintah '%s' tidak dikenali.\n" RESET, args);
                printf("Apakah maksudmu '%sSEARCH_SUBGRODDIT <prefix>%s'?\n", YELLOW, RESET);
            } else {
                printf(RED "Perintah '%s' tidak dikenali.\n" RESET, args);
                char tempPrefix[256];
                cli_getKata(args, 1, tempPrefix);
                printf("Apakah maksudmu '%sSEARCH_SUBGRODDIT %s%s'?\n", YELLOW, tempPrefix, RESET);
            }
            return;
        }

        char prefix[256];
        cli_getKata(args, 1, prefix);
        search_handleSubgroddit(prefix);
    }

    // RECOMMENDATION COMMANDS
    // --------------------------------------------------

    else if (str_compare(mainCommand, "FRIEND_RECOMMENDATION") == 0) {
        if (argsCount > 1) {
            printf(RED "Perintah '%s' tidak dikenali.\n" RESET, args);
            printf("Apakah maksudmu '%sFRIEND_RECOMMENDATION%s'?\n", YELLOW, RESET);
            return;
        }
        recommendation_handleFriendRecommendation();
    }

    else if ((str_compare(mainCommand, "SAVE") == 0) && argsCount == 1) {
        saveDataHandler();
    }

    else if (str_compare(mainCommand, "LOAD") == 0) {
        if (argsCount > 1) {
            printf(RED "Perintah '%s' tidak dikenali.\n" RESET, args);
            printf("Apakah maksudmu '%sLOAD%s'?\n", YELLOW, RESET);
            return;
        }
        loadHandler();
    }
    
    // SECURITY COMMANDS
    // --------------------------------------------------
    else if (str_compare(mainCommand, "TOGGLE_HASHING") == 0) {
        if (loggedInUser == NULL) {
            printf(RED "Anda harus login terlebih dahulu.\n" RESET);
            return;
        }
        
        if (argsCount > 1) {
            printf(RED "Perintah '%s' tidak dikenali.\n" RESET, args);
            printf("Apakah maksudmu '%sTOGGLE_HASHING%s'?\n", YELLOW, RESET);
            return;
        }
        
        security_toggleHashing();
    }

    else if (str_compare(mainCommand, "TOGGLE_ENCRYPTION") == 0) {
        if (loggedInUser == NULL) {
            printf(RED "Anda harus login terlebih dahulu.\n" RESET);
            return;
        }
        
        if (argsCount > 1) {
            printf(RED "Perintah '%s' tidak dikenali.\n" RESET, args);
            printf("Apakah maksudmu '%sTOGGLE_ENCRYPTION%s'?\n", YELLOW, RESET);
            return;
        }
        
        security_toggleEncryption();
    }

    else if (str_compare(mainCommand, "SECURITY_STATUS") == 0) {
        if (loggedInUser == NULL) {
            printf(RED "Anda harus login terlebih dahulu.\n" RESET);
            return;
        }
        
        if (argsCount > 1) {
            printf(RED "Perintah '%s' tidak dikenali.\n" RESET, args);
            printf("Apakah maksudmu '%sSECURITY_STATUS%s'?\n", YELLOW, RESET);
            return;
        }
        
        printf(CYAN "\n╔═══════════════════════════════════════╗\n");
        printf("║      GRODDIT SECURITY STATUS          ║\n");
        printf("╚═══════════════════════════════════════╝\n" RESET);
        
        printf("\n  Password Hashing:\n");
        printf("   Status: %s\n", hashingEnabled ? GREEN "ENABLED" RESET : RED "DISABLED" RESET);
        printf("   History: %s\n", hashingWasEverEnabled ? 
               YELLOW "Pernah diaktifkan (tidak bisa dimatikan)" RESET : 
               "Belum pernah diaktifkan");
        
        printf("\n  File Encryption:\n");
        printf("   Status: %s\n", encryptionEnabled ? GREEN "ENABLED" RESET : RED "DISABLED" RESET);
        
        printf("\n  Tips:\n");
        printf("   - Gunakan '%sTOGGLE_HASHING%s' untuk mengaktifkan hashing\n", YELLOW, RESET);
        printf("   - Gunakan '%sTOGGLE_ENCRYPTION%s' untuk toggle enkripsi\n", YELLOW, RESET);
        printf("\n");
    }
    else {
        printf(RED"Perintah '%s' tidak dikenali.\n"RESET, args);
    }
}
