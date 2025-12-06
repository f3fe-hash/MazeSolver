#include <stdio.h>
#include <stdlib.h>

#include "maze.h"

int compare_integers(const void* a, const void* b)
{
    return (*(int *)a - *(int *)b);
}

int main(int argc, char** argv)
{
    (void) argc;
    (void) argv;

    Maze* maze = (Maze *)malloc(sizeof(Maze));
    init_maze(maze, 16, 16);
    generate_maze(maze, 0);
    print_maze(maze);
    free(maze->tiles);
    free(maze);
    
    return 0;
}