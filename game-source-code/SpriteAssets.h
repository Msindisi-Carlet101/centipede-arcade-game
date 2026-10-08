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
  SpriteAssets();

  bool DrawBlaster(float x, float y, float width, float height) const;
  bool DrawCentipedeHead(float x, float y, float size,
                         bool faces_left) const;
  bool DrawCentipedeBody(float x, float y, float size) const;
  bool DrawLaserShot(float x, float y, float width, float height) const;
  bool DrawMushroom(float x, float y, float size) const;
  bool DrawSpider(float x, float y, float size, bool faces_left) const;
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