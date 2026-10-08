#include "GameRenderer.h"

#include <raylib-cpp.hpp>
#include <string>

void GameRenderer::DrawWorld(
    const std::vector<Mushroom> &mushrooms,
    const std::optional<Spider> &spider,
    const std::optional<Scorpion> &scorpion,
    const std::vector<DdtBomb> &ddt_bombs,
    const std::vector<Centipede> &centipedes,
    const std::vector<LaserShot> &shots,
    const Blaster &blaster) const
{
  for (const Mushroom &mushroom : mushrooms)
  {
    const Bounds bounds = mushroom.GetBounds();
    if (!sprites_.DrawMushroom(bounds.x, bounds.y, bounds.width))
    {
      mushroom.Draw();
      continue;
    }

    if (mushroom.IsPoisonous())
    {
      DrawCircle(static_cast<int>(bounds.x + bounds.width / 2.0f),
                 static_cast<int>(bounds.y + bounds.height / 2.0f),
                 bounds.width * 0.7f, raylib::Color{183, 78, 255, 75});
    }

    if (mushroom.GetDamageLevel() >= 1)
    {
      DrawCircle(static_cast<int>(bounds.x + bounds.width * 0.82f),
                 static_cast<int>(bounds.y + bounds.height * 0.30f),
                 bounds.width * 0.16f, raylib::Color::Black());
    }

    if (mushroom.GetDamageLevel() >= 2)
    {
      DrawCircle(static_cast<int>(bounds.x + bounds.width * 0.24f),
                 static_cast<int>(bounds.y + bounds.height * 0.38f),
                 bounds.width * 0.14f, raylib::Color::Black());
    }

    if (mushroom.GetDamageLevel() >= 3)
    {
      DrawCircle(static_cast<int>(bounds.x + bounds.width * 0.52f),
                 static_cast<int>(bounds.y + bounds.height * 0.12f),
                 bounds.width * 0.13f, raylib::Color::Black());
    }
  }

  if (spider && spider->IsActive())
  {
    const Bounds bounds = spider->GetBounds();
    if (!sprites_.DrawSpider(bounds.x, bounds.y, bounds.width,
                            spider->FacesLeft()))
    {
      spider->Draw();
    }
  }

  if (scorpion && scorpion->IsActive())
  {
    const Bounds bounds = scorpion->GetBounds();
    if (!sprites_.DrawScorpion(bounds.x, bounds.y, bounds.width,
                               bounds.height, scorpion->FacesLeft()))
    {
      scorpion->Draw();
    }
  }

  for (const DdtBomb &bomb : ddt_bombs)
  {
    bomb.Draw();
  }

  for (const Centipede &centipede : centipedes)
  {
    const int segment_count = centipede.GetSegmentCount();
    if (segment_count == 0)
    {
      continue;
    }

    const bool faces_left = centipede.FacesLeft();
    const float size = centipede.GetSegmentSize();

    if (!sprites_.DrawCentipedeHead(centipede.GetSegmentX(0),
                                    centipede.GetSegmentY(0), size,
                                    faces_left))
    {
      centipede.Draw();
      continue;
    }

    for (int index = 1; index < segment_count; ++index)
    {
      if (!sprites_.DrawCentipedeBody(centipede.GetSegmentX(index),
                                      centipede.GetSegmentY(index), size))
      {
        raylib::Rectangle segment{centipede.GetSegmentX(index),
                                  centipede.GetSegmentY(index), size, size};
        segment.Draw(raylib::Color::Green());
      }
    }
  }

  for (const LaserShot &shot : shots)
  {
    if (!sprites_.DrawLaserShot(shot.GetX(), shot.GetY(), shot.GetWidth(),
                                shot.GetHeight()))
    {
      shot.Draw();
    }
  }

  if (!sprites_.DrawBlaster(blaster.GetX(), blaster.GetY(),
                            blaster.GetWidth(), blaster.GetHeight()))
  {
    blaster.Draw();
  }
}

void GameRenderer::DrawStarfield(int screen_width, int screen_height) const
{
  constexpr int star_count = 120;

  for (int index = 0; index < star_count; ++index)
  {
    const int x = (index * 73 + 41) % screen_width;
    const int y = (index * 137 + 19) % screen_height;
    const unsigned char brightness =
        static_cast<unsigned char>(120 + (index * 29) % 136);
    const float size = index % 11 == 0 ? 2.0f : 1.0f;

    raylib::Rectangle star{
        static_cast<float>(x), static_cast<float>(y), size, size};
    star.Draw(raylib::Color{
        brightness, brightness, static_cast<unsigned char>(255),
        static_cast<unsigned char>(255)});
  }
}

void GameRenderer::DrawHud(const Score &score, const Lives &lives,
                           const ::Font &font, int screen_width) const
{
  constexpr int panel_y = 10;
  constexpr int panel_width = 180;
  constexpr int panel_height = 42;
  constexpr int panel_margin = 16;

  const int lives_panel_x = screen_width - panel_width - panel_margin;

  DrawRectangle(panel_margin, panel_y, panel_width, panel_height,
                raylib::Color{8, 18, 40, 220});
  DrawRectangleLines(panel_margin, panel_y, panel_width, panel_height,
                     raylib::Color{45, 205, 255, 255});

  DrawRectangle(lives_panel_x, panel_y, panel_width, panel_height,
                raylib::Color{25, 10, 42, 220});
  DrawRectangleLines(lives_panel_x, panel_y, panel_width, panel_height,
                     raylib::Color{221, 89, 255, 255});

  raylib::Text score_text{font, "SCORE: " + std::to_string(score.GetTotal()), 24};
  score_text.Draw(raylib::Vector2{static_cast<float>(panel_margin + 10),
                                  static_cast<float>(panel_y + 9)});

  raylib::Text lives_text{font, "LIVES: " + std::to_string(lives.GetRemaining()), 24};
  lives_text.Draw(raylib::Vector2{static_cast<float>(lives_panel_x + 10),
                                  static_cast<float>(panel_y + 9)});
}

void GameRenderer::DrawHighScores(const HighScores &high_scores,
                                  const ::Font &font, int screen_width,
                                  float top_y) const
{
  raylib::Text title{font, "HIGH SCORES", 24};
  title.Draw(raylib::Vector2{
      (screen_width - title.MeasureEx().x) / 2.0f, top_y});

  const std::vector<HighScoreEntry> &entries = high_scores.GetEntries();
  if (entries.empty())
  {
    raylib::Text empty{font, "No scores recorded yet", 18};
    empty.Draw(raylib::Vector2{
        (screen_width - empty.MeasureEx().x) / 2.0f, top_y + 35.0f});
    return;
  }

  for (std::size_t index = 0; index < entries.size(); ++index)
  {
    const HighScoreEntry &entry = entries[index];
    raylib::Text row{font, std::to_string(index + 1) + ". " + entry.initials +
                         "  " + std::to_string(entry.score),
                     18};
    row.Draw(raylib::Vector2{
        (screen_width - row.MeasureEx().x) / 2.0f,
        top_y + 35.0f + static_cast<float>(index * 24)});
  }
}