#include <stdio.h>
#include <stdlib.h>
#include <ncurses.h>
#include <string.h>
#include <unistd.h>
#include <time.h>


void rainItOnEm(int);

int main(int argc, char *argv[])
{

  if (argc < 2){
    printf("Usage: %s <number>(time delayed)\n", argv[0]);
    return -1;
  }

  // Convert argv[1] to a usable int
  char* endptr;
  long val = strtol(argv[1], &endptr, 10);
  int time = (int)val;




  rainItOnEm(time);

  refresh();        // Push buffer to the actual screen
  getch();          // Wait for user input
  endwin();         // Restore normal terminal behavior

  return EXIT_SUCCESS;
}



void rainItOnEm(int time_delay){

  initscr();          // start curses
  cbreak();           // Disable line buffering
  noecho();           // Don't echo key presses
  curs_set(0);        // Hide the cursor

  int max_y, max_x;
  getmaxyx(stdscr, max_y, max_x);

  char message[max_x];

  srand(time(NULL));

  for (int i=0; i < max_x -1; i++){
    int random_num = rand() % 2;
    //printf("%d ", random_num);
    message[i] = (char)random_num;
  }

  int msg_len = strlen(message);

  // check if the terminal meets a minimum resolution
  if (max_x < 40 || max_y < 10){
    mvprintw(0,0, "Terminal is too small! Resize to at least %dx%d", max_x,max_y);
    return;
  }

  // begin message at 1 line above the top.

  //int start_y = max_y / 2; //center of the screen vertically
  int start_y = 0;
  int start_x = (max_x - msg_len) / 2; //center out the text

  mvprintw(start_y, start_x, "%s", message);
  refresh();

  while (start_y <= max_y) {

    //mvprintw(start_y, start_x, "%s", msg);

    insertln(); // inserts a new line at top of screen

    // Display the current resolution in the bottom left corner
    //mvprintw(max_y-1, 0, "size: %d cols %d rows", max_x, max_y);
    refresh();
    usleep(time_delay * 1000); // this will be changed based on argv[1]

    start_y ++;

  }

}