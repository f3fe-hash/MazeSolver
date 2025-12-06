#include "maze.h"

int init_maze(Maze* maze, uint16_t width, uint16_t height)
{
    maze->width  = width;
    maze->height = height;
    float bits   = log2(width > height ? width : height);

    // If it is a fraction, round up to an integer
    if ((int)bits != bits)
        bits = (int)bits + 1;
    maze->bits = bits;

    // Alloc tiles
    maze->tiles = (MazeTile *)calloc(width * height, sizeof(MazeTile));

    // Allocate the solution
    maze->solution                 = (MazeSolution *)malloc(sizeof(MazeSolution));
    maze->solution->solution_tiles = (uint32_t *)calloc(128, sizeof(MazeTile));
    maze->solution->num_solution_tiles = 0;

    return 0;
}

int free_maze(Maze* maze)
{
    free(maze->tiles);
    free(maze->solution->solution_tiles);
    free(maze->solution);
    free(maze);
    return 0;
}

static const int dir[4][2] = {
    { 0, -1 },  // up
    { 1,  0 },  // right
    { 0,  1 },  // down
    { -1, 0 }   // left
};

static inline void shuffle(int* a, int n)
{
    for (int i = n - 1; i > 0; i--)
    {
        int j = rand() % (i + 1);
        int t = a[i];
        a[i] = a[j];
        a[j] = t;
    }
}

static inline void carve_maze(int x, int y, int w, int h, Maze* maze)
{
    int dirs[4] = {0, 1, 2, 3};
    shuffle(dirs, 4);

    for (int i = 0; i < 4; i++)
    {
        int d = dirs[i];

        int nx = x + dir[d][0] * 2;
        int ny = y + dir[d][1] * 2;

        if (nx <= 0 || ny <= 0 || nx >= w-1 || ny >= h-1)
            continue;

        if (maze->tiles[get_tile_idx(maze, nx, ny)] == 1)  // still a wall
        {
            // carve through wall
            int wx = x + dir[d][0];
            int wy = y + dir[d][1];

            maze->tiles[get_tile_idx(maze, wx, wy)] = EMPTY;
            maze->tiles[get_tile_idx(maze, nx, ny)] = EMPTY;

            carve_maze(nx, ny, w, h, maze);
        }
    }
}

int generate_maze(Maze* maze, int seed)
{
    // Set seed
    srand(seed);
    
    // Fill with walls
    for (uint16_t x = 0; x < maze->width; ++x)
    {
        for (uint16_t y = 0; y < maze->height; ++y)
        {
            const uint32_t tile_idx = get_tile_idx(maze, x, y);
            if (x < maze->width - 1 && y < maze->height - 1) // Fix double boarder
                maze->tiles[tile_idx] = WALL;
            else
                maze->tiles[tile_idx] = EMPTY;
        }
    }
    
    int start_x = 1;
    int start_y = 1;
    
    maze->tiles[get_tile_idx(maze, start_x, start_y)] = EMPTY;
    carve_maze(start_x, start_y, maze->width, maze->height, maze);
    return 0;
}

void print_maze(const Maze* maze)
{
    // Don't print double boarder (-1)
    for (uint16_t y = 0; y < maze->height - 1; ++y)
    {
        for (uint16_t x = 0; x < maze->width - 1; ++x)
        {
            const uint32_t i = get_tile_idx(maze, x, y);

            if (maze->tiles[i] == WALL)
                printf("\033[41m  ");  // Red background
            else if ((x == 1 && y == 1) || (x == maze->width - 3 && y == maze->height - 3))
                printf("\033[44m  ");  // Blue background
            else if (is_on_solution(maze, i))
                printf("\033[43m  ");  // Yellow background
            else
                printf("\033[42m  ");  // Green background
        }
        printf("\033[0m\n");
    }
}
