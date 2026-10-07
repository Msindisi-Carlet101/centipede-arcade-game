#ifndef BLASTER
#define BLASTER
#include "Bounds.h"
#include <raylib-cpp.hpp>

class Blaster
{
public:
  /**
   * @brief Constructs a blaster at the given position and size.
   * @param x Horizontal position of the blaster's top-left corner (pixels).
   * @param y Vertical position of the blaster's top-left corner (pixels).
   * @param width Width of the blaster (pixels).
   * @param height Height of the blaster (pixels).
   * @param speed Movement speed of the blaster (pixels per frame).
   */
  Blaster(float x, float y, float width, float height, int speed);

  /** @brief Draws the blaster to the screen. */
  void Draw() const;

  /**
   * @brief Polls the LEFT and RIGHT arrow keys and moves the blaster accordingly.
   * @param window The game window, used only to obtain the playfield width.
   */
  void Update(raylib::Window &window);

  /**
   * @brief Moves the blaster by one step in the given direction and clamps it to the playfield.
   * @param direction -1 to move left, +1 to move right, 0 for no movement.
   * @param playfield_width Width of the playable area (pixels).
   */
  void Move(int direction, int playfield_width);

  /**
   * @brief Moves in two dimensions and clamps the entire Blaster to a play area.
   */
  void Move(int horizontal_direction, int vertical_direction,
            const Bounds &play_area);

  /** @brief Returns the blaster to the starting position it was constructed with. */
  void Reset();

  /** @brief Returns the blaster's current horizontal position (pixels). */
  float GetX() const;

  /** @brief Returns the blaster's current vertical position (pixels). */
  float GetY() const;

  /** @brief Returns the blaster's width (pixels), for later collision checks. */
  float GetWidth() const;

  /** @brief Returns the blaster's height (pixels), for later collision checks. */
  float GetHeight() const;

private:
  /**
   * @brief Clamps the blaster's horizontal position to keep it within the playfield.
   * @param playfield_width Width of the playable area (pixels).
   */
  void LimitMovement(int playfield_width);
  void LimitMovement(const Bounds &play_area);

  float x_;      /**< Horizontal position of the blaster's top-left corner (pixels). */
  float y_;      /**< Vertical position of the blaster's top-left corner (pixels). */
  float width_;  /**< Width of the blaster (pixels). */
  float height_; /**< Height of the blaster (pixels). */
  int speed_;    /**< Movement speed of the blaster (pixels per frame). */
  float initial_x_; /**< Horizontal position the blaster was constructed at, restored by Reset(). */
  float initial_y_; /**< Vertical position the blaster was constructed at, restored by Reset(). */
};

#endif /* BLASTER */
