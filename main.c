
#define REGEN_INTERVAL (10) // seconds
#define TERM_WIDTH (80) // chars
#define TERM_HEIGHT (40)
#define MAZE_WIDTH (35) // squares
#define MAZE_HEIGHT (15)

#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <termios.h>

#include "maze.h"
#include "maze_draw.h"
#include "term_draw.h"

char term_bytes[TERM_DRAW_SIZE(TERM_WIDTH, TERM_HEIGHT)];
struct term_draw *term = (struct term_draw *)term_bytes;

char maze_bytes[MAZE_SIZE(MAZE_WIDTH, MAZE_HEIGHT)];
struct maze *maze = (struct maze *)maze_bytes;

int should_redraw = 1;
time_t prev_randomize_time = 0, start_time = 0;
unsigned player_x = 0, player_y = 0;

void handle_input(char);
char read_input_nonblocking(void); // 0 on nothing
char read_input_blocking(void);

void run_game(void);
void show_instructions(void);
void main_menu_loop(void);

void reset(void); // re-initializes the terminal buffer and the maze

// draws out a little status bar, of the time left and time played
void draw_stats(time_t now);

void config_tty(void);

int main(void) {
    srand(time(NULL));

    config_tty();

    reset();

    while (1) {
        main_menu_loop();
    }
}

void reset(void) {
    term_draw_init(term, TERM_WIDTH, TERM_HEIGHT);
    maze_init(maze, MAZE_WIDTH, MAZE_HEIGHT);

    should_redraw = 1;
    prev_randomize_time = 0;
    start_time = 0;
    player_x = 0;
    player_y = 0;
}

void run_game(void) {
    reset();

    time_t now = time(NULL);
    start_time = now;

    // prev_time for redrawing stats bar only when time change
    time_t prev_time = 0;
    while (1) {
        now = time(NULL);

        // win condition
        if (player_x == MAZE_WIDTH - 1 && player_y == MAZE_HEIGHT - 1) {
            break;
        }

        // redraw the stats bar when time changes
        if (now != prev_time) {
            prev_time = now;
            should_redraw = 1;
        }

        // handle input
        char input = read_input_nonblocking();
        if (input != 0) {
            if (input == 'q') {
                // return instead of break to skip the winning message
                return;
            }
            handle_input(input);
        }

        // randomize if time's up
        if (now - prev_randomize_time >= REGEN_INTERVAL) {
            prev_randomize_time = now;

            maze_randomize(maze);
            should_redraw = 1;
        }

        if (should_redraw) {
            should_redraw = 0;

            maze_draw(maze, term, 0, 0, COLOR_GREEN);
            // draw the player
            maze_draw_char(term, 0, 0, player_x, player_y, '@', COLOR_WHITE);

            // little timer bars at the bottom
            draw_stats(now);

            term_draw_blit(term);
        }
    }

    unsigned time_played = now - start_time;

    reset();

    // print a little win message
    char buf[TERM_WIDTH + 1];
    snprintf(buf, TERM_WIDTH + 1, "You Won! Time: %2ds", time_played);
    term_draw_print(term, 10, 10, buf, COLOR_CYAN);
    term_draw_print(term, 20, 20, "Press space...", COLOR_YELLOW);
    term_draw_blit(term);

    // wait for user to press space
    while (read_input_blocking() != ' ')
        ;
}

void show_instructions(void) {
    reset();

    term_draw_print(term, 20, 0, "Instructions", COLOR_CYAN);

    char buf[256];
    snprintf(buf, 256,
        "This game is a maze, where you start\n"
        "on the top left and your objective\n"
        "is to reach the bottom right. Every\n"
        "%2d seconds, the maze will randomize\n"
        "itself, but you will keep your spot\n"
        "in the maze.", REGEN_INTERVAL);
    term_draw_print(term, 1, 2, buf, COLOR_WHITE);


    term_draw_print(term, 40, 2,
        "To move, use the keys W, A, S, and D.\n"
        "W will move you upwards, A will move you\n"
        "left, S, will move you down, and D will\n"
        "move you to the right.\n", COLOR_WHITE);

    term_draw_print(term, 1, 10,
        "Your player is indicated with a @\n"
        "sign. The walls of the maze are the\n"
        "# chars.", COLOR_WHITE);

    snprintf(buf, 256,
        "You will probably get stuck. If you\n"
        "do, just wait the %2d seconds. This\n"
        "is intentionally part of the game.", REGEN_INTERVAL);
    term_draw_print(term, 40, 10, buf, COLOR_WHITE);


    term_draw_print(term, 20, 20,
        "Press space...", COLOR_YELLOW);
    term_draw_blit(term);

    // wait for a space
    while (read_input_blocking() != ' ')
        ;
}

void main_menu_loop(void) {
    reset();

    term_draw_print(term, 20, 0, "Tin's Random Maze", COLOR_CYAN);

    term_draw_print(term, 20, 20,
        "Select an option:", COLOR_YELLOW);
    term_draw_print(term, 20, 21,
        "(i) Instructions\n"
        "(p) Play! (est. 1-5 minutes)\n"
        "(q) Exit\n", COLOR_WHITE);

    term_draw_blit(term);

    while (1) {
        switch (read_input_blocking()) {
            case 'i':
                show_instructions();
                return;

            case 'p':
                run_game();
                return;

            case 'q':
                exit(0);
        }
    }
}


void handle_input(char c) {
    switch (c) {
        case 'w':
        case 'k':
            if (maze_can_move(maze, player_x, player_y, MAZE_DIR_UP)) {
                // queue a redraw since player moved
                should_redraw = 1;
                --player_y;
            }
            break;

        case 'a':
        case 'h':
            if (maze_can_move(maze, player_x, player_y, MAZE_DIR_LEFT)) {
                should_redraw = 1;
                --player_x;
            }
            break;

        case 's':
        case 'j':
            if (maze_can_move(maze, player_x, player_y, MAZE_DIR_DOWN)) {
                should_redraw = 1;
                ++player_y;
            }
            break;

        case 'd':
        case 'l':
            if (maze_can_move(maze, player_x, player_y, MAZE_DIR_RIGHT)) {
                should_redraw = 1;
                ++player_x;
            }
            break;
    }
}

void draw_stats(time_t now) {
    // should only take up one row
    char buf[TERM_WIDTH + 1];

    unsigned time_played = now - start_time;
    unsigned random_time = REGEN_INTERVAL - (now - prev_randomize_time);
    snprintf(buf, TERM_WIDTH + 1, "Randomize in %2us    Time played %2us", random_time, time_played);

    term_draw_print(term, 0, TERM_HEIGHT - 2, "Press q to quit", COLOR_YELLOW);
    term_draw_print(term, 0, TERM_HEIGHT - 1, buf, COLOR_WHITE);
}

char read_input_nonblocking(void) {
    char c;

    if (read(0, &c, 1) == 1) {
        return c;
    }

    return 0;
}

char read_input_blocking(void) {
    char c = 0;

    while (c == 0) {
        c = read_input_nonblocking();
    }

    return c;
}



struct termios old_term_settings;
int is_term_tty;

void restore_tty(void);

void config_tty(void) {
    if (!isatty(0)) {
        is_term_tty = 0;
        return;
    }

    is_term_tty = 1;
    if (tcgetattr(0, &old_term_settings) < 0) {
        perror("tcgettattr");
        exit(1);
    }

    // restore always
    atexit(restore_tty);

    struct termios raw_nonblock = old_term_settings;
    // disable line buffering and also disable input echoing
    raw_nonblock.c_lflag &= ~ICANON;
    raw_nonblock.c_lflag &= ~ECHO;

    // disable character buffering
    raw_nonblock.c_cc[VMIN] = 0;
    raw_nonblock.c_cc[VTIME] = 0;

    if (tcsetattr(0, TCSAFLUSH, &raw_nonblock) < 0) {
        perror("tcsetattr");
        exit(1);
    }
}

void restore_tty(void) {
    tcsetattr(0, TCSAFLUSH, &old_term_settings);
}
