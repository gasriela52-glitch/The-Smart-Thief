#include "interface.h"

int interface_init(SDL_Window **win, SDL_Renderer **ren, int rows, int cols) {
    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        SDL_Log("Erreur SDL_Init : %s", SDL_GetError());
        return 0;
    }
    *win = SDL_CreateWindow("The Smart Thief",
                            SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
                            cols * TILE_SIZE, rows * TILE_SIZE, 0);
    if (*win == NULL) {
        SDL_Log("Erreur fenêtre : %s", SDL_GetError());
        return 0;
    }
    *ren = SDL_CreateRenderer(*win, -1, SDL_RENDERER_ACCELERATED);
    if (*ren == NULL) {
        SDL_Log("Erreur renderer : %s", SDL_GetError());
        return 0;
    }
    return 1;   /* tout s'est bien passé */
}

static void draw_square(SDL_Renderer *ren, int x, int y, int margin,
                        Uint8 r, Uint8 g, Uint8 b) {
    SDL_Rect rect;
    rect.x = x * TILE_SIZE + margin;
    rect.y = y * TILE_SIZE + margin;
    rect.w = TILE_SIZE - 2 * margin;
    rect.h = TILE_SIZE - 2 * margin;
    SDL_SetRenderDrawColor(ren, r, g, b, 255);
    SDL_RenderFillRect(ren, &rect);
}

void interface_draw(SDL_Renderer *ren, const Map *m,
                    const Thief *t, const Guard *g) {
    /* 1. fond noir */
    SDL_SetRenderDrawColor(ren, 0, 0, 0, 255);
    SDL_RenderClear(ren);

    /* 2. les cases de la carte */
    for (int y = 0; y < m->rows; y++) {
        for (int x = 0; x < m->cols; x++) {
            switch (m->tiles[y][x]) {
                case WALL:     draw_square(ren, x, y, 0,  60,  60,  60); break;
                case FLOOR:    draw_square(ren, x, y, 0, 200, 200, 200); break;
                case TREASURE: draw_square(ren, x, y, 0, 200, 200, 200);
                               draw_square(ren, x, y, 18, 240, 200,   0); break;
                case EXIT:     draw_square(ren, x, y, 0,   0, 170,  60); break;
            }
        }
    }

    /* 3. les personnages par-dessus */
    draw_square(ren, t->pos.x, t->pos.y, 10,  30,  90, 220);  /* voleur : bleu  */
    draw_square(ren, g->pos.x, g->pos.y, 10, 210,  30,  30);  /* gardien : rouge */

    /* 4. on affiche le résultat à l'écran */
    SDL_RenderPresent(ren);
}

void interface_quit(SDL_Window *win, SDL_Renderer *ren) {
    SDL_DestroyRenderer(ren);
    SDL_DestroyWindow(win);
    SDL_Quit();
}