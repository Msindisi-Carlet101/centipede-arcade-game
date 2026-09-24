/**
 * @file Lives.h
 * @brief Declaration of the Lives class.
 */

#ifndef LIVES
#define LIVES

/**
 * @brief Tracks the player's remaining lives.
 *
 * A plain counter with no raylib dependency at all, so it is fully
 * testable with doctest; main.cpp is responsible for actually drawing the
 * remaining lives to the screen and for deciding what happens when the
 * blaster is hit (respawn, or - once IsGameOver() is true - end the game).
 */
class Lives
{
public:
  /** @brief Constructs a Lives tracker with the given starting count. */
  explicit Lives(int starting_lives);

  /** @brief Removes one life. Does nothing further once already at zero. */
  void LoseLife();

  /** @brief Resets the remaining count back to the given starting count. */
  void Reset(int starting_lives);

  /** @brief Returns the number of lives remaining. */
  int GetRemaining() const;

  /** @brief Returns true once no lives remain. */
  bool IsGameOver() const;

private:
  int remaining_; /**< The number of lives remaining. */
};

#endif /* LIVES */
