#include "map.h"

void map_init(Map *m) {
    int model[MAP_ROWS][MAP_COLS] = {
        {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
        {1,0,0,0,0,0,1,0,0,0,0,0,0,2,1},
        {1,0,1,1,1,0,1,0,1,1,1,1,0,1,1},
        {1,0,1,2,0,0,0,0,0,0,0,1,0,0,1},
        {1,0,1,0,1,1,1,1,1,1,0,1,1,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,1,1,0,1,0,1,1,1,0,1,1,1,0,1},
        {1,2,0,0,1,0,0,0,1,0,0,0,0,0,1},
        {1,0,1,1,1,1,1,0,1,1,1,1,1,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,3,1},
        {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1}
    };
    m->rows = MAP_ROWS;
    m->cols = MAP_COLS;
    for (int y = 0; y < MAP_ROWS; y++)
        for (int x = 0; x < MAP_COLS; x++)
            m->tiles[y][x] = model[y][x];
}

int map_is_walkable(const Map *m, int x, int y) {
    if (x < 0 || x >= m->cols || y < 0 || y >= m->rows)
        return 0;                       /* hors de la carte */
    return m->tiles[y][x] != WALL;      /* tout sauf un mur */
}

int map_count_treasures(const Map *m) {
    int count = 0;
    for (int y = 0; y < m->rows; y++)
        for (int x = 0; x < m->cols; x++)
            if (m->tiles[y][x] == TREASURE)
                count++;
    return count;
}

/* Retourne 1 si un trésor était là (et le retire), sinon 0 */
int map_take_treasure(Map *m, int x, int y) {
    if (m->tiles[y][x] == TREASURE) {
        m->tiles[y][x] = FLOOR;
        return 1;
    }
    return 0;
}