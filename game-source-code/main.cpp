#include <raylib-cpp.hpp>
#include "Blaster.h"
#include <vector>
#include <algorithm>
#include "LaserShot.h"
#include "Centipede.h"
#include <fstream>
#include <string>
#include "Mushroom.h"
#include "Score.h"
#include <optional>
#include "Spider.h"
#include "Lives.h"
#include "Scorpion.h"
#include "DdtBomb.h"
#include "GameRenderer.h"
#include <cctype>
#include "HighScores.h"

using namespace raylib;

/** @brief The overall state of the game, owned and switched on by main(). */
enum class GameState
{
  kStartScreen, /**< Showing the splash screen, waiting for ENTER. */
  kPlaying,     /**< Gameplay is active. */
  kPaused,      /**< Gameplay is frozen. */
  kWon,         /**< All centipedes have been eliminated. */
  kLost         /**< No lives remain. */
};

void UpdateInitials(std::string &initials)
{
  for (int character = raylib::Keyboard::GetCharPressed(); character > 0;
       character = raylib::Keyboard::GetCharPressed())
  {
    if (std::isalpha(static_cast<unsigned char>(character)) &&
        initials.size() < 3)
    {
      initials += static_cast<char>(std::toupper(character));
    }
  }

  if (raylib::Keyboard::IsKeyPressed(KEY_BACKSPACE) && !initials.empty())
  {
    initials.pop_back();
  }
}

void FireShotIfRequested(std::vector<LaserShot> &shots,
                         const Blaster &blaster)
{
  if (!IsKeyPressed(KEY_SPACE))
  {
    return;
  }

  const float shot_width = 4;
  const float shot_height = 14;
  float x = blaster.GetX() + blaster.GetWidth() / 2 - shot_width / 2;
  float y = blaster.GetY() - shot_height;
  shots.emplace_back(x, y, shot_width, shot_height, 10);
}

void RemoveInactiveShots(std::vector<LaserShot> &shots)
{
  shots.erase(
      std::remove_if(shots.begin(), shots.end(),
                     [](const LaserShot &shot)
                     { return !shot.IsActive(); }),
      shots.end());
}

void SpawnInitialCentipede(std::vector<Centipede> &centipedes,
                           float segment_size, int screen_width)
{
  centipedes.clear();
  centipedes.emplace_back(
      screen_width / 2 - segment_size / 2, 50, 12,
      segment_size, 3, segment_size,
      Centipede::Direction::kRight);
}

void UpdateCentipedes(
    std::vector<Centipede> &centipedes, int screen_width,
    int screen_height, const std::vector<Bounds> &obstacles,
    const std::vector<Bounds> &poisonous_mushrooms)
{
  for (Centipede &centipede : centipedes)
  {
    centipede.UpdateWithPoison(screen_width, screen_height, obstacles,
                               poisonous_mushrooms);
  }
}

void HandleShotCentipedeHits(std::vector<LaserShot> &shots,
                             std::vector<Centipede> &centipedes,
                             std::vector<Mushroom> &mushrooms,
                             float mushroom_size, Score &score)
{
  std::vector<Centipede> new_centipedes;

  for (LaserShot &shot : shots)
  {
    if (!shot.IsActive())
    {
      continue;
    }

    for (Centipede &centipede : centipedes)
    {
      if (centipede.IsEliminated())
      {
        continue;
      }

      HitOutcome outcome = centipede.RemoveSegmentIfHit(shot.GetBounds());
      if (outcome.hit)
      {
        shot.Deactivate();
        score.Add(10);
        mushrooms.emplace_back(outcome.hit_x, outcome.hit_y, mushroom_size);
        if (outcome.new_centipede.has_value())
        {
          new_centipedes.push_back(*outcome.new_centipede);
        }
        break;
      }
    }
  }

  centipedes.insert(centipedes.end(),
                    new_centipedes.begin(), new_centipedes.end());

  centipedes.erase(
      std::remove_if(centipedes.begin(), centipedes.end(),
                     [](const Centipede &centipede)
                     { return centipede.IsEliminated(); }),
      centipedes.end());
}

std::vector<Mushroom> LoadMushroomsFromFile(const std::string &path,
                                            float size)
{
  std::vector<Mushroom> mushrooms;
  std::ifstream file(path);
  float x;
  float y;

  while (file >> x >> y)
  {
    mushrooms.emplace_back(x, y, size);
  }
  return mushrooms;
}

std::vector<Bounds> GetMushroomBounds(
    const std::vector<Mushroom> &mushrooms)
{
  std::vector<Bounds> bounds;
  for (const Mushroom &mushroom : mushrooms)
  {
    bounds.push_back(mushroom.GetBounds());
  }
  return bounds;
}

std::vector<Bounds> GetPoisonousMushroomBounds(
    const std::vector<Mushroom> &mushrooms)
{
  std::vector<Bounds> bounds;

  for (const Mushroom &mushroom : mushrooms)
  {
    if (mushroom.IsPoisonous())
    {
      bounds.push_back(mushroom.GetBounds());
    }
  }

  return bounds;
}

void HandleShotMushroomHits(std::vector<LaserShot> &shots,
                            std::vector<Mushroom> &mushrooms,
                            Score &score)
{
  for (LaserShot &shot : shots)
  {
    if (!shot.IsActive())
    {
      continue;
    }

    for (Mushroom &mushroom : mushrooms)
    {
      if (mushroom.IsDestroyed() ||
          !Overlaps(shot.GetBounds(), mushroom.GetBounds()))
      {
        continue;
      }
       if (mushroom.RegisterHit())
      {
        score.Add(50);
      }
      shot.Deactivate();
      break;
    }
  }

  mushrooms.erase(
      std::remove_if(mushrooms.begin(), mushrooms.end(),
                     [](const Mushroom &mushroom)
                     { return mushroom.IsDestroyed(); }),
      mushrooms.end());
}

bool LoseLifeAndRespawn(Lives &lives, Blaster &blaster,
                        std::vector<Centipede> &centipedes,
                        std::vector<LaserShot> &shots,
                        std::optional<Spider> &spider,
                        float segment_size, int screen_width)
{
  lives.LoseLife();
  spider.reset();
  if (lives.IsGameOver())
  {
    return true;
  }

  blaster.Reset();
  shots.clear();
  SpawnInitialCentipede(centipedes, segment_size, screen_width);
  return false;
}

void MaybeSpawnSpider(std::optional<Spider> &spider, int &spawn_timer,
                      const Bounds &area, float size, int speed)
{
  if (spider && spider->IsActive())
  {
    return;
  }
  if (--spawn_timer > 0)
  {
    return;
  }

  float x = static_cast<float>(GetRandomValue(
      static_cast<int>(area.x),
      static_cast<int>(area.x + area.width - size)));
  float y = static_cast<float>(GetRandomValue(
      static_cast<int>(area.y),
      static_cast<int>(area.y + area.height - size)));
  spider.emplace(x, y, size, speed);
  spawn_timer = GetRandomValue(180, 360);
}

void UpdateSpider(std::optional<Spider> &spider, int &horizontal_direction,
                  int &vertical_direction, int &direction_timer,
                  const Bounds &area)
{
  if (!spider || !spider->IsActive())
  {
    return;
  }

  if (--direction_timer <= 0)
  {
    horizontal_direction = GetRandomValue(0, 1) == 0 ? -1 : 1;
    vertical_direction = GetRandomValue(0, 1) == 0 ? -1 : 1;
    direction_timer = GetRandomValue(20, 60);
  }
  spider->Move(horizontal_direction, vertical_direction, area);
}

void HandleShotSpiderHits(std::vector<LaserShot> &shots,
                          std::optional<Spider> &spider, Score &score)
{
  if (!spider || !spider->IsActive())
  {
    return;
  }

  for (LaserShot &shot : shots)
  {
    if (shot.IsActive() &&
        Overlaps(shot.GetBounds(), spider->GetBounds()))
    {
      shot.Deactivate();
      spider->Deactivate();
      score.Add(300);
      break;
    }
  }
}

void MaybeSpawnScorpion(std::optional<Scorpion> &scorpion,
                        int &spawn_timer,
                        const Bounds &blaster_area,
                        int screen_width)
{
  if (scorpion && scorpion->IsActive())
  {
    return;
  }

  if (--spawn_timer > 0)
  {
    return;
  }

  const float size = 36.0f;
  const int direction = GetRandomValue(0, 1) == 0 ? 1 : -1;
  const float x = direction > 0 ? -size :
                  static_cast<float>(screen_width);
  const float y = static_cast<float>(
      GetRandomValue(40, static_cast<int>(blaster_area.y - size)));

  scorpion.emplace(x, y, size, 3, direction);
  spawn_timer = GetRandomValue(480, 720);
}

void UpdateScorpion(std::optional<Scorpion> &scorpion,
                    int screen_width,
                    std::vector<Mushroom> &mushrooms)
{
  if (!scorpion || !scorpion->IsActive())
  {
    return;
  }

  scorpion->Update(screen_width);

  for (Mushroom &mushroom : mushrooms)
  {
    if (scorpion->IsActive() &&
        Overlaps(scorpion->GetBounds(), mushroom.GetBounds()))
    {
      mushroom.Poison();
    }
  }
}

void MaybeSpawnDdtBomb(std::vector<DdtBomb> &bombs, int &spawn_timer,
                       const Bounds &blaster_area, int screen_width)
{
  if (bombs.size() >= 4 || --spawn_timer > 0)
  {
    return;
  }

  const float size = 28;
  const float x = static_cast<float>(GetRandomValue(
      40, screen_width - static_cast<int>(size) - 40));
  const float y = static_cast<float>(GetRandomValue(
      60, static_cast<int>(blaster_area.y - size - 20)));

  bombs.emplace_back(x, y, size, 100);
  spawn_timer = GetRandomValue(300, 540);
}

bool IsCentipedeWithinBlast(const Centipede &centipede,
                             const DdtBomb &bomb)
{
  for (int index = 0; index < centipede.GetSegmentCount(); ++index)
  {
    const Bounds segment{centipede.GetSegmentX(index),
                         centipede.GetSegmentY(index),
                         centipede.GetSegmentSize(),
                         centipede.GetSegmentSize()};

    if (bomb.IsWithinBlast(segment))
    {
      return true;
    }
  }

  return false;
}

void HandleShotDdtBombHits(std::vector<LaserShot> &shots,
                           std::vector<DdtBomb> &bombs,
                           std::vector<Centipede> &centipedes,
                           std::optional<Spider> &spider,
                           std::optional<Scorpion> &scorpion,
                           std::vector<Mushroom> &mushrooms)
{
  for (LaserShot &shot : shots)
  {
    if (!shot.IsActive())
    {
      continue;
    }

    for (DdtBomb &bomb : bombs)
    {
      if (!bomb.ExplodeIfHit(shot.GetBounds()))
      {
        continue;
      }

      shot.Deactivate();

      for (Centipede &centipede : centipedes)
      {
        if (IsCentipedeWithinBlast(centipede, bomb))
        {
          centipede.Eliminate();
        }
      }

      if (spider && spider->IsActive() &&
          bomb.IsWithinBlast(spider->GetBounds()))
      {
        spider->Deactivate();
      }

      if (scorpion && scorpion->IsActive() &&
          bomb.IsWithinBlast(scorpion->GetBounds()))
      {
        scorpion->Deactivate();
      }

      mushrooms.erase(
          std::remove_if(mushrooms.begin(), mushrooms.end(),
                         [&bomb](const Mushroom &mushroom)
                         { return bomb.IsWithinBlast(mushroom.GetBounds()); }),
          mushrooms.end());
      break;
    }
  }

  centipedes.erase(
      std::remove_if(centipedes.begin(), centipedes.end(),
                     [](const Centipede &centipede)
                     { return centipede.IsEliminated(); }),
      centipedes.end());
}

void UpdateDdtBombs(std::vector<DdtBomb> &bombs)
{
  for (DdtBomb &bomb : bombs)
  {
    bomb.Update();
  }

  bombs.erase(
      std::remove_if(bombs.begin(), bombs.end(),
                     [](const DdtBomb &bomb)
                     { return bomb.IsFinished(); }),
      bombs.end());
}

int main()
{
  const int screen_width = 1600;
  const int screen_height = 900;

  raylib::Window window(screen_width, screen_height, "Centipede");
  window.SetTargetFPS(60);

  std::optional<raylib::Font> custom_font;
  ::Font ui_font = raylib::FontUnmanaged();

  for (const std::string &path : {
           std::string("resources/fonts/Silkscreen-Regular.ttf"),
           std::string("../resources/fonts/Silkscreen-Regular.ttf")})
  {
    if (!std::ifstream(path).good())
    {
      continue;
    }

    try
    {
      custom_font.emplace(path, 60);
      ui_font = *custom_font;
      break;
    }
    catch (const raylib::RaylibException &)
    {
    }
  }

  GameRenderer renderer;

  // The title art is optional, so the start screen still works if the
  // image cannot be found when the executable is launched from bin.
  std::optional<raylib::Texture> title_cover;
  for (const std::string &path : {
           std::string("resources/covers/centipede-cover.png"),
           std::string("../resources/covers/centipede-cover.png")})
  {
    if (!std::ifstream(path).good())
    {
      continue;
    }

    try
    {
      title_cover.emplace(path);
      break;
    }
    catch (const raylib::RaylibException &)
    {
    }
  }

  const float blaster_width = 50;
  const float blaster_height = 25;
  Blaster blaster(
      screen_width / 2 - blaster_width / 2,
      screen_height - blaster_height - 10,
      blaster_width,
      blaster_height,
      6);

  std::vector<LaserShot> shots;

  const float segment_size = 28;
  const std::string mushrooms_path =
      std::ifstream("resources/mushrooms.txt").good()
          ? "resources/mushrooms.txt"
          : "../resources/mushrooms.txt";
  std::vector<Centipede> centipedes;
  SpawnInitialCentipede(centipedes, segment_size, screen_width);
  std::vector<Mushroom> mushrooms =
      LoadMushroomsFromFile(mushrooms_path, segment_size);
  Score score;
  const int starting_lives = 3;
  Lives lives(starting_lives);

const std::string high_score_path =
      std::ifstream("resources/highscores.txt").good()
          ? "resources/highscores.txt"
          : "../resources/highscores.txt";
  HighScores high_scores{high_score_path};
  bool score_saved = false;
  std::string initials;

  const float spider_size = 40;
  const Bounds spider_area{
      0, screen_height - 220.0f,
      static_cast<float>(screen_width), 190.0f};
  std::optional<Spider> spider;
  int spider_spawn_timer = GetRandomValue(120, 240);
  int spider_direction_timer = 0;
  int spider_horizontal_direction = 0;
  int spider_vertical_direction = 0;

  std::optional<Scorpion> scorpion;
  int scorpion_spawn_timer = GetRandomValue(360, 600);

  std::vector<DdtBomb> ddt_bombs;
  int ddt_bomb_spawn_timer = GetRandomValue(240, 420);

  GameState state = GameState::kStartScreen;

  while (!window.ShouldClose())
  {
    window.BeginDrawing();
    window.ClearBackground(raylib::Color::Black());
    renderer.DrawStarfield(screen_width, screen_height);

    switch (state)
    {
    case GameState::kStartScreen:
    {
      const float controls_y = title_cover ? 530.0f : 280.0f;

      if (title_cover)
      {
        const float scale = std::min(
            720.0f / title_cover->GetWidth(),
            420.0f / title_cover->GetHeight());
        const float cover_width = title_cover->GetWidth() * scale;
        const float cover_height = title_cover->GetHeight() * scale;

        const ::Rectangle source{
            0, 0, static_cast<float>(title_cover->GetWidth()),
            static_cast<float>(title_cover->GetHeight())};
        const ::Rectangle destination{
            (screen_width - cover_width) / 2, 35.0f,
            cover_width, cover_height};
        title_cover->Draw(source, destination, {}, 0.0f,
                          raylib::Color::White());
      }
      else
      {
      Text title_text{ui_font, "CENTIPEDE", 60};
      title_text.Draw(raylib::Vector2{static_cast<float>(screen_width / 2 - 150), 100});
      }
      Text controls_text{ui_font, "LEFT / RIGHT ARROW KEYS - Move the blaster", 24};
      controls_text.Draw(raylib::Vector2{static_cast<float>(screen_width / 2 - 260), controls_y});

      Text pause_text{ui_font, "P - Pause / resume", 24};
      pause_text.Draw(raylib::Vector2{static_cast<float>(screen_width / 2 - 260), controls_y + 40});

      Text reset_text{ui_font, "R - Reset the blaster to its starting position", 24};
      reset_text.Draw(raylib::Vector2{static_cast<float>(screen_width / 2 - 260), controls_y + 80});

      Text fire_text{ui_font, "SPACE - Fire", 24};
      fire_text.Draw(raylib::Vector2{static_cast<float>(screen_width / 2 - 260), controls_y + 120});

      Text start_text{ui_font, "Press ENTER to start", 30};
      start_text.Draw(raylib::Vector2{static_cast<float>(screen_width / 2 - 160), controls_y + 180});

      if (IsKeyPressed(KEY_ENTER))
      {
        state = GameState::kPlaying;
      }
      break;
    }

        case GameState::kPlaying:
    {
      if (IsKeyPressed(KEY_P))
      {
        state = GameState::kPaused;
      }
      else if (IsKeyPressed(KEY_R))
      {
        blaster.Reset();
      }
      else
      {
      int horizontal_direction = 0;
      int vertical_direction = 0;

      if (IsKeyDown(KEY_LEFT))
      {
      horizontal_direction -= 1;
      }
      if (IsKeyDown(KEY_RIGHT))
      {
      horizontal_direction += 1;
      }
      if (IsKeyDown(KEY_UP))
      {
      vertical_direction -= 1;
      }
      if (IsKeyDown(KEY_DOWN))
      {
      vertical_direction += 1;
      }

      blaster.Move(horizontal_direction, vertical_direction, spider_area);
      }

      if (state == GameState::kPlaying)
      {
        FireShotIfRequested(shots, blaster);
        for (LaserShot &shot : shots)
        {
          shot.Update();
        }

        MaybeSpawnSpider(spider, spider_spawn_timer,spider_area, spider_size, 3);
        UpdateSpider(spider, spider_horizontal_direction, spider_vertical_direction, spider_direction_timer,spider_area);
        MaybeSpawnScorpion(scorpion, scorpion_spawn_timer,spider_area, screen_width);
        UpdateScorpion(scorpion, screen_width, mushrooms);
        MaybeSpawnDdtBomb(ddt_bombs, ddt_bomb_spawn_timer,
                          spider_area, screen_width);
        UpdateDdtBombs(ddt_bombs);
        UpdateCentipedes( centipedes, screen_width, screen_height,GetMushroomBounds(mushrooms),GetPoisonousMushroomBounds(mushrooms));
        Bounds blaster_bounds{blaster.GetX(), blaster.GetY(),
                      blaster.GetWidth(), blaster.GetHeight()};

        bool centipede_hit_blaster = std::any_of(
        centipedes.begin(), centipedes.end(),
        [&blaster_bounds](const Centipede &centipede)
        {
        return centipede.Intersects(blaster_bounds);
        });

        bool spider_hit_blaster =
        spider && spider->IsActive() &&
        Overlaps(spider->GetBounds(), blaster_bounds);

        if (centipede_hit_blaster || spider_hit_blaster)
        {
        if (LoseLifeAndRespawn(lives, blaster, centipedes, shots,
                        spider, segment_size, screen_width))
        {
        state = GameState::kLost;
        }
        }
        else
        {
        HandleShotDdtBombHits(shots, ddt_bombs, centipedes, spider,
                        scorpion, mushrooms);
        HandleShotCentipedeHits(shots, centipedes, mushrooms,
                          segment_size, score);
        HandleShotMushroomHits(shots, mushrooms, score);
        HandleShotSpiderHits(shots, spider, score);
        RemoveInactiveShots(shots);

        if (centipedes.empty())
        {
        state = GameState::kWon;
        }
      }
    }

      renderer.DrawWorld(mushrooms, spider, scorpion, ddt_bombs,
                        centipedes, shots, blaster);
      renderer.DrawHud(score, lives, ui_font, screen_width);
      break;
    }

    case GameState::kPaused:
    {
      // The blaster is drawn but never updated here, so movement genuinely
      // stops rather than merely being hidden behind the paused message.
      renderer.DrawWorld(mushrooms, spider, scorpion, ddt_bombs,
                        centipedes, shots, blaster);
      renderer.DrawHud(score, lives, ui_font, screen_width);

      Text paused_text{ui_font, "PAUSED - Press P to resume", 36};
      paused_text.Draw(raylib::Vector2{static_cast<float>(screen_width / 2 - 260), static_cast<float>(screen_height / 2 - 20)});

      if (IsKeyPressed(KEY_P))
      {
        state = GameState::kPlaying;
      }
      else if (IsKeyPressed(KEY_R))
      {
        blaster.Reset();
        state = GameState::kPlaying;
      }
      
            break;
    }

    case GameState::kWon:
    case GameState::kLost:
    {
      renderer.DrawWorld(mushrooms, spider, scorpion, ddt_bombs,
                         centipedes, shots, blaster);
      renderer.DrawHud(score, lives, ui_font, screen_width);

      Text result_text{
          ui_font, state == GameState::kWon ? "YOU WIN" : "GAME OVER", 60};
      result_text.Draw(raylib::Vector2{
          static_cast<float>(screen_width / 2 - 180),
          static_cast<float>(screen_height / 2 - 190)});

      const bool awaiting_initials =
          !score_saved && high_scores.Qualifies(score.GetTotal());

      if (awaiting_initials)
      {
        UpdateInitials(initials);
        std::string displayed_initials = initials;
        displayed_initials.append(3 - displayed_initials.size(), '_');

        Text input_text{ui_font, "HIGH-SCORE ENTRY: " + displayed_initials +
                            "  (ENTER TO SAVE)",
                        24};
        input_text.Draw(raylib::Vector2{
            static_cast<float>(screen_width / 2 - 250),
            static_cast<float>(screen_height / 2 - 100)});

        if (IsKeyPressed(KEY_ENTER))
        {
          score_saved = high_scores.Add(initials, score.GetTotal());
        }
      }
      else
      {
        Text restart_text{"Press ENTER to play again", 24};
        restart_text.Draw(raylib::Vector2{
            static_cast<float>(screen_width / 2 - 150),
            static_cast<float>(screen_height / 2 - 100)});
      }

      renderer.DrawHighScores(high_scores, ui_font, screen_width,
                              static_cast<float>(screen_height / 2 - 30));

      if (!awaiting_initials && IsKeyPressed(KEY_ENTER))
      {
        blaster.Reset();
        shots.clear();
        spider.reset();
        scorpion.reset();
        ddt_bombs.clear();
        ddt_bomb_spawn_timer = GetRandomValue(240, 420);
        scorpion_spawn_timer = GetRandomValue(360, 600);
        spider_spawn_timer = GetRandomValue(120, 240);
        spider_direction_timer = 0;
        spider_horizontal_direction = 0;
        spider_vertical_direction = 0;
        SpawnInitialCentipede(centipedes, segment_size, screen_width);
        mushrooms = LoadMushroomsFromFile(
            mushrooms_path, segment_size);
        score.Reset();
        lives.Reset(starting_lives);
        score_saved = false;
        initials.clear();
        state = GameState::kPlaying;
      }
      break;
    }
    }

    window.EndDrawing();
  }

  return 0;
  }