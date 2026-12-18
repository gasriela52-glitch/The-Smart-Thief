
#ifndef GUARD_H
#define GUARD_H
#include "map.h"

typedef struct {
    Position pos;
} Guard;

void guard_init(Guard *g, int x, int y);
void guard_move_towards(Guard *g, const Map *m, Position target);

#endif