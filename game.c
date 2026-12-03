/*
 * Grand Theft Apple 6
 * @author: Kemuel Bermudez-Cotto
 * @author: David Lojewski
 *
 * Based on <ncurses.h> for CS355 Systems Programming class.
 * Fall 2026 course.
 *
 * Build instructions in the README.md file.
 */

#include <locale.h>
#include <ncurses.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#include "apple.h"
#include "point.h"
#include "snake.h"

/* ---------- Board Sizes ("resolutions") ----------*/

/*
 * Mode structure to hold the size of the board(playable area)
 * */
typedef struct {

  const char *name;
  int rows; /* board cells tall (height) */
  int cols; /* board cells wide (length) */
} Mode;

static const Mode MODES[] = {

    {"standard", 20, 40},
    {"large", 35, 70},
};

/* ---------- LAYOUT ---------- */

#define CELL_W 2   /* each cell is 2 characters wide so it looks square */
#define HUD_ROWS 1 /* LINE 1 is used to display the HUD like score and time */
#define BORDER 1   /* border thickness on one side */
#define BORDER_TOTAL (2 * BORDER) /* Border on both sides */
#define HUD_ROW 0 /* The line in which to print the score/time */

/* ---------- TIMING ---------- */

#define TICK_MS 200            /* how often the game will update */
#define APPLE_MOVE_EVERY 2     /* Apple moves every 2 ticks */
#define GAME_OVER_PAUSE_MS 500 /* timer to prevent game over scren skip */

/* ---------- Characters for SNAKE AND APPLE ---------- */

#define SNAKE_HEAD_STR "H "
#define SNAKE_BODY_STR "o "

#ifdef ASCII
#define APPLE_STR "x "
#else
#define APPLE_STR "\U0001F34E" /* red apple emoji */
#endif

/* Color pair numbers */
enum { PAIR_SNAKE_BODY = 1, PAIR_SNAKE_HEAD, PAIR_APPLE, PAIR_BORDER };

/* ---------- game state and information ---------- */

/* Structure: Game
 * Holds the mode (size of board)
 * A special window in which to update the game
 * Current game score
 * Time since game has started
 * whether the game is running or not.
 */
typedef struct {

  Mode mode;     /* Game board size (standard or large) */
  WINDOW *board; /* Window in which we will update the game */
  int score;     /* Score to keep track of apples eaten */
  time_t start;  /* Standard timer to see time passed since game started */
  int running;   /* Simple boolean check to see if the game is running or not */
  long tick;
  int apple_flees; /* 0 = classic snake, 1 = Grand Theft Apple */
  Snake snake;
  Apple apple;
} Game;

static int board_height(const Mode *m) { return m->rows + BORDER_TOTAL; }

static int board_width(const Mode *m) {
  return m->cols * CELL_W + BORDER_TOTAL;
}

/* ---------- setup ---------- */

void init_colors() {
  if (!has_colors())
    return; /* Terminal doesnt have colors */

  start_color();
  use_default_colors(); /* -1 = terminal's background */

  init_pair(PAIR_SNAKE_BODY, COLOR_GREEN, -1);
  init_pair(PAIR_SNAKE_HEAD, COLOR_YELLOW, -1);
  init_pair(PAIR_APPLE, COLOR_RED, -1);
  init_pair(PAIR_BORDER, COLOR_CYAN, -1);
}

/* Initializes the ncurses screen with all necessary information */
static void init_curses() {

  setlocale(LC_ALL, ""); /* comes before initscr() for emojis to render */
  initscr();             /* Initialize the screen*/
  cbreak();              /* input from keys read immediately */
  noecho();              /* input not displayed on screen */
  curs_set(0);           /* Make cursor invisible */
  keypad(stdscr, TRUE);  /* Allows the use of arrow keys */
  timeout(TICK_MS);      /* Max time allowed to wait until an update happens */
  init_colors();
}

/* Facilitates mode picking by checking if argument 1.
 * Matches the name of either mode:
 * "standard" or "large"
 */
static void parse_args(int argc, char *argv[], Game *g) {

  g->mode = MODES[0];
  g->apple_flees = 1;

  for (int k = 1; k < argc; k++) {

    if (strcmp(argv[k], "classic") == 0) {
      g->apple_flees = 0;
      continue;
    }

    for (size_t i = 0; i < sizeof(MODES) / sizeof(MODES[0]); i++) {
      if (strcmp(argv[k], MODES[i].name) == 0) {
        g->mode = MODES[i];
      }
    }
  }
}

/* Check for whether the game fits in the current terinal size */
static int terminal_fits(const Mode *m) {

  /* Board needs to be rows+2 x cols*CELL_W+2(boarder) + the HUD */
  return LINES >= board_height(m) + HUD_ROWS && COLS >= board_width(m);
}

/* Continuously checks for whether the terminal fits */
static void wait_for_big_enough_terminal(const Mode *m) {

  timeout(-1); /* wait forever */

  while (!terminal_fits(m)) {

    clear(); /* clear the screen */
    mvprintw(0, 0, "Terminal too small for %s mode", m->name);
    mvprintw(1, 0, "Need %dx%d, have %dx%d", board_width(m),
             board_height(m) + HUD_ROWS, COLS, LINES);
    mvprintw(2, 0, "Zoom out (CTRL -) or enlarge the window. q to quit");
    refresh();

    int ch = getch(); /* Handles key resizing */

    if (ch == 'q') {
      endwin();
      exit(0);
    }
  }
  timeout(TICK_MS);
  clear();
}

/* Returns a new Window to update game data. */
static WINDOW *make_board(const Mode *m) {
  int height = board_height(m);
  int width = board_width(m);

  int y = HUD_ROWS + (LINES - HUD_ROWS - height) / 2; /* Centered */
  int x = (COLS - width) / 2;

  return newwin(height, width, y, x);
}

/* ---------- DRAWING TO THE SCREEN ---------- */

/* Convert a board cell to window coordinates.
 * Accounting for the border (+1) */
static void draw_cell(WINDOW *w, Point p, const char *s, int pair) {
  wattron(w, COLOR_PAIR(pair) | A_BOLD);
  mvwaddstr(w, p.y + 1, p.x * CELL_W + 1, s);
  wattroff(w, COLOR_PAIR(pair) | A_BOLD);
}

static void draw(Game *g) {

  int elapsed = (int)(time(NULL) - g->start);
  move(HUD_ROW, 0);

  clrtoeol(); /* Clears the window to the right of cursor (all of it in this
                 instance) */

  mvprintw(HUD_ROW, 0, "GRAND THEFT APPLE Score: %d Time: %02d:%02d [%s%s]",
           g->score, elapsed / 60, elapsed % 60, g->mode.name,
           g->apple_flees ? "" : ", classic");

  werase(g->board); /* Erases the entire window */
  wattron(g->board, COLOR_PAIR(PAIR_BORDER));
  box(g->board, 0, 0);
  wattroff(g->board, COLOR_PAIR(PAIR_BORDER));

  draw_cell(g->board, g->apple.pos, APPLE_STR, PAIR_APPLE);

  /* Draw body first, head last */
  for (int i = g->snake.length - 1; i > 0; i--) {
    draw_cell(g->board, g->snake.body[i], SNAKE_BODY_STR, PAIR_SNAKE_BODY);
  }
  /* Draw the head */
  draw_cell(g->board, snake_head(&g->snake), SNAKE_HEAD_STR, PAIR_SNAKE_HEAD);

  wnoutrefresh(stdscr);   /* Refresh stdscr */
  wnoutrefresh(g->board); /* Refresh out window */

  doupdate(); /* Matches stdscr to g->board (actually refreshes)*/
}

/* ---------- GAME LOGIC ---------- */

static void handle_input(Game *g, int ch) {

  switch (ch) {
  case 'q':
    g->running = 0;
    break;
  case KEY_UP:
  case 'w':
    turn_snake(&g->snake, DIR_UP);
    break;

  case KEY_DOWN:
  case 's':
    turn_snake(&g->snake, DIR_DOWN);
    break;

  case KEY_LEFT:
  case 'a':
    turn_snake(&g->snake, DIR_LEFT);
    break;

  case KEY_RIGHT:
  case 'd':
    turn_snake(&g->snake, DIR_RIGHT);
    break;
  }
}

static void update(Game *g) {

  int rows = g->mode.rows;
  int cols = g->mode.cols;

  g->tick++;

  move_snake(&g->snake);

  if ((snake_hit_wall(&g->snake, g->mode.rows, g->mode.cols)) ||
      (snake_hit_self(&g->snake))) {

    g->running = 0;
    return;
  }

  if (apple_eaten(&g->apple, &g->snake)) {

    g->score++;
    grow_snake(&g->snake);

    /* Board is full: WIN */
    if (g->snake.length >= rows * cols) {

      g->running = 0;
      return;
    }
    respawn_apple(&g->apple, &g->snake, g->mode.rows, g->mode.cols);
    return;
  }

  if (g->apple_flees && g->tick % APPLE_MOVE_EVERY == 0) {
    flee_apple(&g->apple, &g->snake, rows, cols);
  }
}

static void game_over_screen(Game *g) {

  const char *msg = " GAME OVER - press any key ";

  int y = board_height(&g->mode) / 2;
  int x = board_width(&g->mode) - (int)strlen(msg) / 2;

  wattron(g->board, A_REVERSE | A_BOLD);

  mvwaddstr(g->board, y, x, msg);
  wattroff(g->board, A_REVERSE | A_BOLD);
  wrefresh(g->board);

  napms(GAME_OVER_PAUSE_MS); /* To make it so holding arrow keys doesn't skip it
                              */
  flushinp();                /* Throws away extra input */
  timeout(-1);
  getch();
}

/* ---------- main ---------- */

int main(int argc, char *argv[]) {

  srand((unsigned)time(NULL));
  init_curses();

  Game g = {0};
  parse_args(argc, argv, &g);

  wait_for_big_enough_terminal(&g.mode);
  g.board = make_board(&g.mode);

  init_snake(&g.snake, g.mode.rows, g.mode.cols);
  respawn_apple(&g.apple, &g.snake, g.mode.rows, g.mode.cols);

  g.start = time(NULL);
  g.running = 1;

  draw(&g);

  int quit = 0;

  while (g.running) {

    int ch = getch();

    if (ch == KEY_RESIZE) {

      wait_for_big_enough_terminal(&g.mode);
      delwin(g.board);
      g.board = make_board(&g.mode);
    }

    if (ch == 'q') {
      quit = 1;
    }

    handle_input(&g, ch);

    if (!g.running) {
      break;
    }

    update(&g);

    if (g.running) {
      draw(&g);
    }
  }

  if (!quit) {
    game_over_screen(&g);
  }

  delwin(g.board);
  endwin();
  printf("Game Over! Score: %d Time %lds\n", g.score,
         (long)(time(NULL) - g.start));

  return 0;
}
