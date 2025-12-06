#include <stdio.h>
#include <stdlib.h>

#include "maze.h"
#include "solver.h"

#define MAZE_WIDTH  32
#define MAZE_HEIGHT 32
#define MAZE_SEED   96

int main(int argc, char** argv)
{
    (void) argc;
    (void) argv;

    Maze* maze = (Maze *)malloc(sizeof(Maze));
    init_maze(maze, MAZE_WIDTH, MAZE_HEIGHT);
    generate_maze(maze, MAZE_SEED);
    maze->solution = solve_maze(maze);
    print_maze(maze);

    free_maze(maze);
    return 0;
}