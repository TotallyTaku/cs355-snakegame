#include "snake.h"

void init_snake(Snake *s, int rows, int cols) {

  s->length = SNAKE_START_LENGTH;
  s->dir = DIR_RIGHT;
  s->next_dir = DIR_RIGHT;

  /* head starts centered and the body starts off to the left */
  for (int i = 0; i < s->length; i++) {
    s->body[i].y = rows / 2;
    s->body[i].x = cols / 2 - i;
  }
}

static int is_opposite(Direction a, Direction b) {

  return ((a == DIR_UP && b == DIR_DOWN) || (a == DIR_DOWN && b == DIR_UP) ||
          (a == DIR_LEFT && b == DIR_RIGHT) ||
          (a == DIR_RIGHT && b == DIR_LEFT));
}

void turn_snake(Snake *s, Direction d) {

  /* Compare against the direction we last moved in. */
  if (!is_opposite(s->dir, d)) {
    s->next_dir = d;
  }
}

void move_snake(Snake *s) {

  s->dir = s->next_dir; /* Update the direction to the new one */

  /* Iterate through the entire length */
  /* i > 0 so it doesnt mess with the head */
  for (int i = s->length - 1; i > 0; i--) {
    s->body[i] = s->body[i - 1];
  }

  /* move the head */
  switch (s->dir) {
  case DIR_UP:
    s->body[0].y--;
    break;

  case DIR_DOWN:
    s->body[0].y++;
    break;

  case DIR_LEFT:
    s->body[0].x--;
    break;

  case DIR_RIGHT:
    s->body[0].x++;
    break;
  }
}

Point snake_head(const Snake *s) { return s->body[0]; }

void grow_snake(Snake *s) {

  if (s->length >= SNAKE_MAX_LENGTH) {
    return;
  } /* Stay within Array */

  /* The new tail starts on top of the old tail.
   * On the next move_snake() the old tail moves forward,
   * and the new one stays put, so the snake
   * is just one cell longer
   */
  s->body[s->length] = s->body[s->length - 1];
  s->length++;
}

int snake_hit_wall(const Snake *s, int rows, int cols) {

  Point head = s->body[0];

  /* Checks for all bounds */
  return head.y < 0 || head.y >= rows || head.x < 0 || head.x >= cols;
}

int snake_hit_self(const Snake *s) {

  for (int i = 1; i < s->length; i++) {

    if (points_equal(s->body[0], s->body[i])) {
      return 1;
    }
  }
  return 0;
}

int snake_occupies(const Snake *s, Point p) {

  for (int i = 0; i < s->length; i++) {
    if (points_equal(s->body[i], p)) {
      return 1;
    }
  }
  return 0;
}
