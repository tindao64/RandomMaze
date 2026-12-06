//
// Created by tin on 2026-12-04.
//

#include "term_draw.h"

#include <ctype.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

struct term_draw {
    uint8_t width, height;
    char buffer[];
};

static unsigned calc_offset(struct term_draw *terminal, unsigned x, unsigned y) {
#ifndef DISABLE_ESC_CODES
    // (start of row) + (offset in row)
    return (y * terminal->width * 8 + y) + (x * 8);
#else
    return (y * terminal->width + y) + (x);
#endif
}

void term_draw_init(struct term_draw *terminal, unsigned w, unsigned h) {
    terminal->width = w;
    terminal->height = h;

    for (int y = 0; y < h; ++y) {
        for (int x = 0; x < w; ++x) {
            unsigned offset = calc_offset(terminal, x, y);

#ifndef DISABLE_ESC_CODES
            terminal->buffer[offset] = '\033';
            terminal->buffer[offset + 1] = '[';
            terminal->buffer[offset + 2] = '0';
            terminal->buffer[offset + 3] = ';';
            terminal->buffer[offset + 4] = '3';
            terminal->buffer[offset + 5] = COLOR_WHITE + '0';
            terminal->buffer[offset + 6] = 'm';
            terminal->buffer[offset + 7] = ' ';
#else
            terminal->buffer[offset] = ' ';
#endif
        }

        // add a newline at one past the end
        unsigned offset = calc_offset(terminal, w, y);
        if (y != h - 1) {
            terminal->buffer[offset] = '\n';
        } else {
            // null terminate very last byte
            terminal->buffer[offset] = '\0';
        }
    }
}

void term_draw_set(struct term_draw *terminal, unsigned x, unsigned y, char c, int color) {
    unsigned offset = calc_offset(terminal, x, y);

#ifndef DISABLE_ESC_CODES
    terminal->buffer[offset + 5] = color + '0'; // ints 0-7 to chars '0'-'7'
    terminal->buffer[offset + 7] = c;
#else
    terminal->buffer[offset] = c;
#endif
}

void term_draw_print(struct term_draw *terminal, unsigned x, unsigned y, const char *text, int color) {
    unsigned w = terminal->width;
    unsigned original_x = x;

    for (const char *it = text; *it; ++it) {
        char c = *it;

        if (isprint(c)) {
            term_draw_set(terminal, x, y, c, color);
        }

        ++x;

        if (c == '\n' || x == w) {
            // newline needed or requested
            ++y;
            x = original_x;
        }

        if (y >= terminal->height) {
            break;
        }
    }
}

static void clear() {
#ifndef DISABLE_ESC_CODES
    printf("\033[2J\033[H");
#else
    // print a bunch of newlines to push the old text out the way
    static char newlines[128] = {0};
    if (newlines[0] != '\n') {
        // fill it once at first use
        memset(newlines, '\n', sizeof(newlines));
    }

    fwrite(newlines, 1, sizeof(newlines), stdout);
#endif
}

void term_draw_blit(struct term_draw *terminal) {
    clear();

    // write the whole buffer at once
    fputs(terminal->buffer, stdout);
    fflush(stdout);
}
