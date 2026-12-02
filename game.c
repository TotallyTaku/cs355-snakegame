#include <ncurses.h>
#include <panel.h>
#include <unistd.h>
#include <signal.h>
#include <sys/time.h>


const int FPS = 60;
const char SNAKE_CHARACTER = 'o';

int WIDTH, HEIGHT;
int multiplier = 0;

void setup();
void custom_func(int);
void timer_func();
void print_border();
void custom_ui(int score, int size);

int main (){
    
    setup();
     
    // signal(SIGALRM, custom_func);
    clear();
    alarm(5);

    //Example for coloring using color block made below
    attron(COLOR_PAIR(1));
    mvprintw(5, 5, "GREEN SNAKE");
    attroff(COLOR_PAIR(1));

    timer_func();
    print_border();
    custom_ui(0, 0);
    // HANG BEFORE WINDOW/ GAME TERMINATION
    getch();
    endwin();
    
    return 0;
}


void setup(){

    initscr();      // initialize screen
    clear();

    //color block
    if (has_colors()) {
        start_color();

        init_pair(1, COLOR_GREEN, COLOR_BLACK);  // Snake
        init_pair(2, COLOR_RED, COLOR_BLACK);    // Food
        init_pair(3, COLOR_YELLOW, COLOR_BLACK); // Border
    }
    //end color block

    getmaxyx(stdscr, HEIGHT, WIDTH);
    clear();        // clear screen of anything
}


void custom_func(int signum){

    mvaddstr(2*multiplier,2*multiplier, "Alarm Triggered");
    multiplier++;
    refresh();
}


void print_border(){
                                      //changed the way border is portrayed, 
    for (int i=0; i < WIDTH; i++){    //change if causes future problems
        mvaddch(0, i, '#');
        mvaddch(HEIGHT - 1, i, '#');
    }
    for (int j = 0; j < HEIGHT; j++){
        mvaddch(j, 0, '#');
        mvaddch(j, WIDTH - 1, '#');
    }
        sleep(0.5);
        refresh();
    }

    // Custom UI function for displaying ui elements; placeholder stats
void custom_ui(int score, int size) {                   
    mvprintw(HEIGHT - 4, 0, "Score: %d", score);       
    mvprintw(HEIGHT - 3, 0, "Length: %d", size);
    mvprintw(HEIGHT - 2, 0, "Press 'q' to go bye bye!");
}

void timer_func(){
    struct itimerval timer;
    timer.it_interval.tv_sec = 3;
    timer.it_interval.tv_usec = 0;
    timer.it_value.tv_sec = 1;
    timer.it_value.tv_usec = 0;
    
    setitimer(ITIMER_REAL, &timer, NULL);

}