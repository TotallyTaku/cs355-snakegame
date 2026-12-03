#ifndef SNAKE_H
#define SNAKE_H

#include "point.h"

#define SNAKE_MAX_LENGTH 4096
#define SNAKE_START_LENGTH 4

typedef enum { DIR_UP, DIR_DOWN, DIR_LEFT, DIR_RIGHT } Direction;

typedef struct {

  Point body[SNAKE_MAX_LENGTH]; /* body[0] is the head of snake */
  int length;
  Direction dir;      /* direction of the last move from snake */
  Direction next_dir; /* direction for the next move */
} Snake;

/* Place the snake in the middle of the board, facing right */
void init_snake(Snake *s, int rows, int cols);

/* Make the snake turn */
void turn_snake(Snake *s, Direction d);

/* Move the snake one cell forward */
void move_snake(Snake *s);

/* Add one segment to the tail.
 * Does nothing once SNAKE_MAX_LENGTH is reached.*/
void grow_snake(Snake *s);

Point snake_head(const Snake *s);

/* Returns 1 if the head goes outside the board */
int snake_hit_wall(const Snake *s, int rows, int cols);

/* Returns 1 if the snake's body hits itself */
int snake_hit_self(const Snake *s);

/* Returns 1 if a segment of the snake's body collides with apple.
 * Used with respawn_apple()
 */
int snake_occupies(const Snake *s, Point p);

#endif
