#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "../include/grid.h"
#include "../include/astar.h"
#include "../include/utils.h"

void test_simple_path() {
    printf("=== Test 1: Simple Path (No Obstacles) ===\n");
    
    Grid* grid = grid_create(5, 5);
    if (!grid) {
        printf("Failed to create grid\n");
        return;
    }
    
    grid_set_start_goal(grid, 0, 0, 4, 4);
    
    AStar* astar = astar_create(grid);
    if (!astar) {
        printf("Failed to create AStar\n");
        grid_destroy(grid);
        return;
    }
    
    print_grid(grid);
    
    int path_length;
    Node** path = astar_find_path(astar, &path_length);
    
    if (path) {
        print_path(path, path_length);
        free(path);
    } else {
        printf("No path found!\n");
    }
    
    astar_destroy(astar);
    grid_destroy(grid);
}

void test_with_obstacles() {
    printf("=== Test 2: Path with Obstacles ===\n");
    
    Grid* grid = grid_create(8, 8);
    if (!grid) {
        printf("Failed to create grid\n");
        return;
    }
    
    grid_set_start_goal(grid, 0, 0, 7, 7);
    
    grid_set_obstacle(grid, 2, 0);
    grid_set_obstacle(grid, 2, 1);
    grid_set_obstacle(grid, 2, 2);
    grid_set_obstacle(grid, 2, 3);
    grid_set_obstacle(grid, 3, 3);
    grid_set_obstacle(grid, 4, 3);
    grid_set_obstacle(grid, 5, 3);
    grid_set_obstacle(grid, 5, 4);
    grid_set_obstacle(grid, 5, 5);
    
    AStar* astar = astar_create(grid);
    if (!astar) {
        printf("Failed to create AStar\n");
        grid_destroy(grid);
        return;
    }
    
    print_grid(grid);
    
    clock_t start_time = clock();
    int path_length;
    Node** path = astar_find_path(astar, &path_length);
    clock_t end_time = clock();
    
    double cpu_time = ((double) (end_time - start_time)) / CLOCKS_PER_SEC;
    
    if (path) {
        print_path(path, path_length);
        printf("Time taken: %.6f seconds\n", cpu_time);
        free(path);
    } else {
        printf("No path found!\n");
    }
    
    astar_destroy(astar);
    grid_destroy(grid);
}

void test_no_path() {
    printf("=== Test 3: No Path Available ===\n");
    
    Grid* grid = grid_create(5, 5);
    if (!grid) {
        printf("Failed to create grid\n");
        return;
    }
    
    grid_set_start_goal(grid, 0, 0, 4, 4);
    
    for (int x = 0; x < 5; x++) {
        grid_set_obstacle(grid, x, 2);
    }
    
    AStar* astar = astar_create(grid);
    if (!astar) {
        printf("Failed to create AStar\n");
        grid_destroy(grid);
        return;
    }
    
    print_grid(grid);
    
    int path_length;
    Node** path = astar_find_path(astar, &path_length);
    
    if (path) {
        print_path(path, path_length);
        free(path);
    } else {
        printf("No path found (as expected)!\n");
    }
    
    astar_destroy(astar);
    grid_destroy(grid);
}

void test_performance() {
    printf("=== Test 4: Performance Test (50x50 Grid) ===\n");
    
    Grid* grid = grid_create(50, 50);
    if (!grid) {
        printf("Failed to create grid\n");
        return;
    }
    
    grid_set_start_goal(grid, 0, 0, 49, 49);
    
    srand(time(NULL));
    for (int i = 0; i < 300; i++) {
        int x = rand() % 50;
        int y = rand() % 50;
        if (!((x == 0 && y == 0) || (x == 49 && y == 49))) {
            grid_set_obstacle(grid, x, y);
        }
    }
    
    AStar* astar = astar_create(grid);
    if (!astar) {
        printf("Failed to create AStar\n");
        grid_destroy(grid);
        return;
    }
    
    printf("Running pathfinding on 50x50 grid with ~300 obstacles...\n");
    
    clock_t start_time = clock();
    int path_length;
    Node** path = astar_find_path(astar, &path_length);
    clock_t end_time = clock();
    
    double cpu_time = ((double) (end_time - start_time)) / CLOCKS_PER_SEC;
    
    if (path) {
        printf("Path found! Length: %d nodes\n", path_length);
        printf("Time taken: %.6f seconds\n", cpu_time);
        free(path);
    } else {
        printf("No path found!\n");
    }
    
    astar_destroy(astar);
    grid_destroy(grid);
}

void print_usage() {
    printf("A-Star Pathfinding Algorithm - C Implementation\n");
    printf("Usage: ./astar [test_number]\n");
    printf("Test numbers:\n");
    printf("  1 - Simple path (no obstacles)\n");
    printf("  2 - Path with obstacles\n");
    printf("  3 - No path scenario\n");
    printf("  4 - Performance test (50x50 grid)\n");
    printf("  all - Run all tests\n");
}

int main(int argc, char* argv[]) {
    printf("A-Star Pathfinding Algorithm Implementation in C\n");
    printf("================================================\n\n");
    
    if (argc < 2) {
        print_usage();
        printf("\nRunning all tests by default...\n\n");
        
        test_simple_path();
        printf("\n");
        test_with_obstacles();
        printf("\n");
        test_no_path();
        printf("\n");
        test_performance();
        
        return 0;
    }
    
    char* test_arg = argv[1];
    
    if (strcmp(test_arg, "1") == 0) {
        test_simple_path();
    } else if (strcmp(test_arg, "2") == 0) {
        test_with_obstacles();
    } else if (strcmp(test_arg, "3") == 0) {
        test_no_path();
    } else if (strcmp(test_arg, "4") == 0) {
        test_performance();
    } else if (strcmp(test_arg, "all") == 0) {
        test_simple_path();
        printf("\n");
        test_with_obstacles();
        printf("\n");
        test_no_path();
        printf("\n");
        test_performance();
    } else {
        printf("Invalid test number. ");
        print_usage();
        return 1;
    }
    
    return 0;
}