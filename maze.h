//
// Created by tin on 2026-12-04.
//


#pragma once

// Size needed to make a maze of certain size, in bytes
#define MAZE_SIZE(w, h) (2 + (w) * (h) * 2) // 1 byte width, 1 byte height, 2byte per cell

struct maze;

#define MAZE_DIR_RIGHT (0)
#define MAZE_DIR_UP (1)
#define MAZE_DIR_LEFT (2)
#define MAZE_DIR_DOWN (3)

// storage need not be aligned
struct maze *maze_init(void *storage /* size [MAZE_SIZE(w, h)] */, unsigned w, unsigned h);

int maze_can_move(struct maze *, unsigned x, unsigned y, int dir); // 1 = yes, 0 = no
void maze_set_edge(struct maze *, unsigned x, unsigned y, int dir, int movable);
void maze_randomize(struct maze *);
unsigned maze_get_width(struct maze *);
unsigned maze_get_height(struct maze *);


