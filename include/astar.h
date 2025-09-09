#ifndef ASTAR_H
#define ASTAR_H

#include "grid.h"
#include "priority_queue.h"

typedef struct AStar {
    Grid* grid;
    PriorityQueue* open_list;
    int** closed_list;
} AStar;

AStar* astar_create(Grid* grid);
void astar_destroy(AStar* astar);
Node** astar_find_path(AStar* astar, int* path_length);
Node** reconstruct_path(Node* goal);
void process_neighbors(AStar* astar, Node* current);
void update_node_costs(Node* current, Node* neighbor, Node* goal);

#endif