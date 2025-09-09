#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "../include/utils.h"

float heuristic_manhattan(Node* current, Node* goal) {
    if (!current || !goal) return 0.0f;
    return (float)(abs(current->x - goal->x) + abs(current->y - goal->y));
}

float heuristic_euclidean(Node* current, Node* goal) {
    if (!current || !goal) return 0.0f;
    float dx = (float)(current->x - goal->x);
    float dy = (float)(current->y - goal->y);
    return sqrtf(dx * dx + dy * dy);
}

int is_valid_position(Grid* grid, int x, int y) {
    return grid && x >= 0 && x < grid->width && y >= 0 && y < grid->height;
}

int is_walkable(Grid* grid, int x, int y) {
    if (!is_valid_position(grid, x, y)) return 0;
    return !grid->nodes[y][x].obstacle;
}

Node** get_neighbors(Grid* grid, Node* node, int* neighbor_count) {
    if (!grid || !node || !neighbor_count) return NULL;
    
    static Node* neighbors[8];
    *neighbor_count = 0;
    
    int directions[8][2] = {
        {-1, -1}, {-1, 0}, {-1, 1},
        { 0, -1},          { 0, 1},
        { 1, -1}, { 1, 0}, { 1, 1}
    };
    
    for (int i = 0; i < 8; i++) {
        int new_x = node->x + directions[i][0];
        int new_y = node->y + directions[i][1];
        
        if (is_walkable(grid, new_x, new_y)) {
            neighbors[*neighbor_count] = grid_get_node(grid, new_x, new_y);
            (*neighbor_count)++;
        }
    }
    
    return neighbors;
}

void print_grid(Grid* grid) {
    if (!grid) return;
    
    printf("\nGrid (%dx%d):\n", grid->width, grid->height);
    
    for (int y = 0; y < grid->height; y++) {
        for (int x = 0; x < grid->width; x++) {
            Node* node = &grid->nodes[y][x];
            
            if (node == grid->start) {
                printf("S ");
            } else if (node == grid->goal) {
                printf("G ");
            } else if (node->obstacle) {
                printf("# ");
            } else {
                printf(". ");
            }
        }
        printf("\n");
    }
    printf("\n");
}

void print_path(Node** path, int length) {
    if (!path || length <= 0) {
        printf("No path found.\n");
        return;
    }
    
    printf("Path found (length: %d):\n", length);
    for (int i = 0; i < length; i++) {
        printf("(%d, %d)", path[i]->x, path[i]->y);
        if (i < length - 1) printf(" -> ");
    }
    printf("\n\n");
}