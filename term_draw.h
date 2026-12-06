//
// Created by tin on 2026-12-04.
//


#pragma once

// Uncomment to disable all escape codes
//#define DISABLE_ESC_CODES


struct term_draw;

// these are from the ansi escape codes for colors
// https://gist.github.com/JBlond/2fea43a3049b38287e5e9cefc87b2124
// printed as "\033[0;3{color}m"
#define COLOR_BLACK (0)
#define COLOR_RED (1)
#define COLOR_GREEN (2)
#define COLOR_YELLOW (3)
#define COLOR_BLUE (4)
#define COLOR_PURPLE (5)
#define COLOR_CYAN (6)
#define COLOR_WHITE (7)

// 2 bytes: w, h
#ifndef DISABLE_ESC_CODES
// 8 bytes per char: <Esc>[0;3<Color>m<char>, to have the buffer
// ready for drawing instantly without looping
// h additional newlines
#define TERM_DRAW_SIZE(w, h) (2 + (w) * (h) * 8 + h)
#else
// one byte per char
// h additional newlines
#define TERM_DRAW_SIZE(w, h) (2 + (w + 1) * (h))
#endif



void term_draw_init(struct term_draw *, unsigned w, unsigned h);
void term_draw_set(struct term_draw *, unsigned x, unsigned y, char c, int color); // c == ' ' for empty
void term_draw_print(struct term_draw *, unsigned x, unsigned y, const char *text, int color);
void term_draw_blit(struct term_draw *); // to stdout




