#include "user_interface.h"

#include <stdio.h>
#include <sys/ioctl.h>
#include <unistd.h>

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