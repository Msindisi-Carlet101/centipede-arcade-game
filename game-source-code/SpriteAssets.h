#ifndef SPRITE_ASSETS_H
#define SPRITE_ASSETS_H

#include <optional>
#include <raylib-cpp.hpp>

/**
 * @brief Loads and draws the optional Blaster and laser sprites.
 *
 * If an image cannot be loaded, the renderer keeps using the existing
 * geometric drawing fallback.
 */
class SpriteAssets
{
public:
  SpriteAssets();

  bool DrawBlaster(float x, float y, float width, float height) const;
  bool DrawLaserShot(float x, float y, float width, float height) const;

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
  std::optional<Sprite> laser_shot_;
};

#endif /* SPRITE_ASSETS_H */