#include "Centipede.h"
#include <raylib-cpp.hpp>

Centipede::Centipede(float head_x, float head_y, int segment_count,
                     float segment_size, int speed, float row_height,
                     Direction initial_direction)
    : direction_(initial_direction), speed_(speed),
      segment_size_(segment_size), row_height_(row_height)
{
    int count = (segment_count > 0) ? segment_count : 1;
    float offset = (direction_ == Direction::kRight)
                       ? -segment_size_ : segment_size_;

    for (int i = 0; i < count; ++i)
    {
        segments_.push_back({head_x + i * offset, head_y});
    }
}

void Centipede::Update(int playfield_width,
                       const std::vector<Bounds> &obstacles)
{
    if (IsEliminated())
    {
        return;
    }

    float step = (direction_ == Direction::kRight) ? speed_ : -speed_;
    float next_x = segments_[0].x + step;
    Bounds next_head{next_x, segments_[0].y,
                     segment_size_, segment_size_};

    bool hit_obstacle = false;
    for (const Bounds &obstacle : obstacles)
    {
        if (Overlaps(next_head, obstacle))
        {
            hit_obstacle = true;
            break;
        }
    }

    if (next_x < 0 || next_x + segment_size_ > playfield_width ||
        hit_obstacle)
    {
        for (Segment &segment : segments_)
        {
            segment.y += row_height_;
        }
        direction_ = (direction_ == Direction::kRight)
                         ? Direction::kLeft : Direction::kRight;
    }
    else
    {
        for (Segment &segment : segments_)
        {
            segment.x += step;
        }
    }
}

void Centipede::Draw() const
{
    for (std::size_t i = 0; i < segments_.size(); ++i)
    {
        raylib::Color color = (i == 0)
                                 ? raylib::Color::Red()
                                 : raylib::Color::Green();
        raylib::Rectangle rectangle{
            segments_[i].x, segments_[i].y,
            segment_size_, segment_size_};
        rectangle.Draw(color);
    }
}

int Centipede::GetSegmentCount() const
{
    return static_cast<int>(segments_.size());
}

float Centipede::GetSegmentX(int index) const
{
    return segments_[index].x;
}

float Centipede::GetSegmentY(int index) const
{
    return segments_[index].y;
}

float Centipede::GetSegmentSize() const
{
    return segment_size_;
}

HitOutcome Centipede::RemoveSegmentIfHit(const Bounds &shot_bounds)
{
    for (std::size_t i = 0; i < segments_.size(); ++i)
    {
        Bounds segment_bounds{
            segments_[i].x, segments_[i].y,
            segment_size_, segment_size_
        };

        if (!Overlaps(shot_bounds, segment_bounds))
        {
            continue;
        }

        HitOutcome outcome;
        outcome.hit = true;
        outcome.hit_x = segments_[i].x;
        outcome.hit_y = segments_[i].y;

        if (i > 0 && i + 1 < segments_.size())
        {
            const Segment &rear_head = segments_[i + 1];
            int rear_count = static_cast<int>(segments_.size() - i - 1);

            outcome.new_centipede.emplace(
                rear_head.x, rear_head.y, rear_count,
                segment_size_, speed_, row_height_, direction_);

            outcome.new_centipede->segments_.assign(
                segments_.begin() + i + 1, segments_.end());
            segments_.erase(segments_.begin() + i, segments_.end());
        }
        else
        {
            segments_.erase(segments_.begin() + i);
        }

        return outcome;
    }

    return {};
}

bool Centipede::IsEliminated() const
{
    return segments_.empty();
}

bool Centipede::HasReachedRow(float row_y) const
{
    if (IsEliminated())
    {
        return false;
    }

    return segments_[0].y + segment_size_ >= row_y;
}