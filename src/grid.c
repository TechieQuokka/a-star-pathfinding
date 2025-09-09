#include <stdio.h>
#include <stdlib.h>
#include "../include/grid.h"

Grid* grid_create(int width, int height) {
    Grid* grid = malloc(sizeof(Grid));
    if (!grid) return NULL;
    
    grid->width = width;
    grid->height = height;
    grid->start = NULL;
    grid->goal = NULL;
    
    grid->nodes = malloc(height * sizeof(Node*));
    if (!grid->nodes) {
        free(grid);
        return NULL;
    }
    
    for (int i = 0; i < height; i++) {
        grid->nodes[i] = malloc(width * sizeof(Node));
        if (!grid->nodes[i]) {
            for (int j = 0; j < i; j++) {
                free(grid->nodes[j]);
            }
            free(grid->nodes);
            free(grid);
            return NULL;
        }
        
        for (int j = 0; j < width; j++) {
            grid->nodes[i][j].x = j;
            grid->nodes[i][j].y = i;
            grid->nodes[i][j].g = 0.0f;
            grid->nodes[i][j].h = 0.0f;
            grid->nodes[i][j].f = 0.0f;
            grid->nodes[i][j].parent = NULL;
            grid->nodes[i][j].obstacle = 0;
        }
    }
    
    return grid;
}

void grid_destroy(Grid* grid) {
    if (!grid) return;
    
    for (int i = 0; i < grid->height; i++) {
        free(grid->nodes[i]);
    }
    free(grid->nodes);
    free(grid);
}

void grid_set_obstacle(Grid* grid, int x, int y) {
    if (!grid || x < 0 || x >= grid->width || y < 0 || y >= grid->height) {
        return;
    }
    grid->nodes[y][x].obstacle = 1;
}

void grid_set_start_goal(Grid* grid, int start_x, int start_y, int goal_x, int goal_y) {
    if (!grid) return;
    
    if (start_x >= 0 && start_x < grid->width && start_y >= 0 && start_y < grid->height) {
        grid->start = &grid->nodes[start_y][start_x];
    }
    
    if (goal_x >= 0 && goal_x < grid->width && goal_y >= 0 && goal_y < grid->height) {
        grid->goal = &grid->nodes[goal_y][goal_x];
    }
}

Node* grid_get_node(Grid* grid, int x, int y) {
    if (!grid || x < 0 || x >= grid->width || y < 0 || y >= grid->height) {
        return NULL;
    }
    return &grid->nodes[y][x];
}