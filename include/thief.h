
#ifndef THIEF_H
#define THIEF_H
#include "map.h"

typedef struct {
    Position pos;
    int treasures_collected;
} Thief;

void thief_init(Thief *t, int x, int y);
int  thief_move(Thief *t, const Map *m, int dx, int dy);

#endif