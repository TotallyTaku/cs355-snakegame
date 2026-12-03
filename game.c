/*
 * Grand Theft Apple 6
 * @author: Kemuel Bermudez-Cotto
 * @author: David Lojewski
 *
 * Based on <ncurses.h> for CS355 Systems Programming class.
 * Fall 2026 course.
 */

#include <ncurses.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

/* ---------- Board Sizes ("resolutions") ----------*/

/*
 * Mode structure to hold the size of the board(playable area)
 * #TODO: There will be two modes based on terminal size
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

#define CELL_W 2    /* each cell is 2 characters wide so it looks square */
#define HUD_ROWS 1  /* LINE 1 is used to display the HUD like score and time */
#define TICK_MS 120 /* how often the game will update */

/* ---------- game state and information ---------- */

/* Structure: Point
 * Holds a (y,x) value on the board
 */
typedef struct {

  int y, x;
} Point;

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
  /* #TODO: snake body (Array of points + length), direction, apple Point*/
} Game;

/* ---------- setup ---------- */

/* Initializes the ncurses screen with all necessary information */
static void init_curses() {

  initscr();            /* Initialize the screen*/
  cbreak();             /* input from keys read immediately */
  noecho();             /* input not displayed on screen */
  curs_set(0);          /* Make cursor invisible */
  keypad(stdscr, TRUE); /* Allows the use of arrow keys */
  timeout(TICK_MS);     /* Max time allowed to wait until an update happens */
}

/* Facilitates mode picking by checking if argument 1.
 * Matches the name of either mode:
 * "standard" or "large"
 */
static int pick_mode(int argc, char *argv[]) {

  if (argc > 1) {
    for (size_t i = 0; i < sizeof(MODES) / sizeof(MODES[0]); i++) {
      if (strcmp(argv[1], MODES[i].name) == 0) {
        return (int)i;
      }
    }
  }
  return 0;
}

/* Check for whether the game fits in the current terinal size */
static int terminal_fits(const Mode *m) {

  /* Board needs to be rows+2 x cols*CELL_W+2(boarder) + the HUD */

  int need_y = m->rows + 2 + HUD_ROWS;
  int need_x = m->cols * CELL_W + 2;

  return LINES >= need_y && COLS >= need_x;
}

/* Continuously checks for whether the terminal fits */
static void wait_for_big_enough_terminal(const Mode *m) {

  timeout(-1); /* wait forever */

  while (!terminal_fits(m)) {

    clear(); /* clear the screen */
    mvprintw(0, 0, "Terminal too small for %s mode", m->name);
    mvprintw(1, 0, "Need %dx%d, have %dx%d", m->cols * CELL_W + 2,
             m->rows + 2 + HUD_ROWS, COLS, LINES);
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
  int height = m->rows + 2;
  int width = m->cols * CELL_W + 2;

  int y = HUD_ROWS + (LINES - HUD_ROWS - height) / 2; /* Centered */
  int x = (COLS - width) / 2;

  return newwin(height, width, y, x);
}

/* ---------- DRAWING TO THE SCREEN ---------- */

static void draw(Game *g) {

  int elapsed = (int)(time(NULL) - g->start);
  move(0, 0);

  clrtoeol(); /* Clears the window to the right of cursor (all of it in this
                 instance) */

  mvprintw(0, 0, "GRAND THEFT APPLE Score: %d Time: %02d:%02d [%s]", g->score,
           elapsed / 60, elapsed % 60, g->mode.name);

  werase(g->board); /* Erases the entire window */
  box(g->board, 0, 0);
  /* TODO: draw_cell() to draw apples and snake */

  wnoutrefresh(stdscr);   /* Refresh stdscr */
  wnoutrefresh(g->board); /* Refresh out window */

  doupdate(); /* Matches stdscr to g->board (actually refreshes)*/
}

/* Convert a board cell to window coordinates.
 * Accounting for the border (+1) */
static void draw_cell(WINDOW* w, Point p, const char* s){
  mvwaddstr(w, p.y +1, p.x * CELL_W+1, s);

}


/* ---------- GAME LOGIC ---------- */

static void handle_input(Game* g, int ch){

  switch(ch){
    case 'q': 
      g->running = 0;
      break;
    /* #TODO: Implement what keys do*/
    case 'KEY_UP':
      break;
    
    case 'DOWN':
      break;
    
    case 'LEFT':
      break;
    
    case 'RIGHT':
      break;
  }
}

static void update(Game* g){

 (void)g;
 /* TODO: move snake head one cell in current direction
    TODO: if head hits a wall or body make g->running = 0
    TODO: if head == apple then g->score++, grow(), respawn_apple()
    TODO: apple runs away 
  */


}


int main(int argc, char *argv[]) {

  srand((unsigned)time(NULL));
  init_curses();

  Game g = {0};
  g.mode = MODES[pick_mode(argc, argv)];

  wait_for_big_enough_terminal(&g.mode);
  g.board = make_board(&g.mode);
  g.start = time(NULL);
  g.running = 1;

  while (g.running) {

    int ch = getch();
    if (ch == KEY_RESIZE) {
      wait_for_big_enough_terminal(&g.mode);
      delwin(g.board);
      g.board = make_board(&g.mode);
    }

    /* TODO: handle_input(&g, ch) */
    /* TODO: update(&g)*/
    /* TODO: draw(&g) */
  }

  delwin(g.board);
  endwin();
  printf("Game Over! Score: %d Time %lds\n", g.score,
         (long)(time(NULL) - g.start));

  return 0;
}
