#include <stdio.h>
#include "map.h"
#include "thief.h"
#include "guard.h"

static void print_game(const Map *m, const Thief *t, const Guard *g) {
    for (int y = 0; y < m->rows; y++) {
        for (int x = 0; x < m->cols; x++) {
            char c = '.';
            if (m->tiles[y][x] == WALL)     c = '#';
            if (m->tiles[y][x] == TREASURE) c = '$';
            if (m->tiles[y][x] == EXIT)     c = 'E';
            if (t->pos.x == x && t->pos.y == y) c = 'T';
            if (g->pos.x == x && g->pos.y == y) c = 'G';
            printf("%c ", c);
        }
        printf("\n");
    }
    printf("Trésors : %d / %d\n", t->treasures_collected,
           t->treasures_collected + map_count_treasures(m));
}

int main(void) {
    Map map;  Thief thief;  Guard guard;
    map_init(&map);
    thief_init(&thief, 1, 1);
    guard_init(&guard, 5, 1);

    char key;
    while (1) {
        print_game(&map, &thief, &guard);
        printf("Move (z/q/s/d, x = quitter) : ");
        scanf(" %c", &key);
        if (key == 'x') break;

        if (key == 'z') thief_move(&thief, &map, 0, -1);
        if (key == 's') thief_move(&thief, &map, 0,  1);
        if (key == 'q') thief_move(&thief, &map, -1, 0);
        if (key == 'd') thief_move(&thief, &map,  1, 0);

        if (map_take_treasure(&map, thief.pos.x, thief.pos.y))
            thief.treasures_collected++;

        guard_move_towards(&guard, &map, thief.pos);

        if (guard.pos.x == thief.pos.x && guard.pos.y == thief.pos.y) {
            print_game(&map, &thief, &guard);
            printf("Capturé ! Défaite.\n");
            break;
        }
    }
    return 0;
}