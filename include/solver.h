#ifndef __SOLVER_H__
#define __SOLVER_H__

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include <math.h>
#include "maze.h"

MazeSolution* solve_maze(Maze* maze);

#endif