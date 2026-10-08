#include "Spider.h"
#include <raylib-cpp.hpp>

Spider::Spider(float x, float y, float size, int speed)
    : x_(x), y_(y), size_(size), speed_(speed), active_(true)
{
}

void Spider::Move(int horizontal_direction, int vertical_direction,
                  const Bounds &play_area)
{
    if (!active_)
    {
        return;
    }

    if (horizontal_direction != 0)
    {
        faces_left_ = horizontal_direction < 0;
    }

    x_ += horizontal_direction * speed_;
    y_ += vertical_direction * speed_;
    LimitMovement(play_area);
}

void Spider::LimitMovement(const Bounds &play_area)
{
    if (x_ < play_area.x)
    {
        x_ = play_area.x;
    }
    if (x_ + size_ > play_area.x + play_area.width)
    {
        x_ = play_area.x + play_area.width - size_;
    }
    if (y_ < play_area.y)
    {
        y_ = play_area.y;
    }
    if (y_ + size_ > play_area.y + play_area.height)
    {
        y_ = play_area.y + play_area.height - size_;
    }
}

void Spider::Draw() const
{
    if (!active_)
    {
        return;
    }

    raylib::Rectangle rectangle{x_, y_, size_, size_};
    rectangle.Draw(raylib::Color::Purple());
}

void Spider::Deactivate()
{
    active_ = false;
}

bool Spider::IsActive() const
{
    return active_;
}

bool Spider::FacesLeft() const
{
  return faces_left_;
}

float Spider::GetX() const
{
    return x_;
}

float Spider::GetY() const
{
    return y_;
}

Bounds Spider::GetBounds() const
{
    return {x_, y_, size_, size_};
}