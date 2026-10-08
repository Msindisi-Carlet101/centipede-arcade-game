#include "Centipede.h"
#include <raylib-cpp.hpp>
#include <algorithm>
#include <cmath>
#include <limits>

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

    int effective_speed = std::max(1, speed_);
    delay_frames_ = std::max(
        0, static_cast<int>(std::round(segment_size_ / effective_speed)) - 1);
    trail_queues_.resize(segments_.size() - 1);
    SeedTrailQueues();
}

void Centipede::SeedTrailQueues()
{
    int step = (direction_ == Direction::kRight) ? speed_ : -speed_;

    for (std::size_t i = 0; i < trail_queues_.size(); ++i)
    {
        for (int frames_ago = delay_frames_; frames_ago >= 1; --frames_ago)
        {
            Segment past = segments_[i];
            past.x -= step * frames_ago;
            trail_queues_[i].push_back(past);
        }
    }
}

void Centipede::AdvanceTrail(
    const std::vector<Segment> &positions_before_move)
{
    for (std::size_t i = 0; i < trail_queues_.size(); ++i)
    {
        trail_queues_[i].push_back(positions_before_move[i]);
        segments_[i + 1] = trail_queues_[i].front();
        trail_queues_[i].pop_front();
    }
}

void Centipede::Update(int playfield_width,
                       const std::vector<Bounds> &obstacles)
{
    Update(playfield_width, std::numeric_limits<int>::max(), obstacles);
}

void Centipede::Update(int playfield_width, int playfield_height,
                       const std::vector<Bounds> &obstacles)
{
    if (IsEliminated())
    {
        return;
    }

    std::vector<Segment> positions_before_move = segments_;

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

    const float bottom_y = std::max(
        0.0f, static_cast<float>(playfield_height) - segment_size_);

    if (next_x < 0 || next_x + segment_size_ > playfield_width ||
        hit_obstacle)
    {
        if (segments_[0].y >= bottom_y)
        {
        moving_up_ = true;
        }
        else if (segments_[0].y <= 0.0f)
        {
        moving_up_ = false;
        }

        const float vertical_step = moving_up_ ? -row_height_ : row_height_;
        segments_[0].y = std::clamp(
        segments_[0].y + vertical_step, 0.0f, bottom_y);

        direction_ = (direction_ == Direction::kRight)
                        ? Direction::kLeft : Direction::kRight;
    }
    else
    {
        segments_[0].x += step;
    }

    AdvanceTrail(positions_before_move);
}

void Centipede::UpdateWithPoison(
    int playfield_width, int playfield_height,
    const std::vector<Bounds> &obstacles,
    const std::vector<Bounds> &poisonous_mushrooms)
{
    if (IsEliminated())
    {
        return;
    }

    const float dive_target_y = std::max(
        0.0f, static_cast<float>(playfield_height) - 160.0f);

    std::vector<Segment> positions_before_move = segments_;

    if (diving_)
    {
        segments_[0].y = std::min(segments_[0].y + speed_, dive_target_y);
        diving_ = segments_[0].y < dive_target_y;
        AdvanceTrail(positions_before_move);
        return;
    }

    const float step =
        direction_ == Direction::kRight ? speed_ : -speed_;
    const Bounds next_head{segments_[0].x + step, segments_[0].y,
                           segment_size_, segment_size_};

    for (const Bounds &mushroom : poisonous_mushrooms)
    {
        if (Overlaps(next_head, mushroom))
        {
            segments_[0].y =
                std::min(segments_[0].y + speed_, dive_target_y);
            diving_ = segments_[0].y < dive_target_y;
            AdvanceTrail(positions_before_move);
            return;
        }
    }

    Update(playfield_width, playfield_height, obstacles);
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

bool Centipede::Intersects(const Bounds &bounds) const
{
    for (const Segment &segment : segments_)
    {
        const Bounds segment_bounds{
            segment.x, segment.y, segment_size_, segment_size_};

        if (Overlaps(segment_bounds, bounds))
        {
            return true;
        }
    }

    return false;
}

void Centipede::Eliminate()
{
    segments_.clear();
    trail_queues_.clear();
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
            outcome.new_centipede->trail_queues_.assign(
                trail_queues_.begin() + i + 1, trail_queues_.end());

            segments_.erase(segments_.begin() + i, segments_.end());
            trail_queues_.erase(
                trail_queues_.begin() + i - 1, trail_queues_.end());
        }
        else if (i == 0)
        {
            segments_.erase(segments_.begin());
            if (!trail_queues_.empty())
            {
                trail_queues_.erase(trail_queues_.begin());
            }
        }
        else
        {
            segments_.pop_back();
            trail_queues_.pop_back();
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

bool Centipede::IsDiving() const
{
    return diving_;
}

bool Centipede::FacesLeft() const
{
  return direction_ == Direction::kLeft;
}