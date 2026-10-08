#include "SpriteAssets.h"

#include <string>
#include <utility>

namespace
{
constexpr ::Color kWhite{255, 255, 255, 255};
}

SpriteAssets::SpriteAssets()
    : blaster_(Load("blaster.png", {400, 240, 720, 570})),
      centipede_head_(Load("centipede-head.png", {190, 110, 1210, 790})),
      centipede_body_(Load("centipede-body.png", {210, 320, 900, 590})),
      laser_shot_(Load("laser-shot.png", {520, 240, 330, 770})),
      mushroom_(Load("mushroom.png", {220, 260, 850, 800})),
      spider_(Load("spider.png", {80, 90, 1190, 960})),
      scorpion_(Load("scorpion.png", {230, 90, 1100, 850}))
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

bool SpriteAssets::DrawCentipedeHead(float x, float y, float size,
                                     bool faces_left) const
{
  if (!centipede_head_.has_value())
  {
    return false;
  }

  ::Rectangle source = centipede_head_->source;
  if (faces_left)
  {
    source.x += source.width;
    source.width = -source.width;
  }

  centipede_head_->texture.Draw(source, {x, y, size, size}, {}, 0, kWhite);
  return true;
}

bool SpriteAssets::DrawCentipedeBody(float x, float y, float size) const
{
  return Draw(centipede_body_, {x, y, size, size});
}

bool SpriteAssets::DrawLaserShot(float x, float y, float width,
                                 float height) const
{
  return Draw(laser_shot_, {x - width, y, width * 3.0f, height});
}

bool SpriteAssets::DrawMushroom(float x, float y, float size) const
{
  return Draw(mushroom_, {x, y, size, size});
}

bool SpriteAssets::DrawSpider(float x, float y, float size,
                              bool faces_left) const
{
  if (!spider_.has_value())
  {
    return false;
  }

  ::Rectangle source = spider_->source;
  if (faces_left)
  {
    source.x += source.width;
    source.width = -source.width;
  }

  spider_->texture.Draw(source, {x, y, size, size}, {}, 0.0F,
                        raylib::Color::White());
  return true;
}

bool SpriteAssets::DrawScorpion(float x, float y, float width,
                                float height, bool faces_left) const
{
  if (!scorpion_.has_value())
  {
    return false;
  }

  ::Rectangle source = scorpion_->source;
  if (faces_left)
  {
    source.x += source.width;
    source.width = -source.width;
  }

  scorpion_->texture.Draw(source, {x, y, width, height}, {}, 0, kWhite);
  return true;
}