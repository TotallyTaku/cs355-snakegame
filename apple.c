#include "apple.h"
#include "snake.h"
#include <stdlib.h>

void respawn_apple(Apple *a, const Snake *s, int rows, int cols) {
  Point p;

  do {
    p.y = rand() % rows;
    p.x = rand() % cols;
  } while (snake_occupies(s, p));

  a->pos = p;
}

static int distance(Point a, Point b) {
  return abs(a.y - b.y) + abs(a.x - b.x);
}

static int in_bounds(Point p, int rows, int cols) {

  return p.y >= 0 && p.y < rows && p.x >= 0 && p.x < cols;
}

void flee_apple(Apple *a, const Snake *s, int rows, int cols) {

  Point head = snake_head(s);

  /* Snake is far away */
  if (distance(a->pos, head) > APPLE_FLEE_RADIUS) {
    return;
  }

  /* Snake is within radius */
  static const Point STEPS[] = {{0, 0}, {-1, 0}, {1, 0}, {0, -1}, {0, 1}};

  const int NUM_STEPS = sizeof(STEPS) / sizeof(STEPS[0]);

  Point best = a->pos;
  int best_dist = -1;
  int ties = 0;

  for (int i = 0; i < NUM_STEPS; i++) {
    Point p = {a->pos.y + STEPS[i].y, a->pos.x + STEPS[i].x};

    if (!in_bounds(p, rows, cols) || snake_occupies(s, p)) {
      continue;
    }

    int d = distance(p, head);
    if (d > best_dist) {
      best = p;
      best_dist = d;
      ties = 1;
    } else if (d == best_dist) {
      /* If there is an equally good option.
       * Pick them at random
       */
      ties++;
      if (rand() % ties == 0) {
        best = p;
      }
    }
  }
  /* if every option is blocked, the best position is the current position */
  a->pos = best;
}

int apple_eaten(const Apple *a, const Snake *s) {

  return points_equal(a->pos, snake_head(s));
}
