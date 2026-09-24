/**
 * @file Score.h
 * @brief Declaration of the Score class.
 */

#ifndef SCORE
#define SCORE

/**
 * @brief Tracks the player's accumulated score.
 *
 * A plain counter with no raylib dependency at all, so it is fully
 * testable with doctest; main.cpp is responsible for actually drawing the
 * score to the screen.
 */
class Score
{
public:
  /** @brief Constructs a score starting at zero. */
  Score();

  /** @brief Adds the given number of points to the total. */
  void Add(int points);

  /** @brief Returns the accumulated total. */
  int GetTotal() const;

  /** @brief Resets the total back to zero. */
  void Reset();

private:
  int total_; /**< The accumulated score. */
};

#endif /* SCORE */
