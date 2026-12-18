#include "game.h"

GameState game_check_state(const Map *m, const Thief *t, const Guard *g) {
    /* 1. défaite : même case que le gardien */
    if (t->pos.x == g->pos.x && t->pos.y == g->pos.y)
        return LOST;

    /* 2. victoire : sur la sortie ET plus aucun trésor */
    if (m->tiles[t->pos.y][t->pos.x] == EXIT && map_count_treasures(m) == 0)
        return WON;

    return PLAYING;
}