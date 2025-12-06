#include <stdio.h>
#include <stdlib.h>

#include "maze.h"
#include "solver.h"

#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAZE_WIDTH  32
#define MAZE_HEIGHT 32
#define MAZE_SEED   96

int main(int argc, char** argv)
{
    (void) argc;
    (void) argv;

    Maze* maze = NULL;
    char line[256];

    printf("MazeSolver console. Type 'help' for commands.\n");

    while (1)
    {
        printf("> ");
        fflush(stdout);

        if (!fgets(line, sizeof(line), stdin))
            break; // EOF

        // trim leading whitespace
        char* p = line;
        while (isspace((unsigned char)*p)) ++p;
        if (*p == '\0' || *p == '\n')
            continue;

        // tokenise
        char* cmd = strtok(p, " \t\n");
        if (!cmd)
            continue;

        if (strcmp(cmd, "help") == 0)
        {
            printf("Commands:\n");
            printf("  maze WxH [seed]  - create a new maze with width W and height H (e.g. 64x64). Optional seed integer.\n");
            printf("  solve            - solve the current maze and print with solution highlighted.\n");
            printf("  print            - print the current maze (without solving).\n");
            printf("  quit | exit      - exit the program.\n");
            continue;
        }

        if (strcmp(cmd, "maze") == 0)
        {
            char* size_tok = strtok(NULL, " \t\n");
            char* seed_tok = strtok(NULL, " \t\n");

            if (!size_tok)
            {
                printf("Usage: maze WxH [seed]\n");
                continue;
            }

            int w = 0, h = 0;
            if (sscanf(size_tok, "%dx%d", &w, &h) != 2 || w <= 0 || h <= 0)
            {
                printf("Invalid size. Use e.g. 64x64\n");
                continue;
            }

            int seed = (seed_tok ? atoi(seed_tok) : (int)time(NULL));

            // free previous maze if present
            if (maze)
            {
                free_maze(maze);
                maze = NULL;
            }

            maze = (Maze*)malloc(sizeof(Maze));
            if (!maze)
            {
                fprintf(stderr, "Allocation failed\n");
                return 1;
            }

            init_maze(maze, (uint16_t)w, (uint16_t)h);
            generate_maze(maze, seed);
            print_maze(maze);
            continue;
        }

        if (strcmp(cmd, "solve") == 0)
        {
            if (!maze)
            {
                printf("No maze created. Use 'maze WxH [seed]' first.\n");
                continue;
            }

            // free any previously stored solution to avoid leaks
            if (maze->solution)
            {
                if (maze->solution->solution_tiles)
                    free(maze->solution->solution_tiles);
                free(maze->solution);
                maze->solution = NULL;
            }

            maze->solution = solve_maze(maze);
            print_maze(maze);
            continue;
        }

        if (strcmp(cmd, "print") == 0)
        {
            if (!maze)
            {
                printf("No maze created. Use 'maze WxH [seed]' first.\n");
                continue;
            }
            print_maze(maze);
            continue;
        }

        if (strcmp(cmd, "quit") == 0 || strcmp(cmd, "exit") == 0)
        {
            break;
        }

        printf("Unknown command '%s'. Type 'help' for commands.\n", cmd);
    }

    if (maze)
        free_maze(maze);

    return 0;
}