#ifndef __MAZE_H__
#define __MAZE_H__

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include <math.h>

typedef enum MazeTile
{
    EMPTY = 0,
    WALL  = 1
} MazeTile;

typedef struct Maze
{
    MazeTile* tiles;
    uint16_t width;
    uint16_t height;
    uint8_t bits;

    uint32_t* solution_tiles;
    uint32_t num_solution_tiles;
} Maze;

// Get an index for the tiles being accessed
inline uint32_t get_tile_idx(const Maze* maze, const uint16_t x, const uint16_t y)
{
    return (x << maze->bits) | y;
}

inline bool is_on_solution(const Maze* maze, const uint32_t tile_idx)
{
    for (uint32_t i = 0; i < maze->num_solution_tiles; ++i)
    {
        if (maze->solution_tiles[i] == tile_idx)
            return true;
    }

    return false;
}

int init_maze(Maze* maze, uint16_t width, uint16_t height);
int generate_maze(Maze* maze, int seed);

void print_maze(const Maze* maze);

#endif