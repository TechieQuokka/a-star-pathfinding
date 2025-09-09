#ifndef GRID_H
#define GRID_H

typedef struct Node {
    int x, y;
    float g, h, f;
    struct Node* parent;
    int obstacle;
} Node;

typedef struct Grid {
    Node** nodes;
    int width, height;
    Node* start;
    Node* goal;
} Grid;

Grid* grid_create(int width, int height);
void grid_destroy(Grid* grid);
void grid_set_obstacle(Grid* grid, int x, int y);
void grid_set_start_goal(Grid* grid, int start_x, int start_y, int goal_x, int goal_y);
Node* grid_get_node(Grid* grid, int x, int y);

#endif