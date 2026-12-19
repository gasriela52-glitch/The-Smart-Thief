#include "interface.h"
#include <stdio.h>

/* ================= POLICE ET TEXTE ================= */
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

enum { ALIGN_LEFT, ALIGN_CENTER, ALIGN_RIGHT };

/* x est le point d'ancrage : bord gauche, centre ou bord droit selon align */
static void draw_text(SDL_Renderer *ren, const char *text, int x, int y,
                      SDL_Color color, int align) {
    SDL_Surface *surf = TTF_RenderUTF8_Blended(font, text, color);
    if (surf == NULL) return;
    SDL_Texture *tex = SDL_CreateTextureFromSurface(ren, surf);

    SDL_Rect dst = { x, y, surf->w, surf->h };
    if (align == ALIGN_CENTER) dst.x = x - surf->w / 2;
    if (align == ALIGN_RIGHT)  dst.x = x - surf->w;
    SDL_RenderCopy(ren, tex, NULL, &dst);

    SDL_FreeSurface(surf);
    SDL_DestroyTexture(tex);
}

static void draw_text_centered(SDL_Renderer *ren, const char *text,
                               int y, SDL_Color color) {
    int w;
    SDL_GetRendererOutputSize(ren, &w, NULL);
    draw_text(ren, text, w / 2, y, color, ALIGN_CENTER);
}

/* ================= IMAGES (avec couleurs de secours) ================= */
typedef struct {
    SDL_Texture *wall, *floor, *treasure, *exit_closed, *exit_open, *thief, *guard;
} Images;

static Images img;   /* tous les pointeurs valent NULL au départ */

static SDL_Texture *load_image(SDL_Renderer *ren, const char *path) {
    SDL_Texture *tex = IMG_LoadTexture(ren, path);
    if (tex == NULL)
        SDL_Log("Image absente : %s (couleur de secours utilisée)", path);
    return tex;
}

static void load_images(SDL_Renderer *ren) {
    img.wall        = load_image(ren, "assets/images/wall.png");
    img.floor       = load_image(ren, "assets/images/floor.png");
    img.treasure    = load_image(ren, "assets/images/treasure.png");
    img.exit_closed = load_image(ren, "assets/images/exit_closed.png");
    img.exit_open   = load_image(ren, "assets/images/exit_open.png");
    img.thief       = load_image(ren, "assets/images/thief.png");
    img.guard       = load_image(ren, "assets/images/guard.png");
}

static void free_images(void) {
    SDL_Texture *all[7] = { img.wall, img.floor, img.treasure, img.exit_closed,
                            img.exit_open, img.thief, img.guard };
    for (int i = 0; i < 7; i++)
        if (all[i] != NULL) SDL_DestroyTexture(all[i]);
}

/* ================= PETITES FONCTIONS DE DESSIN ================= */

/* Carré dans une case (margin = marge intérieure en pixels).
   Les cases commencent sous la barre d'info, d'où HUD_HEIGHT. */
static void draw_square(SDL_Renderer *ren, int x, int y, int margin,
                        Uint8 r, Uint8 g, Uint8 b) {
    SDL_Rect rect;
    rect.x = x * TILE_SIZE + margin;
    rect.y = HUD_HEIGHT + y * TILE_SIZE + margin;
    rect.w = TILE_SIZE - 2 * margin;
    rect.h = TILE_SIZE - 2 * margin;
    SDL_SetRenderDrawColor(ren, r, g, b, 255);
    SDL_RenderFillRect(ren, &rect);
}

/* Rectangle en pixels, pour les détails des personnages */
static void fill_px(SDL_Renderer *ren, int x, int y, int w, int h,
                    Uint8 r, Uint8 g, Uint8 b) {
    SDL_Rect rect = { x, y, w, h };
    SDL_SetRenderDrawColor(ren, r, g, b, 255);
    SDL_RenderFillRect(ren, &rect);
}

/* Image si elle existe, sinon un carré de couleur de secours */
static void draw_tile(SDL_Renderer *ren, SDL_Texture *tex, int x, int y,
                      int fallback_margin, Uint8 r, Uint8 g, Uint8 b) {
    if (tex != NULL) {
        SDL_Rect dst = { x * TILE_SIZE, HUD_HEIGHT + y * TILE_SIZE,
                         TILE_SIZE, TILE_SIZE };
        SDL_RenderCopy(ren, tex, NULL, &dst);
    } else {
        draw_square(ren, x, y, fallback_margin, r, g, b);
    }
}

static void draw_floor(SDL_Renderer *ren, int x, int y) {
    if (img.floor != NULL) {
        draw_tile(ren, img.floor, x, y, 0, 0, 0, 0);
    } else {
        draw_square(ren, x, y, 0, 40, 36, 60);    /* trait de quadrillage */
        draw_square(ren, x, y, 1, 58, 52, 78);    /* dalle */
    }
}

static void draw_thief(SDL_Renderer *ren, int x, int y) {
    if (img.thief != NULL) {
        draw_tile(ren, img.thief, x, y, 0, 0, 0, 0);
        return;
    }
    int bx = x * TILE_SIZE;
    int by = HUD_HEIGHT + y * TILE_SIZE;
    draw_square(ren, x, y, 8, 40, 100, 230);                   /* corps bleu */
    fill_px(ren, bx + 12, by + 16, TILE_SIZE - 24, 10, 20, 20, 30);  /* masque */
    fill_px(ren, bx + 16, by + 19, 6, 4, 255, 255, 255);       /* yeux */
    fill_px(ren, bx + TILE_SIZE - 22, by + 19, 6, 4, 255, 255, 255);
}

static void draw_guard(SDL_Renderer *ren, int x, int y) {
    if (img.guard != NULL) {
        draw_tile(ren, img.guard, x, y, 0, 0, 0, 0);
        return;
    }
    int bx = x * TILE_SIZE;
    int by = HUD_HEIGHT + y * TILE_SIZE;
    draw_square(ren, x, y, 8, 210, 40, 40);                    /* corps rouge */
    fill_px(ren, bx + 8, by + 8, TILE_SIZE - 16, 10, 110, 20, 20);   /* casquette */
    fill_px(ren, bx + 16, by + 22, 6, 6, 255, 255, 255);       /* yeux */
    fill_px(ren, bx + TILE_SIZE - 22, by + 22, 6, 6, 255, 255, 255);
}

/* Barre d'info en haut : titre à gauche, compteur à droite */
static void draw_hud(SDL_Renderer *ren, int collected, int total) {
    int w;
    SDL_GetRendererOutputSize(ren, &w, NULL);
    SDL_Color gold  = {240, 200, 0, 255};
    SDL_Color white = {255, 255, 255, 255};

    fill_px(ren, 0, 0, w, HUD_HEIGHT, 25, 28, 60);               /* fond de la barre */
    fill_px(ren, 0, HUD_HEIGHT - 3, w, 3, 240, 200, 0);          /* filet doré */

    draw_text(ren, "THE SMART THIEF", 16, 12, gold, ALIGN_LEFT);
    char buf[40];
    snprintf(buf, sizeof(buf), "Trésors : %d / %d", collected, total);
    draw_text(ren, buf, w - 16, 12, white, ALIGN_RIGHT);
}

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
                            cols * TILE_SIZE, rows * TILE_SIZE + HUD_HEIGHT, 0);
    if (*win == NULL) {
        SDL_Log("Erreur fenêtre : %s", SDL_GetError());
        return 0;
    }
    SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, "0");   /* pixel-art net, sans flou */
    *ren = SDL_CreateRenderer(*win, -1, SDL_RENDERER_ACCELERATED);
    if (*ren == NULL) {
        SDL_Log("Erreur renderer : %s", SDL_GetError());
        return 0;
    }
    IMG_Init(IMG_INIT_PNG);
    load_images(*ren);
    return 1;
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

void interface_draw(SDL_Renderer *ren, const Map *m, const Thief *t,
                    const Guard *g, GameState state, int total_treasures) {
    /* fond bleu nuit */
    SDL_SetRenderDrawColor(ren, 15, 18, 40, 255);
    SDL_RenderClear(ren);

    int exit_open = (map_count_treasures(m) == 0);

    /* les cases */
    for (int y = 0; y < m->rows; y++) {
        for (int x = 0; x < m->cols; x++) {
            int tile = m->tiles[y][x];
            if (tile == WALL) {
                draw_tile(ren, img.wall, x, y, 0, 28, 30, 58);
            } else {
                draw_floor(ren, x, y);
                if (tile == TREASURE)
                    draw_tile(ren, img.treasure, x, y, 16, 240, 200, 0);
                if (tile == EXIT) {
                    SDL_Texture *tex = exit_open ? img.exit_open : img.exit_closed;
                    if (exit_open) draw_tile(ren, tex, x, y, 0,   0, 170,  60);
                    else           draw_tile(ren, tex, x, y, 0, 120,  30,  30);
                }
            }
        }
    }

    /* les personnages par-dessus */
    draw_thief(ren, t->pos.x, t->pos.y);
    draw_guard(ren, g->pos.x, g->pos.y);

    /* barre d'info, puis message de fin éventuel */
    draw_hud(ren, t->treasures_collected, total_treasures);
    draw_end_overlay(ren, state);

    SDL_RenderPresent(ren);
}

void interface_quit(SDL_Window *win, SDL_Renderer *ren) {
    free_images();
    IMG_Quit();
    if (font != NULL) TTF_CloseFont(font);
    TTF_Quit();
    SDL_DestroyRenderer(ren);
    SDL_DestroyWindow(win);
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
void interface_draw_menu(SDL_Renderer *ren, int selected, const char *difficulty_name) {
    int w, h;
    SDL_GetRendererOutputSize(ren, &w, &h);

    SDL_Color gold  = {240, 200, 0, 255};
    SDL_Color white = {255, 255, 255, 255};
    SDL_Color grey  = {160, 165, 200, 255};

    SDL_SetRenderDrawColor(ren, 15, 18, 40, 255);
    SDL_RenderClear(ren);

    /* titre */
    draw_text_centered(ren, "THE SMART THIEF", h / 8, gold);
    draw_text_centered(ren, "Vole les trésors, évite le gardien", h / 8 + 45, grey);

    /* petite scène de poursuite : gardien -> voleur -> trésor */
    int cx = (w / TILE_SIZE) / 2;
    draw_guard(ren, cx - 3, 3);
    draw_thief(ren, cx - 1, 3);
    draw_tile(ren, img.treasure, cx + 1, 3, 16, 240, 200, 0);

    /* les 3 lignes du menu */
    char diff[60];
    snprintf(diff, sizeof(diff), "Difficulté :  < %s >", difficulty_name);
    const char *items[3] = { "Jouer", diff, "Quitter" };

    for (int i = 0; i < 3; i++) {
        int y = h / 2 + 30 + i * 50;
        if (i == selected) {
            fill_px(ren, w / 2 - 190, y - 4, 380, 40, 50, 55, 110);   /* surbrillance */
            draw_text_centered(ren, items[i], y, gold);
        } else {
            draw_text_centered(ren, items[i], y, white);
        }
    }

    /* aide en bas */
    draw_text_centered(ren, "Haut / Bas : choisir", h - 80, grey);
    draw_text_centered(ren, "Gauche / Droite : changer   Entrée : valider", h - 50, grey);

    SDL_RenderPresent(ren);
}