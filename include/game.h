#ifndef GAME_H
#define GAME_H

#include "map.h"
#include "thief.h"
#include "guard.h"

typedef enum { MENU, PLAYING, WON, LOST } GameState;

GameState game_check_state(const Map *m, const Thief *t, const Guard *g);
void game_reset(Map *m, Thief *t, Guard *g);

#endif