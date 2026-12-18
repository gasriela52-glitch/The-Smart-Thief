#ifndef INTERFACE_H
#define INTERFACE_H

#include <SDL2/SDL.h>
#include "map.h"
#include "thief.h"
#include "guard.h"
#include "game.h"

#define TILE_SIZE 48   /* taille d'une case en pixels */

int  interface_init(SDL_Window **win, SDL_Renderer **ren, int rows, int cols);
void interface_draw(SDL_Renderer *ren, const Map *m,
                    const Thief *t, const Guard *g);
void interface_quit(SDL_Window *win, SDL_Renderer *ren);
void interface_update_title(SDL_Window *win, int collected, int total,GameState state);

#endif