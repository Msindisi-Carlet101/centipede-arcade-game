/**
 * @file Lives.cpp
 * @brief Implementation of the Lives class.
 */

#include "Lives.h"

Lives::Lives(int starting_lives) : remaining_(starting_lives)
{
}

void Lives::LoseLife()
{
  if (remaining_ > 0)
  {
    --remaining_;
  }
}

void Lives::Reset(int starting_lives)
{
  remaining_ = starting_lives;
}

int Lives::GetRemaining() const
{
  return remaining_;
}

bool Lives::IsGameOver() const
{
  return remaining_ <= 0;
}
