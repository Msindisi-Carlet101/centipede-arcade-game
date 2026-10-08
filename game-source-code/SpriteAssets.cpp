#include "SpriteAssets.h"

#include <string>
#include <utility>

namespace
{
constexpr ::Color kWhite{255, 255, 255, 255};
}

SpriteAssets::SpriteAssets()
    : blaster_(Load("blaster.png", {400, 240, 720, 570})),
      laser_shot_(Load("laser-shot.png", {520, 240, 330, 770}))
{
}

std::optional<SpriteAssets::Sprite> SpriteAssets::Load(
    const char *filename, const ::Rectangle &source)
{
  for (const std::string &path : {
           std::string("resources/sprites/") + filename,
           std::string("../resources/sprites/") + filename})
  {
    try
    {
      raylib::Texture texture(path);
      texture.SetFilter(TEXTURE_FILTER_POINT);
      return Sprite{std::move(texture), source};
    }
    catch (const raylib::RaylibException &)
    {
      // Try the next path, then use the geometric fallback if needed.
    }
  }

  return std::nullopt;
}

bool SpriteAssets::Draw(const std::optional<Sprite> &sprite,
                        const ::Rectangle &destination)
{
  if (!sprite.has_value())
  {
    return false;
  }

  sprite->texture.Draw(sprite->source, destination, {}, 0, kWhite);
  return true;
}

bool SpriteAssets::DrawBlaster(float x, float y, float width,
                               float height) const
{
  return Draw(blaster_, {x, y - height * 0.6f, width, height * 2.1f});
}

bool SpriteAssets::DrawLaserShot(float x, float y, float width,
                                 float height) const
{
  return Draw(laser_shot_, {x - width, y, width * 3.0f, height});
}