
#include "thief.h"

void thief_init(Thief *t, int x, int y) {
    t->pos.x = x;
    t->pos.y = y;
    t->treasures_collected = 0;
}

/* dx, dy : -1, 0 ou +1. Retourne 1 si le déplacement a eu lieu. */
int thief_move(Thief *t, const Map *m, int dx, int dy) {
    int nx = t->pos.x + dx;
    int ny = t->pos.y + dy;
    if (map_is_walkable(m, nx, ny)) {
        t->pos.x = nx;
        t->pos.y = ny;
        return 1;
    }
    return 0;
}