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
    mushroom.Draw();
  }

  if (spider)
  {
    spider->Draw();
  }

  if (scorpion)
  {
    scorpion->Draw();
  }

  for (const DdtBomb &bomb : ddt_bombs)
  {
    bomb.Draw();
  }

  for (const Centipede &centipede : centipedes)
  {
    centipede.Draw();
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

void GameRenderer::DrawHud(const Score &score, const Lives &lives,
                           int screen_width) const
{
  raylib::Text score_text{"SCORE: " + std::to_string(score.GetTotal()), 24};
  score_text.Draw(raylib::Vector2{20, 10});

  raylib::Text lives_text{"LIVES: " + std::to_string(lives.GetRemaining()), 24};
  lives_text.Draw(
      raylib::Vector2{static_cast<float>(screen_width - 160), 10});
}