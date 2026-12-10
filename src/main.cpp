#include <algorithm>

#include "Sprite.h"
#include "raylib-cpp.hpp"

int main()
{
  // raylib::Image background("assets/background.jpg");

  constexpr int screenWidth = 1920;
  constexpr int screenHeight = 1080;

  // RAII: the window closes and the texture unloads when they go out of scope.
  raylib::Window window(screenWidth, screenHeight, "Untitled Shooter",
                        FLAG_WINDOW_RESIZABLE);
  window.SetTargetFPS(240);

  {
    raylib::Image icon("assets/red.png");
    window.SetIcon(icon);
  }

  struct Textures
  {
    raylib::Texture2D background{"assets/background.jpg"};
    raylib::Texture2D green{"assets/green.png"};
    raylib::Texture2D red{"assets/red.png"};
    raylib::Texture2D player{"assets/player.png"};
    raylib::Texture2D yellow{"assets/yellow.png"};
  } textures;

  raylib::AudioDevice audio;

  raylib::Music music("assets/music.mp3");
  music.SetVolume(0.8f);
  music.Play();

  raylib::Vector2 pos{(screenWidth - textures.player.width) / 2.0f,
                      screenHeight - textures.player.height - 20.0f};
  Sprite player(pos, textures.player);

  while (!window.ShouldClose())
  {
    textures.background.Draw(
        raylib::Rectangle(textures.background.GetSize()),  // the whole image
        raylib::Rectangle(0, 0, window.GetWidth(),
                          window.GetHeight()),  // the whole window
        {0, 0}, 0.0f,
        raylib::Color::White().Fade(
            0.1f));  // 0 = invisible, 1 = full brightness

    music.Update();

    if (IsKeyDown(KEY_RIGHT)) pos.x += 2.0f;
    if (IsKeyDown(KEY_LEFT)) pos.x -= 2.0f;

    // follow the real window size
    pos.y = window.GetHeight() - textures.player.height - 20.0f;
    pos.x = std::clamp(
        pos.x, 0.0f,
        static_cast<float>(window.GetWidth() - textures.player.width));

    player.setPosition(pos);

    window.BeginDrawing();
    window.ClearBackground(raylib::Color::Black());
    raylib::DrawText("Score:", 10, 10, 20, raylib::Color::RayWhite());
    player.draw();
    window.EndDrawing();
  }

  return 0;
}
