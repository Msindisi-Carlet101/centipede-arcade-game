/**
 * @file DdtBomb.h
 * @brief Stationary, shot-triggered DDT bomb declaration.
 */

#ifndef DDT_BOMB_H
#define DDT_BOMB_H

#include "Bounds.h"

class DdtBomb
{
public:
    DdtBomb(float x, float y, float size, float blast_radius);

    bool ExplodeIfHit(const Bounds &shot_bounds);
    void Update();
    void Draw() const;

    bool IsWithinBlast(const Bounds &bounds) const;
    bool IsActive() const;
    bool IsExploding() const;
    bool IsFinished() const;
    Bounds GetBounds() const;

private:
    float x_;
    float y_;
    float size_;
    float blast_radius_;
    bool active_;
    int explosion_frames_ = 0;

    static constexpr int kExplosionDuration = 15;
};

#endif /* DDT_BOMB_H */
