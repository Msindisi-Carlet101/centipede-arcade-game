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

// Each hit cuts another visible bite from the cap.
if (GetDamageLevel() >= 1)
{
  DrawCircle(static_cast<int>(x_ + size_ * 0.82f),
             static_cast<int>(y_ + size_ * 0.30f),
             size_ * 0.16f, raylib::Color::Black());
}
if (GetDamageLevel() >= 2)
{
  DrawCircle(static_cast<int>(x_ + size_ * 0.24f),
             static_cast<int>(y_ + size_ * 0.38f),
             size_ * 0.14f, raylib::Color::Black());
}
if (GetDamageLevel() >= 3)
{
  DrawCircle(static_cast<int>(x_ + size_ * 0.52f),
             static_cast<int>(y_ + size_ * 0.12f),
             size_ * 0.13f, raylib::Color::Black());
}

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

int Mushroom::GetDamageLevel() const
{
  return hit_count_;
}

void Mushroom::Poison()
{
  poisonous_ = true;
}

bool Mushroom::IsPoisonous() const
{
  return poisonous_;
}