#ifndef MAP_H
#define MAP_H

#define MAP_ROWS 11
#define MAP_COLS 15

typedef enum { FLOOR = 0, WALL = 1, TREASURE = 2, EXIT = 3 } TileType;

typedef struct {
    int x;  /* colonne */
    int y;  /* ligne   */
} Position;

typedef struct {
    int tiles[MAP_ROWS][MAP_COLS];
    int rows;
    int cols;
} Map;

void map_init(Map *m);
int  map_is_walkable(const Map *m, int x, int y);
int  map_count_treasures(const Map *m);
int  map_take_treasure(Map *m, int x, int y);
int map_distance(const Map *m, Position from, Position to);

#endif