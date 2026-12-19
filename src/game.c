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
/* Remet la partie à zéro : carte neuve, voleur et gardien à leur départ */
void game_reset(Map *m, Thief *t, Guard *g) {
    map_init(m);
    thief_init(t, 1, 1);
    guard_init(g, 13, 5);
}
int game_guard_depth(Difficulty d) {
    if (d == EASY) return 2;
    if (d == HARD) return 6;
    return 4;
}

int game_guard_delay(Difficulty d) {
    if (d == EASY) return 1000;
    if (d == HARD) return 600;
    return 800;
}

const char *game_difficulty_name(Difficulty d) {
    if (d == EASY) return "Facile";
    if (d == HARD) return "Difficile";
    return "Normal";
}