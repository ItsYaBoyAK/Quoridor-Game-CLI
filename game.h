#ifndef GAME_H
#define GAME_H

#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int row;
    int col;
    int ToWin;
    int WallRem;
    int IsyourTurn;
} PlayerData;

typedef struct {
    PlayerData player1;
    PlayerData player2;
    char **qboard;
} Game;

void initialiser(Game *g);
void printboard(char **arr, int m, int n,Game *g);
void WallPutter(Game *g, PlayerData *curr, char r, char c, char HorV);
void Mover(Game *g, PlayerData *curr, char c);
int cango(Game *g,int r,int c,int movr,int movc);
int canreach(Game *g,int row,int col,int target);
void reset_memo();

#endif