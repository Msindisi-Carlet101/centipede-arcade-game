/**
 * @file Scorpion.cpp
 * @brief Implementation of horizontal Scorpion movement.
 */

#include "Scorpion.h"

#include <raylib-cpp.hpp>

Scorpion::Scorpion(float x, float y, float size, int speed,
                   int horizontal_direction)
    : x_(x), y_(y), size_(size), speed_(speed),
      horizontal_direction_(horizontal_direction < 0 ? -1 : 1),
      active_(true)
{
}

void Scorpion::Update(int playfield_width)
{
  if (!active_)
  {
    return;
  }

  x_ += horizontal_direction_ * speed_;

  if (x_ + size_ < 0 || x_ > playfield_width)
  {
    active_ = false;
  }
}

void Scorpion::Draw() const
{
  if (!active_)
  {
    return;
  }

  raylib::Rectangle body{x_, y_ + size_ * 0.3f, size_, size_ * 0.4f};
  body.Draw(raylib::Color::Purple());

  raylib::Rectangle tail{x_ + size_ * 0.1f, y_, size_ * 0.2f, size_};
  tail.Draw(raylib::Color::Magenta());
}

bool Scorpion::IsActive() const
{
  return active_;
}

bool Scorpion::FacesLeft() const
{
  return horizontal_direction_ < 0;
}

void Scorpion::Deactivate()
{
  active_ = false;
}

Bounds Scorpion::GetBounds() const
{
  return {x_, y_, size_, size_};
}