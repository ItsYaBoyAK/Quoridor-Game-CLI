#include "game.h"

void initialiser(Game *g) {
    g->player1.row = 0;
    g->player1.col = 4;
    g->player1.ToWin = 8;
    g->player1.WallRem = 10;
    g->player1.IsyourTurn = 1;
    
    g->player2.IsyourTurn = !(g->player1.IsyourTurn);
    g->player2.row = 8;
    g->player2.col = 4;
    g->player2.ToWin = 0;
    g->player2.WallRem = 10;

    g->qboard = malloc(17 * sizeof(char *));
    for (int i = 0; i < 17; i++) {
        g->qboard[i] = malloc(17 * sizeof(char));
        for (int j = 0; j < 17; j++) {
            g->qboard[i][j] = ' ';
        }
    }
    g->qboard[g->player1.row * 2][g->player1.col * 2] = '1';
    g->qboard[g->player2.row * 2][g->player2.col * 2] = '2';
}