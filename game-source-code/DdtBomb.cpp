/**
 * @file DdtBomb.cpp
 * @brief DDT bomb collision and blast-area implementation.
 */

#include "DdtBomb.h"

#include <algorithm>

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