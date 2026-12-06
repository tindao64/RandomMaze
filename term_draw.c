//
// Created by tin on 2026-12-04.
//

#include "term_draw.h"

#include <ctype.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

struct term_draw_char {
    char c;
    uint8_t color;
};

struct term_draw {
    uint8_t width, height;
    struct term_draw_char characters[];
};

void term_draw_init(struct term_draw *terminal, unsigned w, unsigned h) {
    terminal->width = w;
    terminal->height = h;

    for (int i = 0 ; i < w * h; ++i) {
        terminal->characters[i].color = COLOR_WHITE;
        terminal->characters[i].c = ' ';
    }
}

void term_draw_set(struct term_draw *terminal, unsigned x, unsigned y, char c, int color) {
    struct term_draw_char *slot = &terminal->characters[y * terminal->width + x];

    slot->c = c;
    slot->color = color;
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

static void set_color(int color) {
#ifndef DISABLE_ESC_CODES
    printf("\033[0;3%cm", (char)(color + '0'));
#endif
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

    for (unsigned y = 0; y < terminal->height; ++y) {
        for (unsigned x = 0; x < terminal->width; ++x) {
            struct term_draw_char *c = &terminal->characters[y * terminal->width + x];

            set_color(c->color);
            putc(c->c, stdout);
        }

        // skip the newline on last line so that it doesn't
        // push the first line out of the way on a terminal
        // that is exactly sized
        if (y != terminal->height - 1) {
            putc('\n', stdout);
        }
    }

    fflush(stdout);
}
