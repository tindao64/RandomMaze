//
// Created by tin on 2026-12-04.
//


#pragma once

#include "maze.h"
#include "term_draw.h"

void maze_draw(struct maze *, struct term_draw *, unsigned x, unsigned y, int color);
void maze_draw_char(struct term_draw *, unsigned maze_x, unsigned maze_y, unsigned char_x, unsigned char_y, char c, int color);
