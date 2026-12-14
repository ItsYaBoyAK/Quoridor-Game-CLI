#include "game.h"

static int has_horiz_wall(Game *g, int r_idx, int c_idx) {
    int wallcheckrow = r_idx * 2 - 1;
    int wallcheckcol = c_idx * 2;
    if (wallcheckrow < 0 || wallcheckrow >= 17 || wallcheckcol < 0 || wallcheckcol >= 17)
        return 1;
    return (g->qboard[wallcheckrow][wallcheckcol] == '_');
}

static int has_vert_wall(Game *g, int r_idx, int c_idx) {
    int wallcheckrow = r_idx * 2;
    int wallcheckcol = c_idx * 2 - 1;
    if (wallcheckrow < 0 || wallcheckrow >= 17 || wallcheckcol < 0 || wallcheckcol >= 17)
        return 1;
    return (g->qboard[wallcheckrow][wallcheckcol] == '|');
}

static void finish_move(Game *g, PlayerData *curr, int new_r, int new_c) {
    g->qboard[curr->row * 2][curr->col * 2] = ' ';
    curr->row = new_r;
    curr->col = new_c;
    g->qboard[curr->row * 2][curr->col * 2] = g->player1.IsyourTurn ? '1' : '2';

    g->player1.IsyourTurn = !g->player1.IsyourTurn;
    g->player2.IsyourTurn = !g->player2.IsyourTurn;
    printboard(g->qboard, 17, 17, g);
}

void Mover(Game *g, PlayerData *curr, char c) {
    PlayerData *other = (curr == &g->player1) ? &g->player2 : &g->player1;

    if (c == 'W' && curr->row != 0) {
        if (has_horiz_wall(g, curr->row, curr->col)) {
            printf("Invalid Input!!\n");
            return;
        }
        if (other->row == curr->row - 1 && other->col == curr->col) {
            if (other->row == 0 || has_horiz_wall(g, other->row, other->col)) {
                printf("Invalid Input!!\n");
                return;
            }
            finish_move(g, curr, curr->row - 2, curr->col);
            return;
        }
        finish_move(g, curr, curr->row - 1, curr->col);
    }
    else if (c == 'S' && curr->row != 8) {
        if (has_horiz_wall(g, curr->row + 1, curr->col)) {
            printf("Invalid Input!!\n");
            return;
        }
        if (other->row == curr->row + 1 && other->col == curr->col) {
            if (other->row == 8 || has_horiz_wall(g, other->row + 1, other->col)) {
                printf("Invalid Input!!\n");
                return;
            }
            finish_move(g, curr, curr->row + 2, curr->col);
            return;
        }
        finish_move(g, curr, curr->row + 1, curr->col);
    }
    else if (c == 'A' && curr->col != 0) {
        if (has_vert_wall(g, curr->row, curr->col)) {
            printf("Invalid Input!!\n");
            return;
        }
        if (other->row == curr->row && other->col == curr->col - 1) {
            if (other->col == 0 || has_vert_wall(g, other->row, other->col)) {
                printf("Invalid Input!!\n");
                return;
            }
            finish_move(g, curr, curr->row, curr->col - 2);
            return;
        }
        finish_move(g, curr, curr->row, curr->col - 1);
    }
    else if (c == 'D' && curr->col != 8) {
        if (has_vert_wall(g, curr->row, curr->col + 1)) {
            printf("Invalid Input!!\n");
            return;
        }
        if (other->row == curr->row && other->col == curr->col + 1) {
            if (other->col == 8 || has_vert_wall(g, other->row, other->col + 1)) {
                printf("Invalid Input!!\n");
                return;
            }
            finish_move(g, curr, curr->row, curr->col + 2);
            return;
        }
        finish_move(g, curr, curr->row, curr->col + 1);
    }
    else if (c == 'Q') {
        if (curr->row > 0 && curr->col > 0 &&
            other->row == curr->row - 1 && other->col == curr->col &&
            !has_horiz_wall(g, curr->row, curr->col) &&
            (other->row == 0 || has_horiz_wall(g, other->row, other->col)) &&
            !has_vert_wall(g, other->row, other->col)) {
            finish_move(g, curr, curr->row - 1, curr->col - 1);
        }
        else if (curr->row > 0 && curr->col > 0 &&
                 other->row == curr->row && other->col == curr->col - 1 &&
                 !has_vert_wall(g, curr->row, curr->col) &&
                 (other->col == 0 || has_vert_wall(g, other->row, other->col)) &&
                 !has_horiz_wall(g, other->row, other->col)) {
            finish_move(g, curr, curr->row - 1, curr->col - 1);
        }
        else {
            printf("Invalid Input!!\n");
        }
    }
    else if (c == 'E') {
        if (curr->row > 0 && curr->col < 8 &&
            other->row == curr->row - 1 && other->col == curr->col &&
            !has_horiz_wall(g, curr->row, curr->col) &&
            (other->row == 0 || has_horiz_wall(g, other->row, other->col)) &&
            !has_vert_wall(g, other->row, other->col + 1)) {
            finish_move(g, curr, curr->row - 1, curr->col + 1);
        }
        else if (curr->row > 0 && curr->col < 8 &&
                 other->row == curr->row && other->col == curr->col + 1 &&
                 !has_vert_wall(g, curr->row, curr->col + 1) &&
                 (other->col == 8 || has_vert_wall(g, other->row, other->col + 1)) &&
                 !has_horiz_wall(g, other->row, other->col)) {
            finish_move(g, curr, curr->row - 1, curr->col + 1);
        }
        else {
            printf("Invalid Input!!\n");
        }
    }
    else if (c == 'Z') {
        if (curr->row < 8 && curr->col > 0 &&
            other->row == curr->row + 1 && other->col == curr->col &&
            !has_horiz_wall(g, curr->row + 1, curr->col) &&
            (other->row == 8 || has_horiz_wall(g, other->row + 1, other->col)) &&
            !has_vert_wall(g, other->row, other->col)) {
            finish_move(g, curr, curr->row + 1, curr->col - 1);
        }
        else if (curr->row < 8 && curr->col > 0 &&
                 other->row == curr->row && other->col == curr->col - 1 &&
                 !has_vert_wall(g, curr->row, curr->col) &&
                 (other->col == 0 || has_vert_wall(g, other->row, other->col)) &&
                 !has_horiz_wall(g, other->row + 1, other->col)) {
            finish_move(g, curr, curr->row + 1, curr->col - 1);
        }
        else {
            printf("Invalid Input!!\n");
        }
    }
    else if (c == 'C') {
        if (curr->row < 8 && curr->col < 8 &&
            other->row == curr->row + 1 && other->col == curr->col &&
            !has_horiz_wall(g, curr->row + 1, curr->col) &&
            (other->row == 8 || has_horiz_wall(g, other->row + 1, other->col)) &&
            !has_vert_wall(g, other->row, other->col + 1)) {
            finish_move(g, curr, curr->row + 1, curr->col + 1);
        }
        else if (curr->row < 8 && curr->col < 8 &&
                 other->row == curr->row && other->col == curr->col + 1 &&
                 !has_vert_wall(g, curr->row, curr->col + 1) &&
                 (other->col == 8 || has_vert_wall(g, other->row, other->col + 1)) &&
                 !has_horiz_wall(g, other->row + 1, other->col)) {
            finish_move(g, curr, curr->row + 1, curr->col + 1);
        }
        else {
            printf("Invalid Input!!\n");
        }
    }
    else {
        printf("Invalid Input!!\n");
    }
}