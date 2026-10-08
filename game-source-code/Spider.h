#ifndef SPIDER_H
#define SPIDER_H

#include "Bounds.h"

class Spider
{
public:
    Spider(float x, float y, float size, int speed);

    void Move(int horizontal_direction, int vertical_direction,
              const Bounds &play_area);
    void Draw() const;
    void Deactivate();

    bool IsActive() const;
    bool FacesLeft() const;
    float GetX() const;
    float GetY() const;
    Bounds GetBounds() const;

private:
    void LimitMovement(const Bounds &play_area);

    float x_;
    float y_;
    float size_;
    int speed_;
    bool active_;
    bool faces_left_ = false;
};

#endif