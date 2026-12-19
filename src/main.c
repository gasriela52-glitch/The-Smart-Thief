#include <SDL2/SDL.h>
#include "map.h"
#include "thief.h"
#include "guard.h"
#include "interface.h"
#include "game.h"
#include "minimax.h"

#define GUARD_DELAY 800   /* le gardien bouge toutes les 500 ms */
#define SEARCH_DEPTH 6

int main(int argc, char *argv[]) {
    (void)argc; (void)argv;   /* SDL a besoin de cette signature, on ignore les arguments */

    Map map;  Thief thief;  Guard guard;
    map_init(&map);
    thief_init(&thief, 1, 1);
    guard_init(&guard, 13, 5);

    SDL_Window *window = NULL;
    SDL_Renderer *renderer = NULL;
    if (!interface_init(&window, &renderer, map.rows, map.cols))
        return 1;

    int running = 1;
    GameState state = PLAYING;
int total_treasures = map_count_treasures(&map);  
    Uint32 last_guard_move = SDL_GetTicks();

    while (running) {
        /* 1. ÉVÉNEMENTS */
        SDL_Event e;
        while (SDL_PollEvent(&e)) {
            if (e.type == SDL_QUIT)
                running = 0;

            if (e.type == SDL_KEYDOWN && state == PLAYING) {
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
        if (state == PLAYING && now - last_guard_move >= GUARD_DELAY) {
            guard.pos = minimax_best_move(&map, guard.pos, thief.pos, SEARCH_DEPTH);
            last_guard_move = now;
        }

        /* capture ? */
       if (state == PLAYING)
          state = game_check_state(&map, &thief, &guard);
        interface_update_title(window, thief.treasures_collected, total_treasures, state);

        /* 3. DESSIN */
        interface_draw(renderer, &map, &thief, &guard);

        /* 4. PAUSE */
        SDL_Delay(16);
    }

    interface_quit(window, renderer);
   return 0;
}