#include "Blaster.h"
using namespace raylib;

Blaster::Blaster(float x, float y, float width, float height, int speed)
    : x_(x), y_(y), width_(width), height_(height), speed_(speed),
      initial_x_(x), initial_y_(y)
{
}

void Blaster::LimitMovement(int playfield_width)
{
  if (x_ <= 0)
  {
    x_ = 0;
  }
  if (x_ + width_ >= playfield_width)
  {
    x_ = playfield_width - width_;
  }
}

void Blaster::Draw() const
{
  raylib::Rectangle blaster_rect{x_, y_, width_, height_};
  blaster_rect.Draw(raylib::Color::White());
}

void Blaster::Move(int direction, int playfield_width)
{
  x_ += direction * speed_;
  LimitMovement(playfield_width);
}

void Blaster::Reset()
{
  x_ = initial_x_;
  y_ = initial_y_;
}

void Blaster::Update(Window &window)
{
  int direction = 0;
  if (IsKeyDown(KEY_LEFT))
  {
    direction -= 1;
  }
  if (IsKeyDown(KEY_RIGHT))
  {
    direction += 1;
  }
  Move(direction, window.GetWidth());
}

float Blaster::GetX() const
{
  return x_;
}

float Blaster::GetY() const
{
  return y_;
}

float Blaster::GetWidth() const
{
  return width_;
}

float Blaster::GetHeight() const
{
  return height_;
}
