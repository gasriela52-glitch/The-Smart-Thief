#include "interface.h"
#include <stdio.h>

static TTF_Font *font = NULL;

int interface_init_text(const char *font_path, int size) {
    if (TTF_Init() != 0) {
        SDL_Log("Erreur TTF_Init : %s", TTF_GetError());
        return 0;
    }
    font = TTF_OpenFont(font_path, size);
    if (font == NULL) {
        SDL_Log("Police introuvable (%s) : %s", font_path, TTF_GetError());
        return 0;
    }
    return 1;
}

/* Écrit un texte centré horizontalement, à la hauteur y */
static void draw_text_centered(SDL_Renderer *ren, const char *text,
                               int y, SDL_Color color) {
    SDL_Surface *surf = TTF_RenderUTF8_Blended(font, text, color);
    if (surf == NULL) return;
    SDL_Texture *tex = SDL_CreateTextureFromSurface(ren, surf);

    int win_w, win_h;
    SDL_GetRendererOutputSize(ren, &win_w, &win_h);

    SDL_Rect dst;
    dst.w = surf->w;
    dst.h = surf->h;
    dst.x = (win_w - surf->w) / 2;
    dst.y = y;
    SDL_RenderCopy(ren, tex, NULL, &dst);

    SDL_FreeSurface(surf);
    SDL_DestroyTexture(tex);
}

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
static void draw_end_overlay(SDL_Renderer *ren, GameState state) {
    if (state != WON && state != LOST)
        return;

    int w, h;
    SDL_GetRendererOutputSize(ren, &w, &h);

    /* voile noir semi-transparent sur tout l'écran */
    SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_BLEND);
    SDL_SetRenderDrawColor(ren, 0, 0, 0, 170);
    SDL_Rect full = {0, 0, w, h};
    SDL_RenderFillRect(ren, &full);

    SDL_Color white = {255, 255, 255, 255};
    if (state == WON) {
        SDL_Color green = {80, 230, 120, 255};
        draw_text_centered(ren, "VICTOIRE !", h / 3, green);
        draw_text_centered(ren, "Tu as volé tous les trésors", h / 2 - 10, white);
    } else {
        SDL_Color red = {240, 70, 70, 255};
        draw_text_centered(ren, "PERDU...", h / 3, red);
        draw_text_centered(ren, "Le gardien t'a attrapé", h / 2 - 10, white);
    }
    draw_text_centered(ren, "R : rejouer   M : menu   Echap : quitter",
                       h / 2 + 50, white);
}

void interface_draw(SDL_Renderer *ren, const Map *m,
                    const Thief *t, const Guard *g, GameState state) {
    /* 1. fond noir */
    SDL_SetRenderDrawColor(ren, 0, 0, 0, 255);
    SDL_RenderClear(ren);
    int exit_open = (map_count_treasures(m) == 0);
    /* 2. les cases de la carte */
    for (int y = 0; y < m->rows; y++) {
        for (int x = 0; x < m->cols; x++) {
            switch (m->tiles[y][x]) {
                case WALL: draw_square(ren, x, y, 0, 110, 70, 40); break;
                case FLOOR:    draw_square(ren, x, y, 0, 200, 200, 200); break;
                case TREASURE: draw_square(ren, x, y, 0, 200, 200, 200);
                               draw_square(ren, x, y, 18, 240, 200,   0); break;
                case EXIT:
                    if (exit_open) draw_square(ren, x, y, 0,   0, 170,  60);  /* verte : ouverte */
                    else           draw_square(ren, x, y, 0, 120,  30,  30);  /* rouge sombre : verrouillée */
                    break;
            }
        }
    }

    /* 3. les personnages par-dessus */
    draw_square(ren, t->pos.x, t->pos.y, 10,  30,  90, 220);  /* voleur : bleu  */
    draw_square(ren, g->pos.x, g->pos.y, 10, 210,  30,  30);  /* gardien : rouge */
    draw_end_overlay(ren, state);
    /* 4. on affiche le résultat à l'écran */
    SDL_RenderPresent(ren);
}

void interface_quit(SDL_Window *win, SDL_Renderer *ren) {
    SDL_DestroyRenderer(ren);
    SDL_DestroyWindow(win);
        if (font != NULL) TTF_CloseFont(font);
    TTF_Quit();
    SDL_Quit();
}
void interface_update_title(SDL_Window *win, int collected, int total,
                            GameState state) {
    char title[100];
    if (state == WON)
        snprintf(title, sizeof(title), "The Smart Thief - VICTOIRE !");
    else if (state == LOST)
        snprintf(title, sizeof(title), "The Smart Thief - DEFAITE !");
    else
        snprintf(title, sizeof(title),
                 "The Smart Thief - Tresors : %d / %d", collected, total);
    SDL_SetWindowTitle(win, title);
}
void interface_draw_menu(SDL_Renderer *ren) {
    int w, h;
    SDL_GetRendererOutputSize(ren, &w, &h);
    (void)w;

    SDL_SetRenderDrawColor(ren, 20, 20, 40, 255);
    SDL_RenderClear(ren);

    SDL_Color gold  = {240, 200, 0, 255};
    SDL_Color white = {255, 255, 255, 255};
    SDL_Color grey  = {170, 170, 170, 255};

    draw_text_centered(ren, "THE SMART THIEF", h / 5, gold);
    draw_text_centered(ren, "Vole tous les trésors", h / 2 - 50, white);
    draw_text_centered(ren, "puis atteins la sortie", h / 2 - 15, white);
    draw_text_centered(ren, "sans te faire attraper !", h / 2 + 20, white);
    draw_text_centered(ren, "ZQSD ou flèches pour bouger", h / 2 + 80, grey);
    draw_text_centered(ren, "Entrée : jouer   Echap : quitter", h / 2 + 120, grey);

    SDL_RenderPresent(ren);
}