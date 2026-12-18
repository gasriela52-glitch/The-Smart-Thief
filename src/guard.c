
#include "guard.h"
#include <stdlib.h>   /* abs */

void guard_init(Guard *g, int x, int y) {
    g->pos.x = x;
    g->pos.y = y;
}

/* Version SIMPLE (temporaire) : se rapproche de la cible.
   Elle sera remplacée par Minimax à l'étape 4. */
void guard_move_towards(Guard *g, const Map *m, Position target) {
    int dx = target.x - g->pos.x;
    int dy = target.y - g->pos.y;
    int stepx = (dx > 0) - (dx < 0);   /* -1, 0 ou 1 */
    int stepy = (dy > 0) - (dy < 0);

    /* on essaie d'abord l'axe où l'écart est le plus grand */
    if (abs(dx) >= abs(dy)) {
        if (stepx != 0 && map_is_walkable(m, g->pos.x + stepx, g->pos.y))
            g->pos.x += stepx;
        else if (stepy != 0 && map_is_walkable(m, g->pos.x, g->pos.y + stepy))
            g->pos.y += stepy;
    } else {
        if (stepy != 0 && map_is_walkable(m, g->pos.x, g->pos.y + stepy))
            g->pos.y += stepy;
        else if (stepx != 0 && map_is_walkable(m, g->pos.x + stepx, g->pos.y))
            g->pos.x += stepx;
    }
}