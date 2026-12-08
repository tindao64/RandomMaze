//
// Created by tin on 2026-12-04.
//

#include "maze.h"

#include <stdint.h>
#include <stdlib.h>

struct maze_node {
    uint8_t can_move_right;
    uint8_t can_move_down;
};

struct maze {
    uint8_t width, height;

    // y * w + x
    struct maze_node nodes[];
};

static struct maze_node *get_node(struct maze *maze, unsigned x, unsigned y) {
    return &maze->nodes[y * maze->width + x];
}


struct maze *maze_init(void *storage, unsigned w, unsigned h) {
    struct maze *maze = storage;

    maze->width = w;
    maze->height = h;

    // set maze as all walls
    for (int i = 0; i < w * h; ++i) {
        maze->nodes[i].can_move_down = 0;
        maze->nodes[i].can_move_right = 0;
    }

    return maze;
}

int maze_can_move(struct maze *maze, unsigned x, unsigned y, int dir) {
    unsigned w = maze->width;
    unsigned h = maze->height;

    switch (dir) {
        case MAZE_DIR_RIGHT:
            if (x == w - 1) {
                // right edge
                return 0;
            }
            return get_node(maze, x, y)->can_move_right;
        case MAZE_DIR_DOWN:
            if (y == h - 1) {
                return 0;
            }
            return get_node(maze, x, y)->can_move_down;

            // flip it around for left and up
        case MAZE_DIR_UP:
            if (y == 0) {
                return 0;
            }
            return maze_can_move(maze, x, y - 1, MAZE_DIR_DOWN);
        case MAZE_DIR_LEFT:
            if (x == 0) {
                return 0;
            }
            return maze_can_move(maze, x - 1, y, MAZE_DIR_RIGHT);
        default:;
    }
    return 0;
}

void maze_set_edge(struct maze *maze, unsigned x, unsigned y, int dir, int movable) {
    unsigned w = maze->width;
    unsigned h = maze->height;
    switch (dir) {
        case MAZE_DIR_RIGHT:
            if (x < w - 1) {
                get_node(maze, x, y)->can_move_right = movable;
            }
            break;
        case MAZE_DIR_DOWN:
            if (y < h - 1) {
                get_node(maze, x, y)->can_move_down = movable;
            }
            break;

            // flip it around for left and up
        case MAZE_DIR_UP:
            if (y > 0) {
                maze_set_edge(maze, x, y - 1, MAZE_DIR_DOWN, movable);
            }
            break;

        case MAZE_DIR_LEFT:
            if (x > 0) {
                maze_set_edge(maze, x - 1, y, MAZE_DIR_RIGHT, movable);
            }
            break;

        default:;
    }
}

void maze_randomize(struct maze *maze) {

    // very simple randomize algorithm, just randomly set each wall
    unsigned num_cells = maze->width * maze->height;
    for (unsigned cell = 0; cell < num_cells; ++cell) {
        maze->nodes[cell].can_move_down = rand() % 2;
        maze->nodes[cell].can_move_right = rand() % 2;
    }
}

unsigned maze_get_width(struct maze *maze) {
    return maze->width;
}

unsigned maze_get_height(struct maze *maze) {
    return maze->height;
}

