#ifndef MINIMAX_H
#define MINIMAX_H

#include "map.h"

/* Retourne la case où le gardien doit aller au prochain tour. */
Position minimax_best_move(const Map *m, Position guard, Position thief, int depth);

#endif