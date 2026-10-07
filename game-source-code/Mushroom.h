/**
 * @file Mushroom.h
 * @brief Declaration of the Mushroom class.
 */

#ifndef MUSHROOM
#define MUSHROOM

#include "Bounds.h"

/**
 * @brief Represents a stationary mushroom obstacle.
 *
 * A mushroom survives up to three laser hits and is destroyed on the
 * fourth. A Centipede reverses on colliding with any mushroom, destroyed
 * or not - destroyed mushrooms are removed by whichever code owns the
 * mushroom vector (main.cpp) once IsDestroyed() is true, not by this class
 * itself.
 */
class Mushroom
{
public:
  /**
   * @brief Constructs a fresh, undamaged mushroom at the given position.
   * @param x Horizontal position of the mushroom's top-left corner (pixels).
   * @param y Vertical position of the mushroom's top-left corner (pixels).
   * @param size Width and height of the square mushroom (pixels).
   */
  Mushroom(float x, float y, float size);

  /** @brief Draws the mushroom to the screen. */
  void Draw() const;

  /** @brief Returns the mushroom's position and size as a Bounds, for collision checks. */
  Bounds GetBounds() const;

  /** @brief Returns the mushroom's horizontal position (pixels). */
  float GetX() const;

  /** @brief Returns the mushroom's vertical position (pixels). */
  float GetY() const;

  /**
   * @brief Registers a laser hit on this mushroom. A hit after the
   * mushroom is already destroyed is not counted and returns false, since
   * it is not the hit that destroyed it.
   * @return true if this hit was the fourth, destroying the mushroom.
   */
  bool RegisterHit();

/** @brief Returns true once the mushroom has been hit four times. */
bool IsDestroyed() const;

/** @brief Returns the current damage stage, from 0 (fresh) to 4 (destroyed). */
int GetDamageLevel() const;

void Poison();
bool IsPoisonous() const;

private:
  float x_;         /**< Horizontal position of the mushroom's top-left corner (pixels). */
  float y_;         /**< Vertical position of the mushroom's top-left corner (pixels). */
  float size_;      /**< Width and height of the square mushroom (pixels). */
  int hit_count_;   /**< Number of laser hits registered so far. */
  bool poisonous_ = false;
};

#endif /* MUSHROOM */
