#include "game.h"

void printboard(char **arr, int m, int n,Game *g) {
    static int show_instructions = 1;
    int turn =  g->player1.IsyourTurn ? 1: 2;
    if(show_instructions){
    printf("████████▄   ███    █▄   ▄██████▄      ▄████████ ▄█  ████████▄   ▄██████▄      ▄████████\n");
    printf("███   ███   ███    ███ ███    ███    ███    ███ ███  ███   ▀███ ███    ███    ███    ███\n");
    printf("███   ███   ███    ███ ███    ███    ███    ███ ███▌ ███    ███ ███    ███    ███    ███\n");
    printf("███   ███   ███    ███ ███    ███   ▄███▄▄▄▄██▀  ███▌ ███    ███ ███    ███ ▄███▄▄▄▄██▀\n");
    printf("███   ███   ███    ███ ███    ███▀  ▀███▀▀▀▀▀    ███▌ ███    ███ ███    ███▀▀███▀▀▀▀▀\n");
    printf("███   ███   ███    ███ ███    ███▀███████████  ███  ███    ███ ███    ███▀███████████ \n");
    printf("███ ▀ ███   ███    ███ ███    ███   ███    ███ ███  ███   ▄███ ███    ███   ███    ███ \n");
    printf(" ▀██████▀▄█ ████████▀   ▀██████▀    ███    ███ █▀   ████████▀   ▀██████▀    ███    ███ \n");
    printf("                                    ███    ███                              ███    ███\n");
    }
    printf("  ");
    for (int i = 0; i < 9; i++) {
        if (i != 8) {
            printf("%d|%c|", i + 1, 'a' + i);                  
        } else {
            printf("%d", i + 1);
        }
    }
    printf("\n");
    for (int i = 0; i < m; i++) {
        if (i % 2 == 0) {
            printf("%d|", i / 2 + 1);
        } else {
            printf("%c|", 'a' + i / 2);
        }
        for (int j = 0; j < n; j++) {
            printf("%c|", arr[i][j]);
        }
        printf("\n");
    }
    if(show_instructions){
        show_instructions = 0;
        printf("INPUT FORMAT:\nTO MOVE M (W A S D(even when jumping over the other player do W A S D) if diagonal moves(Q E Z C))\nTO PUT A WALL W (row first letter) (column first letter) (h or v)\nHope you enjoy this Game and don't ragequit 🤞");
    }
    printf("\nPlayer %d's Turn\nPlayer 1 has %d walls\nPlayer 2 has %d walls\n",turn,g->player1.WallRem,g->player2.WallRem);
}