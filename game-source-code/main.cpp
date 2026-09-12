#include <raylib-cpp.hpp>
#include "Blaster.h"
using namespace raylib;

/** @brief The overall state of the game, owned and switched on by main(). */
enum class GameState
{
  kStartScreen, /**< Showing the splash screen, waiting for ENTER. */
  kPlaying,     /**< Gameplay is active; the blaster responds to input. */
  kPaused       /**< Gameplay is frozen; the blaster does not update. */
};

int main()
{
  const int screen_width = 1600;
  const int screen_height = 900;

  raylib::Window window(screen_width, screen_height, "Centipede");
  window.SetTargetFPS(60);

  const float blaster_width = 50;
  const float blaster_height = 25;
  Blaster blaster(
      screen_width / 2 - blaster_width / 2,
      screen_height - blaster_height - 10,
      blaster_width,
      blaster_height,
      6);

  GameState state = GameState::kStartScreen;

  while (!window.ShouldClose())
  {
    window.BeginDrawing();
    window.ClearBackground(raylib::Color::Black());

    switch (state)
    {
    case GameState::kStartScreen:
    {
      Text title_text{"CENTIPEDE", 60};
      title_text.Draw(raylib::Vector2{static_cast<float>(screen_width / 2 - 150), 100});

      Text controls_text{"LEFT / RIGHT ARROW KEYS - Move the blaster", 24};
      controls_text.Draw(raylib::Vector2{static_cast<float>(screen_width / 2 - 260), 280});

      Text pause_text{"P - Pause / resume", 24};
      pause_text.Draw(raylib::Vector2{static_cast<float>(screen_width / 2 - 260), 320});

      Text reset_text{"R - Reset the blaster to its starting position", 24};
      reset_text.Draw(raylib::Vector2{static_cast<float>(screen_width / 2 - 260), 360});

      Text start_text{"Press ENTER to start", 30};
      start_text.Draw(raylib::Vector2{static_cast<float>(screen_width / 2 - 160), 450});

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
        blaster.Update(window);
      }
      blaster.Draw();
      break;
    }

    case GameState::kPaused:
    {
      // The blaster is drawn but never updated here, so movement genuinely
      // stops rather than merely being hidden behind the paused message.
      blaster.Draw();

      Text paused_text{"PAUSED - Press P to resume", 36};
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
    }

    window.EndDrawing();
  }

  return 0;
}
