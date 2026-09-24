/**
 * @file LaserShot.h
 * @brief Declaration of the LaserShot class representing a single fired laser shot.
 */

#ifndef LASER_SHOT
#define LASER_SHOT

#include "Bounds.h"

/**
 * @brief Represents a single laser shot fired upward by the blaster.
 *
 * Once fired, a shot moves upward at a constant speed on its own; unlike the
 * blaster it takes no keyboard input, so there is no need to split Update()
 * from a separate movement method. A shot becomes inactive once its bottom
 * edge has fully passed above the top of the screen, or once something
 * outside the class (collision logic, added in a later milestone) calls
 * Deactivate(). Once inactive, Update() does nothing, so a spent shot can
 * never move again. Movement uses only plain numeric values, so it can be
 * exercised directly in unit tests without opening a raylib window; Draw()
 * is the one member that depends on raylib, kept in the .cpp file only.
 */
class LaserShot
{
public:
  /**
   * @brief Constructs an active laser shot at the given position and size.
   * @param x Horizontal position of the shot's top-left corner (pixels).
   * @param y Vertical position of the shot's top-left corner (pixels).
   * @param width Width of the shot (pixels).
   * @param height Height of the shot (pixels).
   * @param speed Upward movement speed of the shot (pixels per frame).
   */
  LaserShot(float x, float y, float width, float height, int speed);

  /** @brief Draws the shot to the screen; draws nothing if inactive. */
  void Draw() const;

  /**
   * @brief Moves the shot upward by its speed and deactivates it once fully
   * off-screen. Does nothing if the shot is already inactive.
   */
  void Update();

  /** @brief Returns whether the shot is still active (on-screen and not yet hit). */
  bool IsActive() const;

  /** @brief Marks the shot as inactive, e.g. once a collision has been detected. */
  void Deactivate();

  /** @brief Returns the shot's current horizontal position (pixels). */
  float GetX() const;

  /** @brief Returns the shot's current vertical position (pixels). */
  float GetY() const;

  /** @brief Returns the shot's width (pixels), for later collision checks. */
  float GetWidth() const;

  /** @brief Returns the shot's height (pixels), for later collision checks. */
  float GetHeight() const;

  /** @brief Returns the shot's current position and size as a Bounds, for collision checks. */
  Bounds GetBounds() const;

private:
  float x_;      /**< Horizontal position of the shot's top-left corner (pixels). */
  float y_;      /**< Vertical position of the shot's top-left corner (pixels). */
  float width_;  /**< Width of the shot (pixels). */
  float height_; /**< Height of the shot (pixels). */
  int speed_;    /**< Upward movement speed of the shot (pixels per frame). */
  bool active_;  /**< Whether the shot is still in play. */
};

#endif /* LASER_SHOT */
