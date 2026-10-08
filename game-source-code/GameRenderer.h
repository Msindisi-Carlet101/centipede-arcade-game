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

/**
 * @brief Draws the game presentation without changing gameplay state.
 *
 * The game loop owns input, updates, and collision handling; this class only
 * renders the current world, interface, and high-score views.
 */

class GameRenderer
{
public:

/**
 * @brief Draws all visible gameplay entities for the current frame.
 */
  void DrawWorld(const std::vector<Mushroom> &mushrooms,
                 const std::optional<Spider> &spider,
                 const std::optional<Scorpion> &scorpion,
                 const std::vector<DdtBomb> &ddt_bombs,
                 const std::vector<Centipede> &centipedes,
                 const std::vector<LaserShot> &shots,
                 const Blaster &blaster) const;
/**
 * @brief Draws the score and lives interface using the supplied UI font.
 */
  void DrawHud(const Score &score, const Lives &lives, const ::Font &font,
               int screen_width) const;

/**
 * @brief Draws the deterministic background starfield for the screen.
 */
    void DrawStarfield(int screen_width, int screen_height) const;

/**
 * @brief Draws ranked persistent high-score entries beginning at @p top_y.
 */
  void DrawHighScores(const HighScores &high_scores, const ::Font &font,
                      int screen_width, float top_y) const;

private:
  SpriteAssets sprites_;
};

#endif /* GAME_RENDERER_H */