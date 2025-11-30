#include "user_interface.h"

#include <stdio.h>

void printTitle()
{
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

#include <stdio.h>