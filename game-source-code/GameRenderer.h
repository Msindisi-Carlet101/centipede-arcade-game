#ifndef GAME_RENDERER_H
#define GAME_RENDERER_H

#include "Blaster.h"
#include "Centipede.h"
#include "DdtBomb.h"
#include "LaserShot.h"
#include "Lives.h"
#include "Mushroom.h"
#include "Score.h"
#include "Scorpion.h"
#include "Spider.h"
#include "SpriteAssets.h"

#include <optional>
#include <vector>
#include "HighScores.h"

class GameRenderer
{
public:
  void DrawWorld(const std::vector<Mushroom> &mushrooms,
                 const std::optional<Spider> &spider,
                 const std::optional<Scorpion> &scorpion,
                 const std::vector<DdtBomb> &ddt_bombs,
                 const std::vector<Centipede> &centipedes,
                 const std::vector<LaserShot> &shots,
                 const Blaster &blaster) const;

  void DrawHud(const Score &score, const Lives &lives, const ::Font &font,
               int screen_width) const;

    void DrawStarfield(int screen_width, int screen_height) const;

  void DrawHighScores(const HighScores &high_scores, const ::Font &font,
                      int screen_width, float top_y) const;

private:
  SpriteAssets sprites_;
};

#endif /* GAME_RENDERER_H */