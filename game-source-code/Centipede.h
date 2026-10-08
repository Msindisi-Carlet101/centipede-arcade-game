#ifndef CENTIPEDE_H
#define CENTIPEDE_H

#include <vector>
#include <optional>
#include "Bounds.h"
#include <deque>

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
    void Update(int playfield_width, int playfield_height,
                const std::vector<Bounds> &obstacles = {});
    void UpdateWithPoison(int playfield_width, int playfield_height,
                          const std::vector<Bounds> &obstacles,
                          const std::vector<Bounds> &poisonous_mushrooms);
    void Draw() const;

    int GetSegmentCount() const;
    float GetSegmentX(int index) const;
    float GetSegmentY(int index) const;
    float GetSegmentSize() const;
    bool Intersects(const Bounds &bounds) const;
    void Eliminate();
    HitOutcome RemoveSegmentIfHit(const Bounds &shot_bounds);
    bool IsEliminated() const;
    bool HasReachedRow(float row_y) const;
    bool IsDiving() const;
    bool FacesLeft() const;

private:
    struct Segment
    {
        float x;
        float y;
    };

    void SeedTrailQueues();
    void AdvanceTrail(const std::vector<Segment> &positions_before_move);

    std::vector<Segment> segments_;
    Direction direction_;
    bool moving_up_ = false;
    bool diving_ = false;
    int speed_;
    float segment_size_;
    float row_height_;
    int delay_frames_;
    std::vector<std::deque<Segment>> trail_queues_;
};

struct HitOutcome
{
    bool hit = false;
    float hit_x = 0;
    float hit_y = 0;
    std::optional<Centipede> new_centipede;
};

#endif