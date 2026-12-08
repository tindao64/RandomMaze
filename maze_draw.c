//
// Created by tin on 2026-12-04.
//


#include "maze_draw.h"

void maze_draw(struct maze *maze, struct term_draw *terminal, unsigned x, unsigned y, int color) {
    // e.g. a 2x1 maze with all walls
    // #####
    // # # #
    // #####

    unsigned w = maze_get_width(maze);
    unsigned h = maze_get_height(maze);


    // fill entire maze with #
    for (int it_y = 0; it_y < h * 2 + 1; ++it_y) {
        for (int it_x = 0; it_x < w * 2 + 1; ++it_x) {
            term_draw_set(terminal, it_x + x, it_y + y, '#', color);
        }
    }

    // draw the holes where the cells are
    for (int it_y = 0; it_y < h; ++it_y) {
        for (int it_x = 0; it_x < w; ++it_x) {
            maze_draw_char(terminal, x, y, it_x, it_y, ' ', COLOR_WHITE);
        }
    }

    // now, we have drawn a maze with the cells, but all walls

    // clear out any walls that are passable, by setting it with a space
    for (int it_y = 0; it_y < h; ++it_y) {
        for (int it_x = 0; it_x < w; ++it_x) {
            if (it_x < w - 1 && maze_can_move(maze, it_x, it_y, MAZE_DIR_RIGHT)) {
                maze_draw_char(terminal, x + 1, y, it_x, it_y, ' ', COLOR_WHITE);
            }
            if (it_y < h - 1 && maze_can_move(maze, it_x, it_y, MAZE_DIR_DOWN)) {
                maze_draw_char(terminal, x, y + 1, it_x, it_y, ' ', COLOR_WHITE);
            }
        }
    }
}

// draws something on a cell of the maze
void maze_draw_char(struct term_draw *terminal, unsigned maze_x, unsigned maze_y, unsigned char_x, unsigned char_y, char c,
    int color) {

    unsigned term_x = char_x * 2 + 1;
    unsigned term_y = char_y * 2 + 1;

    term_draw_set(terminal, term_x + maze_x, term_y + maze_y, c, color);
}
