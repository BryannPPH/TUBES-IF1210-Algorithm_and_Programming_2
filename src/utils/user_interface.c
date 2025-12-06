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

    char usernameLine[128];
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