/**
 * @file Score.cpp
 * @brief Implementation of the Score class.
 */

#include "Score.h"

Score::Score() : total_(0)
{
}

void Score::Add(int points)
{
  total_ += points;
}

int Score::GetTotal() const
{
  return total_;
}

void Score::Reset()
{
  total_ = 0;
}
