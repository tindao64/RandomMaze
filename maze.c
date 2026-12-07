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

    uint8_t randomize_visited : 1;
};

struct maze {
    uint8_t width, height;

    // y * w + x
    struct maze_node nodes[];
};

static struct maze_node *get_node(struct maze *maze, unsigned x, unsigned y) {
    return &maze->nodes[y * maze->width + x];
}


void maze_init(struct maze *maze, unsigned w, unsigned h) {
    maze->width = w;
    maze->height = h;

    memset(maze->nodes, 0, w * h);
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


static void random_shuffle_directions(int *arr) {
    arr[0] = 0;
    arr[1] = 1;
    arr[2] = 2;
    arr[3] = 3;

    // https://en.wikipedia.org/wiki/Fisher%E2%80%93Yates_shuffle
    for (unsigned i = 3; i >= 1; --i) {
        int j = rand() % (i + 1);

        int temp = arr[j];
        arr[j] = arr[i];
        arr[i] = temp;
    }
}

static void maze_randomize_dfs(struct maze *maze, unsigned x, unsigned y) {
    unsigned w = maze->width, h = maze->height;

    if (x > w || y > h || get_node(maze, x, y)->randomize_visited) {
        return;
    }

    get_node(maze, x, y)->randomize_visited = 1;

    int directions[4];
    random_shuffle_directions(directions);

    // recurse into unvisited neighbors in random order
    for (int dir_i = 0; dir_i < 4; ++dir_i) {
        int dir = directions[dir_i];

        // right
        // (not on right edge && not visited yet)
        if (dir == 0 && x < w - 1 && !get_node(maze, x + 1, y)->randomize_visited) {
            maze_set_edge(maze, x, y, MAZE_DIR_RIGHT, 1);
            maze_randomize_dfs(maze, x + 1, y);
        }

        // down
        if (dir == 1 && y < h - 1 && !get_node(maze, x, y + 1)->randomize_visited) {
            maze_set_edge(maze, x, y, MAZE_DIR_DOWN, 1);
            maze_randomize_dfs(maze, x, y + 1);
        }

        // left
        if (dir == 2 && x > 0 && !get_node(maze, x - 1, y)->randomize_visited) {
            maze_set_edge(maze, x, y, MAZE_DIR_LEFT, 1);
            maze_randomize_dfs(maze, x - 1, y);
        }

        // up
        if (dir == 3 && y > 0 && !get_node(maze, x, y - 1)->randomize_visited) {
            maze_set_edge(maze, x, y, MAZE_DIR_UP, 1);
            maze_randomize_dfs(maze, x, y - 1);
        }
    }
}

void maze_randomize(struct maze *maze) {
    // reset the maze
    maze_init(maze, maze->width, maze->height);

    maze_randomize_dfs(maze, 0, 0);
}

unsigned maze_get_width(struct maze *maze) {
    return maze->width;
}

unsigned maze_get_height(struct maze *maze) {
    return maze->height;
}

