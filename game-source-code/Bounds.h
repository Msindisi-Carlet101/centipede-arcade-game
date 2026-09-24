/**
 * @file Bounds.h
 * @brief A raylib-free axis-aligned rectangle, and an overlap test for it.
 */

#ifndef BOUNDS
#define BOUNDS

/**
 * @brief A plain axis-aligned rectangle, used to pass a game object's
 * position and size to another object for a collision check, without
 * coupling either object to the other or to raylib's own Rectangle type.
 */
struct Bounds
{
  float x;      /**< Horizontal position of the rectangle's top-left corner (pixels). */
  float y;      /**< Vertical position of the rectangle's top-left corner (pixels). */
  float width;  /**< Width of the rectangle (pixels). */
  float height; /**< Height of the rectangle (pixels). */
};

/**
 * @brief Returns true if two rectangles overlap with positive area.
 *
 * Rectangles whose edges merely touch, with no positive-area overlap, are
 * not considered a hit and this returns false.
 */
bool Overlaps(const Bounds &a, const Bounds &b);

#endif /* BOUNDS */
