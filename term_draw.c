//
// Created by tin on 2026-12-04.
//

#include "term_draw.h"

#include <ctype.h>
#include <stdint.h>
#include <stdio.h>

struct term_draw {
    uint8_t width, height;

    // The buffer here is stored in row-major order, with 8-bytes per cell,
    // and a single byte newline at the end of each row.
    //
    // We do this instead of storing a color and character for each cell,
    // storing it the exact way we would print it. we can
    // push out the entire buffer at once instead of looping through and
    // printing character by character
    char buffer[];
};

// this calculates the offset of a specific point in the buffer
// the color is at offset + 5, and the character is offset + 7
static unsigned calc_offset(struct term_draw *terminal, unsigned x, unsigned y) {
    // (start of row) + (offset in row)
    return (y * terminal->width * 8 + y) + (x * 8);
}

struct term_draw *term_draw_init(void *storage, unsigned w, unsigned h) {
    struct term_draw *terminal = storage;

    terminal->width = w;
    terminal->height = h;

    for (int y = 0; y < h; ++y) {
        for (int x = 0; x < w; ++x) {
            unsigned offset = calc_offset(terminal, x, y);

            // these won't change for the life of the terminal,
            // just the escape sequence to set the color
            terminal->buffer[offset] = '\033';
            terminal->buffer[offset + 1] = '[';
            terminal->buffer[offset + 2] = '0';
            terminal->buffer[offset + 3] = ';';
            terminal->buffer[offset + 4] = '3';
            terminal->buffer[offset + 6] = 'm';

            // color
            terminal->buffer[offset + 5] = COLOR_WHITE + '0';

            // character
            terminal->buffer[offset + 7] = ' ';
        }

        // add a newline at the end of each row
        unsigned offset = calc_offset(terminal, w, y);
        if (y != h - 1) {
            terminal->buffer[offset] = '\n';
        } else {
            // null terminate very last byte
            terminal->buffer[offset] = '\0';
        }
    }

    return terminal;
}

void term_draw_set(struct term_draw *terminal, unsigned x, unsigned y, char c, int color) {
    unsigned offset = calc_offset(terminal, x, y);

    terminal->buffer[offset + 5] = color + '0'; // ints 0-7 to chars '0'-'7'
    terminal->buffer[offset + 7] = c;
}

void term_draw_print(struct term_draw *terminal, unsigned x, unsigned y, const char *text, int color) {
    unsigned w = terminal->width;
    unsigned original_x = x;

    for (const char *it = text; *it; ++it) {
        char c = *it;

        // skip newlines and random control chars
        if (isprint(c)) {
            term_draw_set(terminal, x, y, c, color);
        }

        ++x;

        if (c == '\n' || x == w) {
            // newline needed or requested
            ++y;

            // reset to the specified x coordinate, not to x=0
            x = original_x;
        }

        // too far down
        if (y >= terminal->height) {
            break;
        }
    }
}

void term_draw_blit(struct term_draw *terminal) {
    // clear screen and set cursor to 0,0
    printf("\033[2J\033[H");

    // write the whole buffer at once
    fputs(terminal->buffer, stdout);
    fflush(stdout);
}
