#ifndef CENTIPEDE_H
#define CENTIPEDE_H

#include <vector>
#include <optional>
#include "Bounds.h"

struct HitOutcome;

class Centipede
{
public:
    enum class Direction { kLeft, kRight };

    Centipede(float head_x, float head_y, int segment_count,
              float segment_size, int speed, float row_height,
              Direction initial_direction);

    void Update(int playfield_width,
                const std::vector<Bounds> &obstacles = {});
    void Draw() const;

    int GetSegmentCount() const;
    float GetSegmentX(int index) const;
    float GetSegmentY(int index) const;
    float GetSegmentSize() const;
    HitOutcome RemoveSegmentIfHit(const Bounds &shot_bounds);
    bool IsEliminated() const;
    bool HasReachedRow(float row_y) const;

private:
    struct Segment
    {
        float x;
        float y;
    };

    std::vector<Segment> segments_;
    Direction direction_;
    int speed_;
    float segment_size_;
    float row_height_;
};

struct HitOutcome
{
    bool hit = false;
    float hit_x = 0;
    float hit_y = 0;
    std::optional<Centipede> new_centipede;
};

#endif