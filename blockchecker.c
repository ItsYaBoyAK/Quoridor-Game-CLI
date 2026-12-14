#include "game.h"

int cango(Game *g, int r, int c, int movr, int movc) {
    if (r != movr) {
        int midr = r + movr;
        int midc = c * 2;
        if (g->qboard[midr][midc] == '_') {
            return 0;
        }
    } else {
        int midr = r * 2;
        int midc = c + movc;
        if (g->qboard[midr][midc] == '|') {
            return 0;
        }
    }
    return 1;
}

int memo[9][9] = {0};

void reset_memo() {
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            memo[i][j] = 0;
        }
    }
}

int canreach(Game *g, int row, int col, int target) {
    if (row == target)
        return 1;
    memo[row][col] = 1;
    int nums[4][2] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};
    for (int i = 0; i < 4; i++) {
        int movr = row + nums[i][0];
        int movc = col + nums[i][1];
        if (movr < 9 && movr >= 0 && movc < 9 && movc >= 0) {
            if (memo[movr][movc] == 0) {
                if (cango(g, row, col, movr, movc)) {
                    if (canreach(g, movr, movc, target)) {
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

int check_trapped(Game *g) {
    reset_memo();
    int p1_ok = canreach(g, g->player1.row, g->player1.col, g->player1.ToWin);
    
    reset_memo();
    int p2_ok = canreach(g, g->player2.row, g->player2.col, g->player2.ToWin);

    if (!p1_ok || !p2_ok) {
        return 1;
    }
    return 0;
}