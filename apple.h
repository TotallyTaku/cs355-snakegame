#ifndef APPLE_H
#define APPLE_H

#include "point.h"
#include "snake.h"

/* Structure: Apple
 * Holds a Point structure as position 
*/
typedef struct {
    Point pos;
} Apple;

/* Spawn the apple on a random cell inside the rows x cols board
 * So long as the snake is not on the cell.
 * Calls srand() initially 
*/
void respawn_apple(Apple* a, const Snake* s, int rows, int cols);

/* Returns 1 if the snake's head is on the apple. */
int apple_eaten(const Apple* a, const Snake* s);

#endif