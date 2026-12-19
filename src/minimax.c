#include "minimax.h"

#define SCORE_MAX  100000
#define SCORE_MIN -100000

static const int DX[4] = { 0, 0, -1, 1 };
static const int DY[4] = { -1, 1, 0, 0 };

/* Fonction d'évaluation : plus le gardien est proche, plus le score est haut */
static int evaluate(const Map *m, Position g, Position t) {
    return -map_distance(m, g, t);
}

/* is_guard_turn = 1 : le gardien joue (MAX)
   is_guard_turn = 0 : le voleur joue (MIN)   */
static int minimax(const Map *m, Position g, Position t, int depth, int is_guard_turn) {
    /* 1. cas d'arrêt : capture */
    if (g.x == t.x && g.y == t.y)
        return 1000 + depth;

    /* 2. cas d'arrêt : profondeur atteinte */
    if (depth == 0)
        return evaluate(m, g, t);

    if (is_guard_turn) {
        int best = SCORE_MIN;
        for (int d = 0; d < 4; d++) {
            int nx = g.x + DX[d];
            int ny = g.y + DY[d];
            if (map_is_walkable(m, nx, ny)) {
                Position ng;
                ng.x = nx;
                ng.y = ny;
                int score = minimax(m, ng, t, depth - 1, 0);
                if (score > best) best = score;
            }
        }
        return best;
    } else {
        int best = SCORE_MAX;
        for (int d = 0; d < 4; d++) {
            int nx = t.x + DX[d];
            int ny = t.y + DY[d];
            if (map_is_walkable(m, nx, ny)) {
                Position nt;
                nt.x = nx;
                nt.y = ny;
                int score = minimax(m, g, nt, depth - 1, 1);
                if (score < best) best = score;
            }
        }
        return best;
    }
}

Position minimax_best_move(const Map *m, Position guard, Position thief, int depth) {
    Position best_pos = guard;       /* par défaut : rester sur place */
    int best_score = SCORE_MIN;

    for (int d = 0; d < 4; d++) {
        int nx = guard.x + DX[d];
        int ny = guard.y + DY[d];
        if (map_is_walkable(m, nx, ny)) {
            Position ng;
            ng.x = nx;
            ng.y = ny;
            /* après le coup du gardien, c'est au voleur de jouer */
            int score = minimax(m, ng, thief, depth - 1, 0);
            if (score > best_score) {
                best_score = score;
                best_pos = ng;
            }
        }
    }
    return best_pos;
}