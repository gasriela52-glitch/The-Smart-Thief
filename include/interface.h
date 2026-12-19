#ifndef INTERFACE_H
#define INTERFACE_H

#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include <SDL2/SDL_image.h>
#include "map.h"
#include "thief.h"
#include "guard.h"
#include "game.h"

#define TILE_SIZE  48
#define HUD_HEIGHT 56   /* hauteur de la barre d'info en haut */

int  interface_init(SDL_Window **win, SDL_Renderer **ren, int rows, int cols);
int  interface_init_text(const char *font_path, int size);
void interface_draw(SDL_Renderer *ren, const Map *m, const Thief *t,
                    const Guard *g, GameState state, int total_treasures);
void interface_draw_menu(SDL_Renderer *ren, int selected, const char *difficulty_name);
void interface_update_title(SDL_Window *win, int collected, int total,
                            GameState state);
void interface_quit(SDL_Window *win, SDL_Renderer *ren);

#endif