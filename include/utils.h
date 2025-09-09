#ifndef UTILS_H
#define UTILS_H

#include "grid.h"

float heuristic_manhattan(Node* current, Node* goal);
float heuristic_euclidean(Node* current, Node* goal);
int is_valid_position(Grid* grid, int x, int y);
int is_walkable(Grid* grid, int x, int y);
Node** get_neighbors(Grid* grid, Node* node, int* neighbor_count);
void print_grid(Grid* grid);
void print_path(Node** path, int length);

#endif