/**
 * @file LaserShot.cpp
 * @brief Implementation of the LaserShot's movement and drawing logic.
 */

#include "LaserShot.h"
#include <raylib-cpp.hpp>
using namespace raylib;

LaserShot::LaserShot(float x, float y, float width, float height, int speed)
    : x_(x), y_(y), width_(width), height_(height), speed_(speed), active_(true)
{
}

void LaserShot::Update()
{
  if (!active_)
  {
    return;
  }

  y_ -= speed_;

  if (y_ + height_ <= 0)
  {
    active_ = false;
  }
}

void LaserShot::Draw() const
{
  if (!active_)
  {
    return;
  }
  raylib::Rectangle shot_rect{x_, y_, width_, height_};
  shot_rect.Draw(raylib::Color::Yellow());
}

bool LaserShot::IsActive() const
{
  return active_;
}

void LaserShot::Deactivate()
{
  active_ = false;
}

float LaserShot::GetX() const
{
  return x_;
}

float LaserShot::GetY() const
{
  return y_;
}

float LaserShot::GetWidth() const
{
  return width_;
}

float LaserShot::GetHeight() const
{
  return height_;
}

Bounds LaserShot::GetBounds() const
{
  return Bounds{x_, y_, width_, height_};
}
