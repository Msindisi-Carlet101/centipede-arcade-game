#ifndef CENTIPEDE_H
#define CENTIPEDE_H

#include <vector>

class Centipede
{
public:
    enum class Direction { kLeft, kRight };

    Centipede(float head_x, float head_y, int segment_count,
              float segment_size, int speed, float row_height,
              Direction initial_direction);

    void Update(int playfield_width);
    void Draw() const;

    int GetSegmentCount() const;
    float GetSegmentX(int index) const;
    float GetSegmentY(int index) const;
    float GetSegmentSize() const;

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

#endif