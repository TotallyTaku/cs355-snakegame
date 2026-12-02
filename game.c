/*
 * Grand Theft Apple 6
 * @author: Kemuel Bermudez-Cotto
 * @author: David FILL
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

int main() {

  setup();

  signal(SIGALRM, custom_func);
  clear();
  alarm(5);

  timer_func();
  print_border();
  // HANG BEFORE WINDOW/ GAME TERMINATION
  getch();
  endwin();

  return 0;
}

void setup() {

  initscr(); // initialize screen
  clear();   // clear screen of anything
}

void custom_func(int signum) {

  mvaddstr(2 * multiplier, 2 * multiplier, "Alarm Triggered");
  multiplier++;
  refresh();
}

void print_border() {

  for (int i = 1; i < WIDTH; i++) {
    for (int j = 1; i < HEIGHT; j++) {

      // TOP BORDER
      if (i == 1) {
        move(j, i);
        addch('#');
      }

      // BOTTOM BORDER
      if (i == WIDTH - 1) {
        move(j, i);
        addch('#');
      }
    }
    sleep(0.5);
    refresh();
  }
}

void timer_func() {
  struct itimerval timer;
  timer.it_interval.tv_sec = 3;
  timer.it_interval.tv_usec = 0;
  timer.it_value.tv_sec = 1;
  timer.it_value.tv_usec = 0;

  setitimer(ITIMER_REAL, &timer, NULL);
}
