#include <SDL2/SDL.h>
#include "map.h"
#include "thief.h"
#include "guard.h"
#include "game.h"
#include "interface.h"
#include "minimax.h"




int main(int argc, char *argv[]) {
    (void)argc; (void)argv;

    Map map;  Thief thief;  Guard guard;
    Difficulty difficulty = NORMAL;
    int menu_choice = 0;     /* 0 = Jouer, 1 = Difficulté, 2 = Quitter */
    game_reset(&map, &thief, &guard);
    int total_treasures = map_count_treasures(&map);
    GameState state = MENU;                          /* on démarre sur le menu */

    SDL_Window *window = NULL;
    SDL_Renderer *renderer = NULL;
    if (!interface_init(&window, &renderer, map.rows, map.cols))
        return 1;
    if (!interface_init_text("assets/PressStart2P-Regular.ttf", 16) &&
    !interface_init_text("assets/arial.ttf", 20)) {
        interface_quit(window, renderer);
        return 1;
    }

    int running = 1;
    Uint32 last_guard_move = SDL_GetTicks();

    while (running) {
        /* 1. ÉVÉNEMENTS */
        SDL_Event e;
        while (SDL_PollEvent(&e)) {
            if (e.type == SDL_QUIT)
                running = 0;

            if (e.type == SDL_KEYDOWN) {
                SDL_Keycode key = e.key.keysym.sym;

                if (key == SDLK_ESCAPE) {
                    running = 0;
                }
               else if (state == MENU) {
    if (key == SDLK_UP)   menu_choice = (menu_choice + 2) % 3;
    if (key == SDLK_DOWN) menu_choice = (menu_choice + 1) % 3;

    if (menu_choice == 1) {
        if (key == SDLK_LEFT  && difficulty > EASY) difficulty--;
        if (key == SDLK_RIGHT && difficulty < HARD) difficulty++;
    }

    if (key == SDLK_RETURN || key == SDLK_SPACE) {
        if (menu_choice == 0) {                       /* Jouer */
            game_reset(&map, &thief, &guard);
            total_treasures = map_count_treasures(&map);
            last_guard_move = SDL_GetTicks();
            state = PLAYING;
        } else if (menu_choice == 1) {                /* Difficulté : faire défiler */
            difficulty = (difficulty + 1) % 3;
        } else {                                      /* Quitter */
            running = 0;
        }
    }
}
                else if (state == PLAYING) {
                    switch (key) {
                        case SDLK_UP:    case SDLK_z: thief_move(&thief, &map, 0, -1); break;
                        case SDLK_DOWN:  case SDLK_s: thief_move(&thief, &map, 0,  1); break;
                        case SDLK_LEFT:  case SDLK_q: thief_move(&thief, &map, -1, 0); break;
                        case SDLK_RIGHT: case SDLK_d: thief_move(&thief, &map,  1, 0); break;
                        default: break;
                    }
                    if (map_take_treasure(&map, thief.pos.x, thief.pos.y))
                        thief.treasures_collected++;
                }
                else {   /* WON ou LOST */
                    if (key == SDLK_r) {
                        game_reset(&map, &thief, &guard);
                        total_treasures = map_count_treasures(&map);
                        last_guard_move = SDL_GetTicks();
                        state = PLAYING;
                    }
                    if (key == SDLK_m)
                        state = MENU;
                }
            }
        }

        /* 2. MISE À JOUR */
        Uint32 now = SDL_GetTicks();
        if (state == PLAYING &&
    now - last_guard_move >= (Uint32)game_guard_delay(difficulty)) {
    guard.pos = minimax_best_move(&map, guard.pos, thief.pos,
                                  game_guard_depth(difficulty));
    last_guard_move = now;
}
        if (state == PLAYING)
            state = game_check_state(&map, &thief, &guard);

        /* 3. DESSIN */
        if (state == MENU) {
    SDL_SetWindowTitle(window, "The Smart Thief");
    interface_draw_menu(renderer, menu_choice, game_difficulty_name(difficulty));
} else {
    interface_update_title(window, thief.treasures_collected, total_treasures, state);
    interface_draw(renderer, &map, &thief, &guard, state, total_treasures);
}

        /* 4. PAUSE */
        SDL_Delay(16);
    }

    interface_quit(window, renderer);
    return 0;
}