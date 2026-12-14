#include "game.h"
int check_trapped(Game *g);

void WallPutter(Game *g, PlayerData *curr, char r, char c, char HorV) {
    if (curr->WallRem <= 0) {
        printf("Invalid Input!!\n");
        return;
    }

    if (HorV == 'h') {
        if (r < 1 || r > 15 || r % 2 == 0 || c < 0 || c > 14 || c % 2 != 0) {
            printf("Invalid Input!!\n");
            return;
        }
        if (g->qboard[r][c] != ' ' || g->qboard[r][c+1] != ' ' || g->qboard[r][c+2] != ' ') {
            printf("Invalid Input!!\n");
            return;
        }

        g->qboard[r][c] = '_';
        g->qboard[r][c+1] = '_';
        g->qboard[r][c+2] = '_';
    } 
    else if (HorV == 'v') {
        if (c < 1 || c > 15 || c % 2 == 0 || r < 0 || r > 14 || r % 2 != 0) {
            printf("Invalid Input!!\n");
            return;
        }
        if (g->qboard[r][c] != ' ' || g->qboard[r+1][c] != ' ' || g->qboard[r+2][c] != ' ') {
            printf("Invalid Input!!\n");
            return;
        }

        g->qboard[r][c] = '|';
        g->qboard[r+1][c] = '|';
        g->qboard[r+2][c] = '|';
    } 
    else {
        printf("Invalid Input!!\n");
        return;
    }

    if (check_trapped(g)) {
        if (HorV == 'h') {
            g->qboard[r][c] = ' ';
            g->qboard[r][c+1] = ' ';
            g->qboard[r][c+2] = ' ';
        } else {
            g->qboard[r][c] = ' ';
            g->qboard[r+1][c] = ' ';
            g->qboard[r+2][c] = ' ';
        }
        printf("Invalid Input!!\n");
        return;
    }

    curr->WallRem--;
    g->player1.IsyourTurn = !g->player1.IsyourTurn;
    g->player2.IsyourTurn = !g->player2.IsyourTurn;
    printboard(g->qboard, 17, 17, g);
}