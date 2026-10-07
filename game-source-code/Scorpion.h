/**
 * @file Scorpion.h
 * @brief Declaration of a horizontal Scorpion enemy.
 */

#ifndef SCORPION_H
#define SCORPION_H

#include "Bounds.h"

/**
 * @brief Moves horizontally across the playfield and can poison mushrooms.
 *
 * Poisoning and game-loop spawning are added in a later integration commit.
 */
class Scorpion
{
public:
  Scorpion(float x, float y, float size, int speed,
           int horizontal_direction);

  void Update(int playfield_width);
  void Draw() const;

  bool IsActive() const;
  bool FacesLeft() const;
  void Deactivate();
  Bounds GetBounds() const;

private:
  float x_;
  float y_;
  float size_;
  int speed_;
  int horizontal_direction_;
  bool active_;
};

#endif /* SCORPION_H */