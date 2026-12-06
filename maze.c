//
// Created by tin on 2026-12-04.
//

#include "maze.h"

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

struct maze_node {
    uint8_t can_move_right : 1;
    uint8_t can_move_down : 1;
};

struct maze {
    uint8_t width, height;

    // y * w + x
    struct maze_node nodes[];
};


void maze_init(struct maze *maze, unsigned w, unsigned h) {
    maze->width = w;
    maze->height = h;

    memset(maze->nodes, 0, w * h);
}

int maze_can_move(struct maze *maze, unsigned x, unsigned y, int dir) {
    unsigned w = maze->width;
    switch (dir) {
        case MAZE_DIR_RIGHT:
            return maze->nodes[y * w + x].can_move_right;
        case MAZE_DIR_DOWN:
            return maze->nodes[y * w + x].can_move_down;

            // flip it around for left and up
        case MAZE_DIR_UP:
            return maze_can_move(maze, x, y - 1, MAZE_DIR_DOWN);
        case MAZE_DIR_LEFT:
            return maze_can_move(maze, x - 1, y, MAZE_DIR_RIGHT);
        default:;
    }
    return 0;
}

void maze_set_edge(struct maze *maze, unsigned x, unsigned y, int dir, int movable) {
    unsigned w = maze->width;
    switch (dir) {
        case MAZE_DIR_RIGHT:
            maze->nodes[y * w + x].can_move_right = movable;
            break;
        case MAZE_DIR_DOWN:
            maze->nodes[y * w + x].can_move_down = movable;
            break;

            // flip it around for left and up
        case MAZE_DIR_UP:
            maze_set_edge(maze, x, y - 1, MAZE_DIR_DOWN, movable);
            break;

        case MAZE_DIR_LEFT:
            maze_set_edge(maze, x - 1, y, MAZE_DIR_RIGHT, movable);
            break;

        default:;
    }
}

void maze_randomize(struct maze *maze) {
    unsigned num_nodes = maze->width * maze->height;

    for (unsigned i = 0; i < num_nodes; ++i) {
        maze->nodes[i].can_move_right = rand() % 2;
        maze->nodes[i].can_move_down = rand() % 2;
    }
}

unsigned maze_get_width(struct maze *maze) {
    return maze->width;
}

unsigned maze_get_height(struct maze *maze) {
    return maze->height;
}

