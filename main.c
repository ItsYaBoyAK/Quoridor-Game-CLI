#include "game.h"

int main() {
    Game g;
    char c;
    initialiser(&g);
    printboard(g.qboard, 17, 17, &g);

    while ((g.player1.ToWin != g.player1.row) && (g.player2.ToWin != g.player2.row)) {
        if (scanf(" %c", &c) != 1) {
            break;
        }

        PlayerData *curr = g.player1.IsyourTurn ? &g.player1 : &g.player2;

        if (c == 'M') {
            char c1;
            if (scanf(" %c", &c1) == 1) {
                Mover(&g, curr, c1);
            }
        }
        else if (c == 'W') {
            char r_char, c_char, HorV;
            if (scanf(" %c %c %c", &r_char, &c_char, &HorV) == 3) {
                int valid_r = (r_char >= '1' && r_char <= '9') || (r_char >= 'a' && r_char <= 'h');
                int valid_c = (c_char >= '1' && c_char <= '9') || (c_char >= 'a' && c_char <= 'h');

                if (!valid_r || !valid_c) {
                    printf("Invalid Input!!\n");
                } else {
                    char r1 = (r_char >= '1' && r_char <= '9') ? (2 * (r_char - '1')) : (2 * (r_char - 'a') + 1);
                    char c1 = (c_char >= '1' && c_char <= '9') ? (2 * (c_char - '1')) : (2 * (c_char - 'a') + 1);
                    WallPutter(&g, curr, r1, c1, HorV);
                }
            }
        }
        else {
            printf("Invalid Input!!\n");
        }
    }

    if (g.player1.ToWin == g.player1.row) {
        printf("Player 1 wins!\n");
    } else if (g.player2.ToWin == g.player2.row) {
        printf("Player 2 Wins!\n");
    }

    for (int i = 0; i < 17; i++) {
        free(g.qboard[i]);
    }
    free(g.qboard);

    return 0;
}