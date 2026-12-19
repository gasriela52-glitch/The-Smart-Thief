#include <stdio.h>
#include "interface.h"

/* =====================================================================
   THEME "ECRAN D'ARCADE" : écran prune, grille rose, texte crème,
   titres en dégradé jaune -> orange, cadre bleu-violet.
   Toutes les couleurs sont regroupées ici.
   ===================================================================== */
#define SCR_R 50
#define SCR_G 28
#define SCR_B 68                        /* couleur de l'écran (prune)       */

#define CRT_MARGIN  36                  /* épaisseur du cadre autour de l'écran */
#define CRT_RADIUS  36                  /* arrondi des coins de l'écran     */

static const SDL_Color C_CREAM  = {255, 236, 190, 255};   /* textes        */
static const SDL_Color C_ORANGE = {255, 150,  30, 255};   /* valeurs       */
static const SDL_Color C_YELLOW = {255, 225,  80, 255};   /* haut du dégradé */
static const SDL_Color C_SHADOW = {110,  35,  20, 255};   /* ombre du titre  */
static const SDL_Color C_RED    = {255,  70,  40, 255};   /* bas : défaite   */
static const SDL_Color C_GREEN  = { 60, 220, 140, 255};   /* bas : victoire  */

/* ================= POLICES ================= */
static TTF_Font *font      = NULL;   /* texte normal      */
static TTF_Font *font_huge = NULL;   /* grands titres (x3) */
static TTF_Font *font_tiny = NULL;   /* alphabet décoratif (/2) */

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
    font_huge = TTF_OpenFont(font_path, size * 3);
    if (font_huge == NULL) font_huge = font;        /* secours : même police */
    font_tiny = TTF_OpenFont(font_path, size / 2);
    if (font_tiny == NULL) font_tiny = font;
    return 1;
}

enum { ALIGN_LEFT, ALIGN_CENTER, ALIGN_RIGHT };

/* x est le point d'ancrage : bord gauche, centre ou bord droit selon align */
static void draw_text(SDL_Renderer *ren, TTF_Font *f, const char *text, int x, int y,
                      SDL_Color color, int align) {
    SDL_Surface *surf = TTF_RenderUTF8_Blended(f, text, color);
    if (surf == NULL) return;
    SDL_Texture *tex = SDL_CreateTextureFromSurface(ren, surf);

    SDL_Rect dst = { x, y, surf->w, surf->h };
    if (align == ALIGN_CENTER) dst.x = x - surf->w / 2;
    if (align == ALIGN_RIGHT)  dst.x = x - surf->w;
    SDL_RenderCopy(ren, tex, NULL, &dst);

    SDL_FreeSurface(surf);
    SDL_DestroyTexture(tex);
}

static void draw_text_centered(SDL_Renderer *ren, TTF_Font *f, const char *text,
                               int y, SDL_Color color) {
    int w;
    SDL_GetRendererOutputSize(ren, &w, NULL);
    draw_text(ren, f, text, w / 2, y, color, ALIGN_CENTER);
}

/* Titre d'arcade : ombre + texte dégradé (haut -> bas) en bandes de 2 pixels.
   Astuce : on dessine le texte en blanc, puis on le "teinte" bande par bande
   avec SDL_SetTextureColorMod. */
static void draw_title_line(SDL_Renderer *ren, const char *text, int y,
                            SDL_Color top, SDL_Color bottom) {
    int w;
    SDL_GetRendererOutputSize(ren, &w, NULL);
    int cx = w / 2;

    draw_text(ren, font_huge, text, cx + 4, y + 4, C_SHADOW, ALIGN_CENTER);   /* ombre */

    SDL_Color white = {255, 255, 255, 255};
    SDL_Surface *surf = TTF_RenderUTF8_Blended(font_huge, text, white);
    if (surf == NULL) return;
    SDL_Texture *tex = SDL_CreateTextureFromSurface(ren, surf);
    int tw = surf->w, th = surf->h;
    SDL_FreeSurface(surf);
    if (tex == NULL) return;

    for (int row = 0; row < th; row += 2) {
        int strip = (row + 2 <= th) ? 2 : th - row;
        Uint8 r = (Uint8)(top.r + (bottom.r - top.r) * row / th);
        Uint8 g = (Uint8)(top.g + (bottom.g - top.g) * row / th);
        Uint8 b = (Uint8)(top.b + (bottom.b - top.b) * row / th);
        SDL_SetTextureColorMod(tex, r, g, b);
        SDL_Rect src = { 0, row, tw, strip };
        SDL_Rect dst = { cx - tw / 2, y + row, tw, strip };
        SDL_RenderCopy(ren, tex, &src, &dst);
    }
    SDL_DestroyTexture(tex);
}

/* Copie un texte en MAJUSCULES (lettres simples a-z seulement) */
static void to_upper(char *dst, size_t n, const char *src) {
    size_t i = 0;
    for (; src[i] != '\0' && i + 1 < n; i++)
        dst[i] = (src[i] >= 'a' && src[i] <= 'z') ? (char)(src[i] - 32) : src[i];
    dst[i] = '\0';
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

/* Rectangle en pixels */
static void fill_px(SDL_Renderer *ren, int x, int y, int w, int h,
                    Uint8 r, Uint8 g, Uint8 b) {
    SDL_Rect rect = { x, y, w, h };
    SDL_SetRenderDrawColor(ren, r, g, b, 255);
    SDL_RenderFillRect(ren, &rect);
}

/* Carré dans une case (margin = marge intérieure en pixels).
   Les cases commencent sous la barre d'info, d'où HUD_HEIGHT. */
static void draw_square(SDL_Renderer *ren, int x, int y, int margin,
                        Uint8 r, Uint8 g, Uint8 b) {
    fill_px(ren, x * TILE_SIZE + margin, HUD_HEIGHT + y * TILE_SIZE + margin,
            TILE_SIZE - 2 * margin, TILE_SIZE - 2 * margin, r, g, b);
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
        draw_square(ren, x, y, 0, 92, 44, 100);   /* trait de grille */
        draw_square(ren, x, y, 1, 50, 28, 68);    /* dalle prune */
    }
}

/* Sprite à une position en PIXELS et à une taille choisie (pour les menus) */
static void sprite_px(SDL_Renderer *ren, SDL_Texture *tex, int px, int py, int size,
                      Uint8 r, Uint8 g, Uint8 b) {
    if (tex != NULL) {
        SDL_Rect dst = { px, py, size, size };
        SDL_RenderCopy(ren, tex, NULL, &dst);
    } else {
        fill_px(ren, px + size / 6, py + size / 6, size - size / 3, size - size / 3, r, g, b);
    }
}
static void thief_px(SDL_Renderer *ren, int px, int py, int size) {
    sprite_px(ren, img.thief, px, py, size, 70, 110, 235);
}
static void guard_px(SDL_Renderer *ren, int px, int py, int size) {
    sprite_px(ren, img.guard, px, py, size, 226, 70, 200);
}
static void treasure_px(SDL_Renderer *ren, int px, int py, int size) {
    sprite_px(ren, img.treasure, px, py, size, 255, 222, 60);
}

static void draw_thief(SDL_Renderer *ren, int x, int y) {
    thief_px(ren, x * TILE_SIZE, HUD_HEIGHT + y * TILE_SIZE, TILE_SIZE);
}
static void draw_guard(SDL_Renderer *ren, int x, int y) {
    guard_px(ren, x * TILE_SIZE, HUD_HEIGHT + y * TILE_SIZE, TILE_SIZE);
}

/* ================= DECOR "ECRAN D'ARCADE" ================= */

/* Rectangle aux coins arrondis (on le dessine ligne par ligne) */
static void fill_round_rect(SDL_Renderer *ren, int x, int y, int w, int h, int r,
                            Uint8 cr, Uint8 cg, Uint8 cb) {
    for (int row = 0; row < h; row++) {
        int inset = 0;
        int dy = -1;
        if (row < r)          dy = r - row;               /* coin du haut */
        else if (row >= h - r) dy = row - (h - r) + 1;    /* coin du bas  */
        if (dy > 0)
            while ((r - inset) * (r - inset) + dy * dy > r * r) inset++;
        fill_px(ren, x + inset, y + row, w - 2 * inset, 1, cr, cg, cb);
    }
}

/* Cadre bleu-violet + écran prune + grille rose + léger reflet */
static void draw_crt_screen(SDL_Renderer *ren, int w, int h) {
    int m = CRT_MARGIN;

    /* le cadre : 4 trapèzes de teintes différentes (effet de perspective) */
    fill_px(ren, 0, 0, w, h, 50, 50, 120);
    for (int i = 0; i < m; i++) {
        fill_px(ren, i, i,         w - 2 * i, 1, 62, 64, 140);     /* haut   */
        fill_px(ren, i, h - 1 - i, w - 2 * i, 1, 94, 94, 184);     /* bas    */
        fill_px(ren, i,         i, 1, h - 2 * i, 78, 78, 166);     /* gauche */
        fill_px(ren, w - 1 - i, i, 1, h - 2 * i, 78, 78, 166);     /* droite */
    }

    /* l'écran */
    fill_round_rect(ren, m, m, w - 2 * m, h - 2 * m, CRT_RADIUS, SCR_R, SCR_G, SCR_B);

    /* la grille (limitée à l'intérieur de l'écran) */
    SDL_Rect clip = { m + 12, m + 12, w - 2 * m - 24, h - 2 * m - 24 };
    SDL_RenderSetClipRect(ren, &clip);
    SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_BLEND);
    SDL_SetRenderDrawColor(ren, 220, 80, 190, 38);
    for (int x = m; x < w - m; x += 36) SDL_RenderDrawLine(ren, x, m, x, h - m);
    for (int y = m; y < h - m; y += 36) SDL_RenderDrawLine(ren, m, y, w - m, y);
    SDL_RenderSetClipRect(ren, NULL);

    /* reflet de la vitre */
    SDL_SetRenderDrawColor(ren, 255, 255, 255, 16);
    SDL_Rect glare = { m + 30, m + 10, (w - 2 * m) / 2, 6 };
    SDL_RenderFillRect(ren, &glare);
    SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_NONE);
}

/* Petit cœur pixel (7 x 6 "pixels" agrandis). filled = 0 -> cœur vide */
static void draw_heart(SDL_Renderer *ren, int x, int y, int s, int filled) {
    static const char *shape[6] = {
        ".XX.XX.",
        "XXXXXXX",
        "XXXXXXX",
        ".XXXXX.",
        "..XXX..",
        "...X..."
    };
    for (int r = 0; r < 6; r++)
        for (int c = 0; c < 7; c++) {
            if (shape[r][c] != 'X') continue;
            if (filled) {
                int shine = (r == 0 && c == 1) || (r == 1 && c == 1);
                if (shine) fill_px(ren, x + c * s, y + r * s, s, s, 255, 205, 110);
                else       fill_px(ren, x + c * s, y + r * s, s, s, 255, 150, 30);
            } else {
                fill_px(ren, x + c * s, y + r * s, s, s, 88, 56, 96);
            }
        }
}

static void draw_hearts(SDL_Renderer *ren, int right, int y, int count, int filled) {
    int s = 4, gap = 8, wh = 7 * s;
    int x = right - (count * wh + (count - 1) * gap);
    for (int i = 0; i < count; i++)
        draw_heart(ren, x + i * (wh + gap), y, s, i < filled);
}

/* Curseur "◄" orange (la police n'a pas ce symbole : on le dessine) */
static void draw_cursor(SDL_Renderer *ren, int x, int cy) {
    for (int i = 0; i < 5; i++) {
        int hh = 4 + i * 4;
        fill_px(ren, x + i * 4, cy - hh / 2, 4, hh, 255, 150, 30);
    }
}

/* ================= ECRANS ================= */

/* Barre d'info en haut : titre à gauche, compteur à droite */
static void draw_hud(SDL_Renderer *ren, int collected, int total) {
    int w;
    SDL_GetRendererOutputSize(ren, &w, NULL);

    fill_px(ren, 0, 0, w, HUD_HEIGHT, 30, 16, 42);                /* fond de la barre */
    fill_px(ren, 0, HUD_HEIGHT - 4, w, 4, 255, 150, 30);          /* filet orange */

    int ty = (HUD_HEIGHT - 4 - 16) / 2;                           /* texte centré en hauteur */
    draw_text(ren, font, "THE SMART THIEF", 16, ty, C_ORANGE, ALIGN_LEFT);
    char buf[40];
    snprintf(buf, sizeof(buf), "TRESORS : %d / %d", collected, total);
    draw_text(ren, font, buf, w - 16, ty, C_CREAM, ALIGN_RIGHT);
}

/* Ecran de fin (victoire ou défaite) : style "GAME OVER" d'arcade */
static void draw_end_screen(SDL_Renderer *ren, GameState state, int collected, int total) {
    int w, h;
    SDL_GetRendererOutputSize(ren, &w, &h);
    int left  = CRT_MARGIN + 28;
    int right = w - CRT_MARGIN - 28;
    int won   = (state == WON);

    draw_crt_screen(ren, w, h);

    /* en haut : score à gauche, cœurs à droite (pleins si victoire, vides sinon) */
    char buf[40];
    snprintf(buf, sizeof(buf), "%02d / %02d", collected, total);
    draw_text(ren, font, "TRESORS", left, 58, C_CREAM, ALIGN_LEFT);
    draw_text(ren, font, buf, left, 80, C_ORANGE, ALIGN_LEFT);
    draw_hearts(ren, right, 58, 5, won ? 5 : 0);

    /* gros titre en dégradé */
    if (won) draw_title_line(ren, "VICTOIRE !", 130, C_YELLOW, C_GREEN);
    else     draw_title_line(ren, "GAME OVER",  130, C_YELLOW, C_RED);

    draw_text_centered(ren, font,
                       won ? "TU AS VOLE TOUS LES TRESORS" : "LE GARDIEN T'A ATTRAPE",
                       204, C_CREAM);

    /* les personnages en grand (96 px = 2 x la taille d'une case) */
    int cx = w / 2;
    if (won) {
        thief_px(ren, cx - 108, 250, 96);
        treasure_px(ren, cx + 12, 250, 96);
    } else {
        guard_px(ren, cx - 108, 250, 96);
        thief_px(ren, cx + 12, 250, 96);
    }

    /* texte clignotant, comme "PRESS ANY BUTTON TO CONTINUE..." */
    if ((SDL_GetTicks() / 500) % 2 == 0)
        draw_text_centered(ren, font, "APPUIE SUR R POUR REJOUER", 394, C_CREAM);
    draw_text_centered(ren, font, "M : MENU   ECHAP : QUITTER", 428, C_CREAM);

    /* décor du bas : crédit + alphabet en tout petit */
    draw_text(ren, font, "CREDIT 1", right, 484, C_CREAM, ALIGN_RIGHT);
    draw_text_centered(ren, font_tiny,
                       "A B C D E F G H I J K L M N O P Q R S T U V W X Y Z 0 1 2 3 4 5 6 7 8 9",
                       514, C_ORANGE);
}

/* ================= FONCTIONS PUBLIQUES ================= */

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

void interface_draw(SDL_Renderer *ren, const Map *m, const Thief *t,
                    const Guard *g, GameState state, int total_treasures) {
    /* victoire / défaite : écran d'arcade plein écran à la place du jeu */
    if (state == WON || state == LOST) {
        draw_end_screen(ren, state, t->treasures_collected, total_treasures);
        SDL_RenderPresent(ren);
        return;
    }

    /* fond prune */
    SDL_SetRenderDrawColor(ren, SCR_R, SCR_G, SCR_B, 255);
    SDL_RenderClear(ren);

    int exit_open = (map_count_treasures(m) == 0);

    /* les cases */
    for (int y = 0; y < m->rows; y++) {
        for (int x = 0; x < m->cols; x++) {
            int tile = m->tiles[y][x];
            if (tile == WALL) {
                draw_tile(ren, img.wall, x, y, 0, 94, 94, 186);
            } else {
                draw_floor(ren, x, y);
                if (tile == TREASURE)
                    draw_tile(ren, img.treasure, x, y, 16, 255, 222, 60);
                if (tile == EXIT) {
                    if (exit_open) draw_tile(ren, img.exit_open,   x, y, 0,  40, 170, 235);
                    else           draw_tile(ren, img.exit_closed, x, y, 0,  50,  48, 122);
                }
            }
        }
    }

    /* les personnages par-dessus */
    draw_thief(ren, t->pos.x, t->pos.y);
    draw_guard(ren, g->pos.x, g->pos.y);

    /* barre d'info */
    draw_hud(ren, t->treasures_collected, total_treasures);

    SDL_RenderPresent(ren);
}

void interface_draw_menu(SDL_Renderer *ren, int selected, const char *difficulty_name) {
    int w, h;
    SDL_GetRendererOutputSize(ren, &w, &h);
    int left  = CRT_MARGIN + 28;
    int right = w - CRT_MARGIN - 28;
    int cx    = w / 2;

    draw_crt_screen(ren, w, h);

    /* en haut : niveau à gauche, cœurs à droite */
    char level[40];
    to_upper(level, sizeof(level), difficulty_name);
    draw_text(ren, font, "NIVEAU", left, 58, C_CREAM, ALIGN_LEFT);
    draw_text(ren, font, level, left, 80, C_ORANGE, ALIGN_LEFT);
    draw_hearts(ren, right, 58, 5, 5);

    /* gros titre en dégradé, sur deux lignes */
    draw_title_line(ren, "THE SMART", 116, C_YELLOW, C_ORANGE);
    draw_title_line(ren, "THIEF",     168, C_YELLOW, C_ORANGE);

    /* petite scène de poursuite : gardien -> voleur -> trésor */
    guard_px(ren, cx - 84, 232, 48);
    thief_px(ren, cx - 24, 232, 48);
    treasure_px(ren, cx + 36, 232, 48);

    draw_text_centered(ren, font, "ES-TU PRET ?", 300, C_CREAM);

    /* les 3 lignes du menu : la ligne choisie est orange avec le curseur */
    char diff[60];
    snprintf(diff, sizeof(diff), "DIFFICULTE : < %s >", level);
    const char *items[3] = { "JOUER", diff, "QUITTER" };

    for (int i = 0; i < 3; i++) {
        int y = 340 + i * 40;
        if (i == selected) {
            int tw = 0;
            TTF_SizeUTF8(font, items[i], &tw, NULL);
            draw_text_centered(ren, font, items[i], y, C_ORANGE);
            draw_cursor(ren, cx + tw / 2 + 14, y + 8);
        } else {
            draw_text_centered(ren, font, items[i], y, C_CREAM);
        }
    }

    /* aide en bas */
    draw_text_centered(ren, font, "HAUT / BAS : CHOISIR", 462, C_CREAM);
    draw_text_centered(ren, font, "GAUCHE / DROITE : NIVEAU", 486, C_CREAM);
    draw_text_centered(ren, font, "ENTREE : VALIDER", 510, C_CREAM);
    draw_text(ren, font, "CREDIT 1", right, 510, C_ORANGE, ALIGN_RIGHT);

    SDL_RenderPresent(ren);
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

void interface_quit(SDL_Window *win, SDL_Renderer *ren) {
    free_images();
    IMG_Quit();
    if (font_tiny != NULL && font_tiny != font) TTF_CloseFont(font_tiny);
    if (font_huge != NULL && font_huge != font) TTF_CloseFont(font_huge);
    if (font != NULL) TTF_CloseFont(font);
    TTF_Quit();
    SDL_DestroyRenderer(ren);
    SDL_DestroyWindow(win);
    SDL_Quit();
}