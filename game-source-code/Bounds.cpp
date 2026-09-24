/**
 * @file Bounds.cpp
 * @brief Implementation of the Bounds overlap test.
 */

#include "Bounds.h"

bool Overlaps(const Bounds &a, const Bounds &b)
{
  // Two rectangles fail to overlap if one lies entirely to one side of the
  // other on either axis; edges merely touching (equal, not crossing) still
  // counts as separated here, so a zero-area touch is not a hit.
  bool separated = (a.x + a.width <= b.x) ||
                   (b.x + b.width <= a.x) ||
                   (a.y + a.height <= b.y) ||
                   (b.y + b.height <= a.y);
  return !separated;
}
