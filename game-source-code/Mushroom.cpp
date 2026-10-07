/**
 * @file Mushroom.cpp
 * @brief Implementation of the Mushroom's drawing and bounds logic.
 */

#include "Mushroom.h"
#include <raylib-cpp.hpp>
using namespace raylib;

Mushroom::Mushroom(float x, float y, float size)
    : x_(x), y_(y), size_(size), hit_count_(0)
{
}

void Mushroom::Draw() const
{
  if (poisonous_)
  {
    DrawCircle(static_cast<int>(x_ + size_ / 2.0f),
               static_cast<int>(y_ + size_ / 2.0f), size_ * 0.7f,
               raylib::Color{183, 78, 255, 75});
  }
  // A cap-and-stem silhouette instead of a plain square.
  float radius = size_ / 2.0f;
  float cap_center_x = x_ + radius;
  float cap_center_y = y_ + radius * 0.7f;
  DrawCircle(static_cast<int>(cap_center_x), static_cast<int>(cap_center_y),
             radius, raylib::Color::Beige());

  raylib::Rectangle stem{x_ + size_ * 0.35f, y_ + size_ * 0.55f, size_ * 0.3f, size_ * 0.45f};
  stem.Draw(raylib::Color::Brown());
}

Bounds Mushroom::GetBounds() const
{
  return Bounds{x_, y_, size_, size_};
}

float Mushroom::GetX() const
{
  return x_;
}

float Mushroom::GetY() const
{
  return y_;
}

bool Mushroom::RegisterHit()
{
  if (IsDestroyed())
  {
    return false; // already destroyed; this hit is not the one that destroyed it
  }
  ++hit_count_;
  return IsDestroyed();
}

bool Mushroom::IsDestroyed() const
{
  return hit_count_ >= 4;
}

void Mushroom::Poison()
{
  poisonous_ = true;
}

bool Mushroom::IsPoisonous() const
{
  return poisonous_;
}