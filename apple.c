#include <stdlib.h>
#include "apple.h"

void respawn_apple(Apple* a, const Snake* s, int rows, int cols){
    Point p;

    do {
        p.y = rand() % rows;
        p.x = rand() % cols;
    } while (snake_occupies(s,p));

    a->pos = p;
}

int apple_eaten(const Apple* a, const Snake* s){

    return points_equal(a->pos, snake_head(s));
}