#ifndef GAME_H
#define GAME_H

#include "map.h"
#include "thief.h"
#include "guard.h"

typedef enum { MENU, PLAYING, WON, LOST } GameState;

GameState game_check_state(const Map *m, const Thief *t, const Guard *g);
void game_reset(Map *m, Thief *t, Guard *g);
typedef enum { EASY, NORMAL, HARD } Difficulty;

int         game_guard_depth(Difficulty d);   /* profondeur de Minimax */
int         game_guard_delay(Difficulty d);   /* ms entre deux coups du gardien */
const char *game_difficulty_name(Difficulty d);
#endif