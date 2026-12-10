#include <algorithm>

#include "raylib-cpp.hpp"

int main()
{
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

  struct textures
  {
    raylib::texture2D* green("assets/green.png");
    raylib::texture2D* red("assets/red.png");
    raylib::texture2D* players("assets/player.png");
    raylib::textrue2D* yellow("assets/yellow.png");

  } Textures;

  raylib::Texture2D tex("assets/player.png");

  raylib::Vector2 pos{(screenWidth - tex.width) / 2.0f,
                      screenHeight - tex.height - 20.0f};

  while (!window.ShouldClose())
  {
    if (IsKeyDown(KEY_RIGHT)) pos.x += 2.0f;
    if (IsKeyDown(KEY_LEFT)) pos.x -= 2.0f;

    // follow the real window size
    pos.y = window.GetHeight() - tex.height - 20.0f;
    pos.x = std::clamp(pos.x, 0.0f,
                       static_cast<float>(window.GetWidth() - tex.width));

    window.BeginDrawing();
    window.ClearBackground(raylib::Color::Black());
    raylib::DrawText("Score:", 10, 10, 20, raylib::Color::RayWhite());
    tex.Draw(pos);
    window.EndDrawing();
  }

  return 0;
}
