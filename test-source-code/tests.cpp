#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"
#include "Blaster.h"
#include "Centipede.h"
#include "Bounds.h"
#include "LaserShot.h"
#include "Mushroom.h"
#include "Score.h"
#include "Spider.h"
#include "Scorpion.h"
#include "DdtBomb.h"
#include "HighScores.h"

#include <cstdio>

TEST_CASE("Blaster moves left when given a direction of -1")
{
    // Arrange
    const int screen_width = 1280;
    Blaster blaster(200, 700, 50, 25, 6);

    // Act
    blaster.Move(-1, screen_width);

    // Assert
    CHECK(blaster.GetX() == 194);
}

TEST_CASE("Blaster moves right when given a direction of +1")
{
    // Arrange
    const int screen_width = 1280;
    Blaster blaster(200, 700, 50, 25, 6);

    // Act
    blaster.Move(1, screen_width);

    // Assert
    CHECK(blaster.GetX() == 206);
}

TEST_CASE("Blaster's position remains unchanged when given a direction of 0")
{
    // Arrange
    const int screen_width = 1280;
    Blaster blaster(200, 700, 50, 25, 6);

    // Act
    blaster.Move(0, screen_width);

    // Assert
    CHECK(blaster.GetX() == 200);
}

TEST_CASE("Blaster's position remains unchanged when trying to move beyond the left edge of the screen")
{
    // Arrange
    const int screen_width = 1280;
    Blaster blaster(0, 700, 50, 25, 6); // place blaster at the left edge of the screen

    // Act
    blaster.Move(-1, screen_width);

    // Assert
    CHECK(blaster.GetX() == 0);
}

TEST_CASE("Blaster's position remains unchanged when trying to move beyond the right edge of the screen")
{
    // Arrange
    const int screen_width = 1280;
    Blaster blaster(screen_width - 50, 700, 50, 25, 6); // place blaster at the right edge of the screen

    // Act
    blaster.Move(1, screen_width);

    // Assert
    CHECK(blaster.GetX() == screen_width - 50);
}

TEST_CASE("Reset restores the blaster to its starting position after it has moved")
{
    // Arrange
    const int screen_width = 1280;
    Blaster blaster(200, 700, 50, 25, 6);
    blaster.Move(-1, screen_width);
    blaster.Move(-1, screen_width);

    // Act
    blaster.Reset();

    // Assert
    CHECK(blaster.GetX() == 200);
    CHECK(blaster.GetY() == 700);
}

TEST_CASE("Blaster moves in both directions inside its lower play area")
{
    Bounds play_area{0, 740, 1600, 160};
    Blaster blaster(200, 800, 50, 25, 6);

    blaster.Move(1, -1, play_area);

    CHECK(blaster.GetX() == 206);
    CHECK(blaster.GetY() == 794);
}

TEST_CASE("Blaster is clamped to every edge of its lower play area")
{
    Bounds play_area{0, 740, 1600, 160};
    Blaster blaster(0, 740, 50, 25, 6);

    blaster.Move(-1, -1, play_area);
    CHECK(blaster.GetX() == 0);
    CHECK(blaster.GetY() == 740);

    Blaster bottom_right(1550, 875, 50, 25, 6);
    bottom_right.Move(1, 1, play_area);
    CHECK(bottom_right.GetX() == 1550);
    CHECK(bottom_right.GetY() == 875);
}

TEST_CASE("Centipede places segments behind its head")
{
    Centipede centipede(60, 20, 3, 10, 2, 10,
                        Centipede::Direction::kRight);

    CHECK(centipede.GetSegmentCount() == 3);
    CHECK(centipede.GetSegmentX(0) == 60);
    CHECK(centipede.GetSegmentX(1) == 50);
    CHECK(centipede.GetSegmentX(2) == 40);
    CHECK(centipede.GetSegmentY(0) == 20);
}

TEST_CASE("Centipede moves sideways")
{
    Centipede centipede(60, 20, 2, 10, 2, 10,
                        Centipede::Direction::kRight);

    centipede.Update(100);

    CHECK(centipede.GetSegmentX(0) == 62);
    CHECK(centipede.GetSegmentX(1) == 52);
}

TEST_CASE("Centipede drops and reverses at the right edge")
{
    Centipede centipede(90, 20, 2, 10, 2, 10,
                        Centipede::Direction::kRight);

    centipede.Update(100);
    CHECK(centipede.GetSegmentX(0) == 90);
    CHECK(centipede.GetSegmentY(0) == 30);

    centipede.Update(100);
    CHECK(centipede.GetSegmentX(0) == 88);
}

TEST_CASE("A Centipede reports blast intersections and can be eliminated")
{
    Centipede centipede(60, 20, 3, 10, 2, 10,
                        Centipede::Direction::kRight);

    CHECK(centipede.Intersects({60, 20, 10, 10}));
    CHECK_FALSE(centipede.Intersects({130, 20, 10, 10}));

    centipede.Eliminate();

    CHECK(centipede.IsEliminated());
    CHECK(centipede.GetSegmentCount() == 0);
}

TEST_CASE("A shot removes the first segment it overlaps")
{
    Centipede centipede(60, 20, 3, 10, 2, 10,
                        Centipede::Direction::kRight);
    Bounds shot{41, 22, 4, 4}; // overlaps the tail at x = 40

    HitOutcome outcome = centipede.RemoveSegmentIfHit(shot);

    CHECK(outcome.hit);
    CHECK_FALSE(outcome.new_centipede.has_value());
    CHECK(centipede.GetSegmentCount() == 2);
    CHECK(centipede.GetSegmentX(0) == 60);
    CHECK(centipede.GetSegmentX(1) == 50);
    CHECK_FALSE(centipede.IsEliminated());
}

TEST_CASE("A missed shot leaves every segment unchanged")
{
    Centipede centipede(60, 20, 2, 10, 2, 10,
                        Centipede::Direction::kRight);
    Bounds shot{80, 20, 5, 5};

    HitOutcome outcome = centipede.RemoveSegmentIfHit(shot);

    CHECK_FALSE(outcome.hit);
    CHECK_FALSE(outcome.new_centipede.has_value());
    CHECK(centipede.GetSegmentCount() == 2);
    CHECK(centipede.GetSegmentX(0) == 60);
    CHECK(centipede.GetSegmentX(1) == 50);
}

TEST_CASE("Removing the final segment eliminates the centipede")
{
    Centipede centipede(60, 20, 1, 10, 2, 10,
                        Centipede::Direction::kRight);
    Bounds shot{60, 20, 10, 10};

    HitOutcome outcome = centipede.RemoveSegmentIfHit(shot);

    CHECK(outcome.hit);
    CHECK_FALSE(outcome.new_centipede.has_value());
    CHECK(centipede.GetSegmentCount() == 0);
    CHECK(centipede.IsEliminated());
    centipede.Update(100);
    CHECK(centipede.IsEliminated());
}

TEST_CASE("A head hit removes the head without splitting")
{
    Centipede centipede(60, 20, 3, 10, 2, 10,
                        Centipede::Direction::kRight);
    Bounds shot{61, 22, 4, 4};

    HitOutcome outcome = centipede.RemoveSegmentIfHit(shot);

    CHECK(outcome.hit);
    CHECK_FALSE(outcome.new_centipede.has_value());
    CHECK(centipede.GetSegmentCount() == 2);
    CHECK(centipede.GetSegmentX(0) == 50);
}

TEST_CASE("An interior hit splits the front and rear")
{
    Centipede centipede(60, 20, 5, 10, 2, 10,
                        Centipede::Direction::kRight);
    Bounds shot{41, 22, 4, 4}; // overlaps segment 2 at x = 40

    HitOutcome outcome = centipede.RemoveSegmentIfHit(shot);

    CHECK(outcome.hit);
    CHECK(outcome.hit_x == 40);
    CHECK(outcome.hit_y == 20);
    REQUIRE(outcome.new_centipede.has_value());
    CHECK(centipede.GetSegmentCount() == 2);
    CHECK(outcome.new_centipede->GetSegmentCount() == 2);
    CHECK(centipede.GetSegmentX(1) == 50);
    CHECK(outcome.new_centipede->GetSegmentX(0) == 30);
}

TEST_CASE("Centipede reaches a row when its head bottom reaches it")
{
    Centipede centipede(60, 20, 2, 10, 2, 10,
                        Centipede::Direction::kRight);

    CHECK_FALSE(centipede.HasReachedRow(31));
    CHECK(centipede.HasReachedRow(30));
}

TEST_CASE("An eliminated centipede has not reached a row")
{
    Centipede centipede(60, 20, 1, 10, 2, 10,
                        Centipede::Direction::kRight);
    Bounds shot{60, 20, 10, 10};
    centipede.RemoveSegmentIfHit(shot);

    CHECK_FALSE(centipede.HasReachedRow(30));
}

TEST_CASE("Centipede drops and reverses before an obstacle")
{
    Centipede centipede(60, 20, 2, 10, 2, 10,
                        Centipede::Direction::kRight);
    std::vector<Bounds> obstacles{{70, 20, 10, 10}};

    centipede.Update(100, obstacles);
    CHECK(centipede.GetSegmentX(0) == 60);
    CHECK(centipede.GetSegmentY(0) == 30);

    centipede.Update(100, obstacles);
    CHECK(centipede.GetSegmentX(0) == 58);
}

TEST_CASE("A Centipede dives after meeting a poisonous mushroom")
{
    Centipede centipede(60, 20, 2, 10, 2, 10,
                        Centipede::Direction::kRight);
    std::vector<Bounds> poisonous_mushrooms{{70, 20, 10, 10}};

    centipede.UpdateWithPoison(100, 220, {}, poisonous_mushrooms);

    CHECK(centipede.IsDiving());
    CHECK(centipede.GetSegmentX(0) == 60);
    CHECK(centipede.GetSegmentY(0) == 22);

    for (int update = 0; update < 25 && centipede.IsDiving(); ++update)
    {
        centipede.UpdateWithPoison(100, 220, {}, poisonous_mushrooms);
    }

    CHECK_FALSE(centipede.IsDiving());
    CHECK(centipede.GetSegmentY(0) == 60);
}

TEST_CASE("Centipede climbs from the bottom row and reverses")
{
    Centipede centipede(90, 80, 2, 10, 2, 10,
                        Centipede::Direction::kRight);

    centipede.Update(100, 90);

    CHECK(centipede.GetSegmentX(0) == 90);
    CHECK(centipede.GetSegmentY(0) == 70);

    centipede.Update(100, 90);

    CHECK(centipede.GetSegmentX(0) == 88);
    CHECK(centipede.GetSegmentY(0) == 70);
}

TEST_CASE("A distant obstacle does not stop the centipede")
{
    Centipede centipede(60, 20, 2, 10, 2, 10,
                        Centipede::Direction::kRight);
    std::vector<Bounds> obstacles{{90, 20, 10, 10}};

    centipede.Update(100, obstacles);

    CHECK(centipede.GetSegmentX(0) == 62);
    CHECK(centipede.GetSegmentY(0) == 20);
}

TEST_CASE("Body follows the head's edge turn after a delay")
{
    Centipede centipede(90, 20, 2, 10, 2, 10,
                        Centipede::Direction::kRight);

    centipede.Update(100);
    CHECK(centipede.GetSegmentY(0) == 30);
    CHECK(centipede.GetSegmentY(1) == 20);

    for (int frame = 0; frame < 5; ++frame)
    {
        centipede.Update(100);
    }

    CHECK(centipede.GetSegmentY(1) == 30);
}

TEST_CASE("Both sections keep moving after an interior split")
{
    Centipede centipede(60, 20, 5, 10, 2, 10,
                        Centipede::Direction::kRight);
    Bounds shot{41, 22, 4, 4}; // remove segment 2

    HitOutcome outcome = centipede.RemoveSegmentIfHit(shot);
    REQUIRE(outcome.new_centipede.has_value());

    Centipede &rear = *outcome.new_centipede;
    centipede.Update(100);
    rear.Update(100);

    CHECK(centipede.GetSegmentCount() == 2);
    CHECK(rear.GetSegmentCount() == 2);
    CHECK(centipede.GetSegmentX(0) == 62);
    CHECK(rear.GetSegmentX(0) == 32);
}

TEST_CASE("Rear section keeps its bend after a split")
{
    Centipede centipede(90, 20, 5, 10, 2, 10,
                        Centipede::Direction::kRight);

    for (int frame = 0; frame < 11; ++frame)
    {
        centipede.Update(100);
    }

    Bounds shot{81, 31, 4, 4}; // hits segment 1 at (80, 30)
    HitOutcome outcome = centipede.RemoveSegmentIfHit(shot);
    REQUIRE(outcome.hit);
    REQUIRE(outcome.new_centipede.has_value());

    Centipede &rear = *outcome.new_centipede;
    CHECK(rear.GetSegmentCount() == 3);
    CHECK(rear.GetSegmentY(0) == 30);
    CHECK(rear.GetSegmentY(1) == 20);

    for (int frame = 0; frame < 5; ++frame)
    {
        rear.Update(100);
    }

    CHECK(rear.GetSegmentY(1) == 30);
}

TEST_CASE("LaserShot moves upward while active")
{
    LaserShot shot(100, 500, 4, 14, 10);

    shot.Update();

    CHECK(shot.GetX() == 100);
    CHECK(shot.GetY() == 490);
    CHECK(shot.IsActive());
}

TEST_CASE("LaserShot becomes inactive after leaving the top of the screen")
{
    LaserShot shot(100, 2, 4, 14, 20);

    shot.Update();

    CHECK_FALSE(shot.IsActive());
}

TEST_CASE("An inactive LaserShot does not move")
{
    LaserShot shot(100, 500, 4, 14, 10);
    shot.Deactivate();

    shot.Update();

    CHECK(shot.GetY() == 500);
}

TEST_CASE("The game's twelve-segment centipede moves across the playfield")
{
    const int screen_width = 1600;
    const float segment_size = 20;
    Centipede centipede(
        screen_width / 2 - segment_size / 2, 50, 12,
        segment_size, 3, segment_size,
        Centipede::Direction::kRight);

    CHECK(centipede.GetSegmentCount() == 12);
    CHECK(centipede.GetSegmentX(0) == 790);
    CHECK(centipede.GetSegmentX(11) == 570);

    centipede.Update(screen_width);

    CHECK(centipede.GetSegmentX(0) == 793);
    CHECK(centipede.GetSegmentY(0) == 50);
}

TEST_CASE("A laser shot can remove a centipede segment")
{
    Centipede centipede(60, 20, 2, 10, 2, 10,
                        Centipede::Direction::kRight);
    LaserShot shot(61, 40, 4, 14, 10);

    shot.Update(); // shot is now at y = 30 and touches the segment's edge
    CHECK_FALSE(centipede.RemoveSegmentIfHit(shot.GetBounds()).hit);

    shot.Update(); // shot is now at y = 20 and overlaps the head
    HitOutcome outcome = centipede.RemoveSegmentIfHit(shot.GetBounds());

    CHECK(outcome.hit);
    CHECK(centipede.GetSegmentCount() == 1);
    CHECK(centipede.GetSegmentX(0) == 50);
}

TEST_CASE("A laser shot hitting an interior segment creates a rear section")
{
    Centipede centipede(60, 20, 5, 10, 2, 10,
                        Centipede::Direction::kRight);
    LaserShot shot(41, 40, 4, 14, 10);

    shot.Update();
    shot.Update();
    HitOutcome outcome = centipede.RemoveSegmentIfHit(shot.GetBounds());

    REQUIRE(outcome.hit);
    REQUIRE(outcome.new_centipede.has_value());
    CHECK(centipede.GetSegmentCount() == 2);
    CHECK(outcome.new_centipede->GetSegmentCount() == 2);
}

TEST_CASE("A centipede reverses before a mushroom")
{
    Mushroom mushroom(70, 20, 10);
    Centipede centipede(60, 20, 2, 10, 2, 10,
                        Centipede::Direction::kRight);
    std::vector<Bounds> obstacles{mushroom.GetBounds()};

    centipede.Update(100, obstacles);
    CHECK(centipede.GetSegmentX(0) == 60);
    CHECK(centipede.GetSegmentY(0) == 30);

    centipede.Update(100, obstacles);
    CHECK(centipede.GetSegmentX(0) == 58);
}

TEST_CASE("A mushroom is destroyed on its fourth laser hit")
{
    Mushroom mushroom(70, 20, 10);

    for (int hit = 0; hit < 3; ++hit)
    {
        LaserShot shot(72, 20, 4, 14, 10);
        CHECK(Overlaps(shot.GetBounds(), mushroom.GetBounds()));
        CHECK_FALSE(mushroom.RegisterHit());
        CHECK_FALSE(mushroom.IsDestroyed());
    }

    LaserShot final_shot(72, 20, 4, 14, 10);
    CHECK(Overlaps(final_shot.GetBounds(), mushroom.GetBounds()));
    CHECK(mushroom.RegisterHit());
    CHECK(mushroom.IsDestroyed());
}

TEST_CASE("Mushroom damage level increases with each successful hit")
{
    Mushroom mushroom(70, 20, 10);

    CHECK(mushroom.GetDamageLevel() == 0);

    for (int expected_damage = 1; expected_damage <= 4; ++expected_damage)
    {
        mushroom.RegisterHit();
        CHECK(mushroom.GetDamageLevel() == expected_damage);
    }

    CHECK_FALSE(mushroom.RegisterHit());
    CHECK(mushroom.GetDamageLevel() == 4);
}

TEST_CASE("A segment hit supplies a position for a new mushroom and earns points")
{
    Centipede centipede(60, 20, 2, 10, 2, 10,
                        Centipede::Direction::kRight);
    Score score;

    HitOutcome outcome = centipede.RemoveSegmentIfHit({61, 21, 4, 4});
    REQUIRE(outcome.hit);

    Mushroom mushroom(outcome.hit_x, outcome.hit_y, 10);
    score.Add(10);

    CHECK(mushroom.GetX() == 60);
    CHECK(mushroom.GetY() == 20);
    CHECK(score.GetTotal() == 10);
}

TEST_CASE("Destroying a mushroom awards points only on the fourth hit")
{
    Mushroom mushroom(70, 20, 10);
    Score score;

    for (int hit = 0; hit < 4; ++hit)
    {
        if (mushroom.RegisterHit())
        {
            score.Add(50);
        }
    }

    CHECK(mushroom.IsDestroyed());
    CHECK(score.GetTotal() == 50);
}

TEST_CASE("A mushroom can be poisoned")
{
    Mushroom mushroom(40, 30, 10);

    CHECK_FALSE(mushroom.IsPoisonous());
    mushroom.Poison();
    CHECK(mushroom.IsPoisonous());
}

TEST_CASE("Spider moves in both directions within its play area")
{
    Spider spider(10, 20, 30, 3);
    Bounds area{0, 0, 100, 100};

    spider.Move(1, -1, area);

    CHECK(spider.GetX() == 13);
    CHECK(spider.GetY() == 17);
    CHECK(spider.GetBounds().width == 30);
}

TEST_CASE("Spider stays inside its play area and stops when inactive")
{
    Spider spider(69, 1, 30, 3);
    Bounds area{0, 0, 100, 100};

    spider.Move(1, -1, area);
    CHECK(spider.GetX() == 70);
    CHECK(spider.GetY() == 0);

    spider.Deactivate();
    spider.Move(-1, 1, area);
    CHECK_FALSE(spider.IsActive());
    CHECK(spider.GetX() == 70);
    CHECK(spider.GetY() == 0);
}

TEST_CASE("A Scorpion crosses horizontally and deactivates off screen")
{
    Scorpion scorpion(-10, 40, 10, 3, 1);

    scorpion.Update(20);
    CHECK(scorpion.IsActive());
    CHECK(scorpion.GetBounds().x == -7);

    for (int update = 0; update < 20; ++update)
    {
        scorpion.Update(20);
    }

    CHECK_FALSE(scorpion.IsActive());
}

TEST_CASE("A Scorpion faces the direction in which it travels")
{
    Scorpion right_moving(0, 20, 10, 2, 1);
    Scorpion left_moving(90, 20, 10, 2, -1);

    CHECK_FALSE(right_moving.FacesLeft());
    CHECK(left_moving.FacesLeft());
}

TEST_CASE("A DDT bomb explodes only after an overlapping shot")
{
    DdtBomb bomb(40, 40, 20, 50);

    CHECK_FALSE(bomb.ExplodeIfHit({0, 0, 10, 10}));
    CHECK(bomb.IsActive());
    CHECK(bomb.ExplodeIfHit({45, 45, 4, 4}));
    CHECK_FALSE(bomb.IsActive());
    CHECK(bomb.IsExploding());

    for (int frame = 0; frame < 15; ++frame)
    {
        bomb.Update();
    }

    CHECK(bomb.IsFinished());
}

TEST_CASE("An exploded DDT bomb cannot be triggered twice")
{
    DdtBomb bomb(40, 40, 20, 50);
    const Bounds shot{45, 45, 4, 4};

    CHECK(bomb.ExplodeIfHit(shot));
    CHECK_FALSE(bomb.ExplodeIfHit(shot));
}

TEST_CASE("A DDT bomb uses circular blast bounds")
{
    DdtBomb bomb(40, 40, 20, 30);

    CHECK(bomb.IsWithinBlast({70, 45, 5, 5}));
    CHECK_FALSE(bomb.IsWithinBlast({90, 45, 5, 5}));
}

TEST_CASE("A laser hit can deactivate a spider and award points")
{
    Spider spider(100, 700, 30, 3);
    LaserShot shot(105, 705, 4, 14, 10);
    Score score;

    REQUIRE(Overlaps(shot.GetBounds(), spider.GetBounds()));
    shot.Deactivate();
    spider.Deactivate();
    score.Add(300);

    CHECK_FALSE(shot.IsActive());
    CHECK_FALSE(spider.IsActive());
    CHECK(score.GetTotal() == 300);
}

TEST_CASE("High scores retain the five best saved entries")
{
  const char *path = "test-highscores.txt";
  std::remove(path);

  HighScores high_scores{path};
  CHECK(high_scores.Add("bob", 200));
  CHECK(high_scores.Add("sue", 500));
  CHECK(high_scores.Add("leo", 300));
  CHECK(high_scores.Add("ana", 400));
  CHECK(high_scores.Add("max", 100));
  CHECK_FALSE(high_scores.Add("low", 50));

  const std::vector<HighScoreEntry> &entries = high_scores.GetEntries();
  REQUIRE(entries.size() == 5);
  CHECK(entries[0].initials == "SUE");
  CHECK(entries[0].score == 500);
  CHECK(entries[4].initials == "MAX");

  HighScores loaded{path};
  CHECK(loaded.GetEntries().size() == 5);
  CHECK(loaded.GetEntries().front().score == 500);

  std::remove(path);
}