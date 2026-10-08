#ifndef SPRITE_ASSETS_H
#define SPRITE_ASSETS_H

#include <optional>
#include <raylib-cpp.hpp>

/**
 * @brief Loads and draws the optional pixel-art sprites.
 *
 * Missing images use the existing geometric drawing fallback.
 */
class SpriteAssets
{
public:
/**
   * @brief Loads available sprite assets and preserves fallbacks for missing files.
   */
  SpriteAssets();

/**
   * @brief Draws the Blaster sprite in the supplied destination rectangle.
   * @return true when the sprite was available and drawn; otherwise false.
   */
  bool DrawBlaster(float x, float y, float width, float height) const;
  /**
   * @brief Draws the Centipede head, optionally facing left.
   * @return true when the sprite was available and drawn; otherwise false.
   */
  bool DrawCentipedeHead(float x, float y, float size,
                         bool faces_left) const;
/**
 * @brief Draws one Centipede body segment.
 * @return true when the sprite was available and drawn; otherwise false.
 */
  bool DrawCentipedeBody(float x, float y, float size) const;
/**
 * @brief Draws a laser-shot sprite.
 * @return true when the sprite was available and drawn; otherwise false.
 */
  bool DrawLaserShot(float x, float y, float width, float height) const;
/**
 * @brief Draws a mushroom sprite.
 * @return true when the sprite was available and drawn; otherwise false.
 */
  bool DrawMushroom(float x, float y, float size) const;
/**
 * @brief Draws the Spider sprite, optionally facing left.
 * @return true when the sprite was available and drawn; otherwise false.
 */
  bool DrawSpider(float x, float y, float size, bool faces_left) const;
/**
 * @brief Draws the Scorpion sprite, optionally facing left.
 * @return true when the sprite was available and drawn; otherwise false.
 */
  bool DrawScorpion(float x, float y, float width, float height,
                    bool faces_left) const;

private:
  struct Sprite
  {
    raylib::Texture texture;
    ::Rectangle source;
  };

  static std::optional<Sprite> Load(const char *filename,
                                    const ::Rectangle &source);
  static bool Draw(const std::optional<Sprite> &sprite,
                   const ::Rectangle &destination);

  std::optional<Sprite> blaster_;
  std::optional<Sprite> centipede_head_;
  std::optional<Sprite> centipede_body_;
  std::optional<Sprite> laser_shot_;
  std::optional<Sprite> mushroom_;
  std::optional<Sprite> spider_;
  std::optional<Sprite> scorpion_;
};

#endif /* SPRITE_ASSETS_H */