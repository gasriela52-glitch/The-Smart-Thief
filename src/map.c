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

static const int DIR_X[4] = { 0, 0, -1, 1 };
static const int DIR_Y[4] = { -1, 1, 0, 0 };

/* Nombre minimum de pas pour aller de "from" à "to" en contournant les murs.
   Retourne 999 si aucun chemin n'existe. */
int map_distance(const Map *m, Position from, Position to) {
    int dist[MAP_ROWS][MAP_COLS];
    Position queue[MAP_ROWS * MAP_COLS];
    int head = 0, tail = 0;

    for (int y = 0; y < MAP_ROWS; y++)
        for (int x = 0; x < MAP_COLS; x++)
            dist[y][x] = -1;                 /* -1 = pas encore visitée */

    dist[from.y][from.x] = 0;
    queue[tail++] = from;

    while (head < tail) {
        Position p = queue[head++];          /* on prend la case la plus ancienne */
        if (p.x == to.x && p.y == to.y)
            return dist[p.y][p.x];

        for (int d = 0; d < 4; d++) {
            int nx = p.x + DIR_X[d];
            int ny = p.y + DIR_Y[d];
            if (map_is_walkable(m, nx, ny) && dist[ny][nx] == -1) {
                dist[ny][nx] = dist[p.y][p.x] + 1;
                Position np;
                np.x = nx;
                np.y = ny;
                queue[tail++] = np;
            }
        }
    }
    return 999;
}