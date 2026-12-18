#include <SDL2/SDL.h>
#include "map.h"
#include "thief.h"
#include "guard.h"
#include "interface.h"

#define GUARD_DELAY 500   /* le gardien bouge toutes les 500 ms */

int main(int argc, char *argv[]) {
    (void)argc; (void)argv;   /* SDL a besoin de cette signature, on ignore les arguments */

    Map map;  Thief thief;  Guard guard;
    map_init(&map);
    thief_init(&thief, 1, 1);
    guard_init(&guard, 5, 1);

    SDL_Window *window = NULL;
    SDL_Renderer *renderer = NULL;
    if (!interface_init(&window, &renderer, map.rows, map.cols))
        return 1;

    int running = 1;
    int game_over = 0;
    Uint32 last_guard_move = SDL_GetTicks();

    while (running) {
        /* 1. ÉVÉNEMENTS */
        SDL_Event e;
        while (SDL_PollEvent(&e)) {
            if (e.type == SDL_QUIT)
                running = 0;

            if (e.type == SDL_KEYDOWN && !game_over) {
                switch (e.key.keysym.sym) {
                    case SDLK_UP:    case SDLK_z: thief_move(&thief, &map, 0, -1); break;
                    case SDLK_DOWN:  case SDLK_s: thief_move(&thief, &map, 0,  1); break;
                    case SDLK_LEFT:  case SDLK_q: thief_move(&thief, &map, -1, 0); break;
                    case SDLK_RIGHT: case SDLK_d: thief_move(&thief, &map,  1, 0); break;
                    case SDLK_ESCAPE: running = 0; break;
                }
                /* trésor sur la nouvelle case ? */
                if (map_take_treasure(&map, thief.pos.x, thief.pos.y))
                    thief.treasures_collected++;
            }
        }

        /* 2. MISE À JOUR : le gardien bouge à intervalles réguliers */
        Uint32 now = SDL_GetTicks();
        if (!game_over && now - last_guard_move >= GUARD_DELAY) {
            guard_move_towards(&guard, &map, thief.pos);
            last_guard_move = now;
        }

        /* capture ? */
        if (!game_over && guard.pos.x == thief.pos.x && guard.pos.y == thief.pos.y) {
            game_over = 1;
            SDL_SetWindowTitle(window, "The Smart Thief - DEFAITE !");
        }

        /* 3. DESSIN */
        interface_draw(renderer, &map, &thief, &guard);

        /* 4. PAUSE */
        SDL_Delay(16);
    }

    interface_quit(window, renderer);
    return 0;
}