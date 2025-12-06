#include "solver.h"

static const int dir[4][2] = {
    { 0, -1 },  // up
    { 1,  0 },  // right
    { 0,  1 },  // down
    { -1, 0 }   // left
};

MazeSolution* solve_maze(Maze* maze)
{
    uint32_t max = maze->width * maze->height;

    MazeSolution* s = (MazeSolution*)calloc(1, sizeof(MazeSolution));
    s->solution_tiles = (uint32_t*)calloc(max, sizeof(uint32_t));
    s->num_solution_tiles = 0;

    bool* visited = (bool*)calloc(max, sizeof(bool));
    uint32_t* parent = (uint32_t*)calloc(max, sizeof(uint32_t));

    for (uint32_t i = 0; i < max; i++)
        parent[i] = UINT32_MAX;

    // Queue for BFS
    uint32_t* queue = (uint32_t*)calloc(max, sizeof(uint32_t));
    int qh = 0, qt = 0;

    // The maze generation/carving and print logic use an inner area
    // starting at (1,1) and ending at (width-3,height-3) (see print_maze).
    // Use the same coordinates for start/goal so the solution is visible.
    uint32_t start = get_tile_idx(maze, 1, 1);
    uint32_t goal  = get_tile_idx(maze, maze->width - 3, maze->height - 3);

    queue[qt++] = start;
    visited[start] = true;

    // ---- BFS search ----
    while (qh < qt)
    {
        uint32_t cur = queue[qh++];

        if (cur == goal)
            break;

        uint16_t x = cur >> maze->bits;
        uint16_t y = cur & ((1 << maze->bits) - 1);

        for (int i = 0; i < 4; i++)
        {
            int nx = x + dir[i][0];
            int ny = y + dir[i][1];

            if (nx < 0 || ny < 0 || nx >= maze->width || ny >= maze->height)
                continue;

            uint32_t nidx = get_tile_idx(maze, nx, ny);

            if (!visited[nidx] && maze->tiles[nidx] == EMPTY)
            {
                visited[nidx] = true;
                parent[nidx] = cur;
                queue[qt++] = nidx;
            }
        }
    }

    // ---- Reconstruct path ----
    uint32_t cur = goal;
    while (cur != UINT32_MAX)
    {
        s->solution_tiles[s->num_solution_tiles++] = cur;
        cur = parent[cur];
    }

    // Reverse path
    for (uint32_t i = 0; i < s->num_solution_tiles / 2; i++)
    {
        uint32_t tmp = s->solution_tiles[i];
        s->solution_tiles[i] = s->solution_tiles[s->num_solution_tiles - 1 - i];
        s->solution_tiles[s->num_solution_tiles - 1 - i] = tmp;
    }

    free(queue);
    free(visited);
    free(parent);

    return s;
}
