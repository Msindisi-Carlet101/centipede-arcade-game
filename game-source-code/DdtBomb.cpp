/**
 * @file DdtBomb.cpp
 * @brief DDT bomb collision and blast-area implementation.
 */

#include "DdtBomb.h"

#include <algorithm>
#include <raylib-cpp.hpp>

DdtBomb::DdtBomb(float x, float y, float size, float blast_radius)
    : x_(x), y_(y), size_(size), blast_radius_(blast_radius), active_(true)
{
}

bool DdtBomb::ExplodeIfHit(const Bounds &shot_bounds)
{
    if (!active_ || !Overlaps(shot_bounds, GetBounds()))
    {
        return false;
    }

    active_ = false;
    explosion_frames_ = kExplosionDuration;
    return true;
}

void DdtBomb::Update()
{
    if (explosion_frames_ > 0)
    {
        --explosion_frames_;
    }
}

void DdtBomb::Draw() const
{
    const int centre_x = static_cast<int>(x_ + size_ / 2.0f);
    const int centre_y = static_cast<int>(y_ + size_ / 2.0f);

    if (active_)
    {
        DrawCircle(centre_x, centre_y, size_ * 0.7f,
                   raylib::Color{255, 178, 35, 55});
        DrawCircle(centre_x, centre_y, size_ / 2.0f,
                   raylib::Color::Gold());
        DrawCircle(centre_x, centre_y, size_ * 0.28f,
                   raylib::Color{255, 236, 115, 255});
    }
    else if (explosion_frames_ > 0)
    {
        const float progress =
            1.0f - static_cast<float>(explosion_frames_) /
                       kExplosionDuration;
        DrawCircleLines(centre_x, centre_y, blast_radius_ * progress,
                        raylib::Color::Orange());
    }
}

bool DdtBomb::IsWithinBlast(const Bounds &bounds) const
{
    const float centre_x = x_ + size_ / 2.0f;
    const float centre_y = y_ + size_ / 2.0f;
    const float nearest_x =
        std::clamp(centre_x, bounds.x, bounds.x + bounds.width);
    const float nearest_y =
        std::clamp(centre_y, bounds.y, bounds.y + bounds.height);
    const float horizontal = centre_x - nearest_x;
    const float vertical = centre_y - nearest_y;

    return horizontal * horizontal + vertical * vertical <=
           blast_radius_ * blast_radius_;
}

bool DdtBomb::IsActive() const
{
    return active_;
}

bool DdtBomb::IsExploding() const
{
    return explosion_frames_ > 0;
}

bool DdtBomb::IsFinished() const
{
    return !active_ && explosion_frames_ == 0;
}

Bounds DdtBomb::GetBounds() const
{
    return {x_, y_, size_, size_};
}