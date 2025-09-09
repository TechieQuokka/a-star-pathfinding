#include <stdio.h>
#include <stdlib.h>
#include <float.h>
#include "../include/astar.h"
#include "../include/utils.h"

AStar* astar_create(Grid* grid) {
    if (!grid) return NULL;
    
    AStar* astar = malloc(sizeof(AStar));
    if (!astar) return NULL;
    
    astar->grid = grid;
    
    astar->open_list = pq_create(grid->width * grid->height);
    if (!astar->open_list) {
        free(astar);
        return NULL;
    }
    
    astar->closed_list = malloc(grid->height * sizeof(int*));
    if (!astar->closed_list) {
        pq_destroy(astar->open_list);
        free(astar);
        return NULL;
    }
    
    for (int i = 0; i < grid->height; i++) {
        astar->closed_list[i] = calloc(grid->width, sizeof(int));
        if (!astar->closed_list[i]) {
            for (int j = 0; j < i; j++) {
                free(astar->closed_list[j]);
            }
            free(astar->closed_list);
            pq_destroy(astar->open_list);
            free(astar);
            return NULL;
        }
    }
    
    return astar;
}

void astar_destroy(AStar* astar) {
    if (!astar) return;
    
    if (astar->closed_list) {
        for (int i = 0; i < astar->grid->height; i++) {
            free(astar->closed_list[i]);
        }
        free(astar->closed_list);
    }
    
    pq_destroy(astar->open_list);
    free(astar);
}

Node** reconstruct_path(Node* goal) {
    if (!goal) return NULL;
    
    int length = 0;
    Node* current = goal;
    while (current) {
        length++;
        current = current->parent;
    }
    
    Node** path = malloc(length * sizeof(Node*));
    if (!path) return NULL;
    
    current = goal;
    for (int i = length - 1; i >= 0; i--) {
        path[i] = current;
        current = current->parent;
    }
    
    return path;
}

void update_node_costs(Node* current, Node* neighbor, Node* goal) {
    if (!current || !neighbor || !goal) return;
    
    float dx = (float)abs(current->x - neighbor->x);
    float dy = (float)abs(current->y - neighbor->y);
    float movement_cost = (dx == 1.0f && dy == 1.0f) ? 1.414f : 1.0f;
    
    float tentative_g = current->g + movement_cost;
    
    if (neighbor->g == 0.0f || tentative_g < neighbor->g) {
        neighbor->parent = current;
        neighbor->g = tentative_g;
        neighbor->h = heuristic_manhattan(neighbor, goal);
        neighbor->f = neighbor->g + neighbor->h;
    }
}

void process_neighbors(AStar* astar, Node* current) {
    if (!astar || !current) return;
    
    int neighbor_count;
    Node** neighbors = get_neighbors(astar->grid, current, &neighbor_count);
    
    for (int i = 0; i < neighbor_count; i++) {
        Node* neighbor = neighbors[i];
        
        if (astar->closed_list[neighbor->y][neighbor->x]) {
            continue;
        }
        
        update_node_costs(current, neighbor, astar->grid->goal);
        
        int in_open_list = 0;
        for (int j = 0; j < astar->open_list->size; j++) {
            if (astar->open_list->heap[j] == neighbor) {
                in_open_list = 1;
                break;
            }
        }
        
        if (!in_open_list) {
            pq_push(astar->open_list, neighbor);
        }
    }
}

Node** astar_find_path(AStar* astar, int* path_length) {
    if (!astar || !astar->grid || !astar->grid->start || !astar->grid->goal || !path_length) {
        if (path_length) *path_length = 0;
        return NULL;
    }
    
    *path_length = 0;
    
    for (int y = 0; y < astar->grid->height; y++) {
        for (int x = 0; x < astar->grid->width; x++) {
            astar->grid->nodes[y][x].g = 0.0f;
            astar->grid->nodes[y][x].h = 0.0f;
            astar->grid->nodes[y][x].f = 0.0f;
            astar->grid->nodes[y][x].parent = NULL;
            astar->closed_list[y][x] = 0;
        }
    }
    
    astar->open_list->size = 0;
    
    Node* start = astar->grid->start;
    start->g = 0.0f;
    start->h = heuristic_manhattan(start, astar->grid->goal);
    start->f = start->g + start->h;
    
    pq_push(astar->open_list, start);
    
    while (!pq_is_empty(astar->open_list)) {
        Node* current = pq_pop(astar->open_list);
        
        astar->closed_list[current->y][current->x] = 1;
        
        if (current == astar->grid->goal) {
            Node** path = reconstruct_path(current);
            if (path) {
                Node* temp = current;
                while (temp) {
                    (*path_length)++;
                    temp = temp->parent;
                }
            }
            return path;
        }
        
        process_neighbors(astar, current);
    }
    
    return NULL;
}