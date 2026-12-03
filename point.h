#ifndef POINT_H
#define POINT_H

/* Structure: Point
 * Holds a cell with (y,x) value on the board
 */
typedef struct {

  int y, x;
} Point;

/* Function that checks if a point is equal or not
 * Added the inlining optimization to improve performance
 */
static inline int points_equal(Point a, Point b){
    return a.y == b.y && a.x == b.x;
}

#endif
