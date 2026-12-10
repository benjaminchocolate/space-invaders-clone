#include <algorithm>
#include <vector>

#include "Laser.h"
#include "Sprite.h"
#include "raylib-cpp.hpp"

int main()
{
  // The game always plays at this size. Each frame it is drawn onto `canvas`,
  // which is then scaled to fit the window, so the window's size never
  // changes the game itself.
  constexpr int gameWidth = 1920;
  constexpr int gameHeight = 1080;

  // RAII: the window closes and the texture unloads when they go out of scope.
  // Open smaller than the game so it fits on a laptop screen; resizing is fine.
  raylib::Window window(1280, 720, "Untitled Shooter",
                        FLAG_WINDOW_RESIZABLE | FLAG_VSYNC_HINT);
  // VSync is only a hint the driver may ignore, so also cap at the display's
  // refresh rate.
  window.SetTargetFPS(GetMonitorRefreshRate(GetCurrentMonitor()));

  raylib::RenderTexture2D canvas(gameWidth, gameHeight);
  // Smooth the canvas when it is scaled, so thin lines like text stay even.
  SetTextureFilter(canvas.texture, TEXTURE_FILTER_BILINEAR);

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
  music.SetVolume(1.2f);
  music.Play();

  raylib::Vector2 pos{(gameWidth - textures.player.width) / 2.0f,
                      gameHeight - textures.player.height - 20.0f};
  Sprite player(pos, textures.player);

  constexpr float playerSpeed = 480.0f;  // pixels per second

  std::vector<Laser> lasers;

  while (!window.ShouldClose())
  {
    // Seconds since the last frame. Multiply speeds by it so the game runs
    // at the same speed at any frame rate.
    float dt = window.GetFrameTime();

    music.Update();

    if (IsKeyDown(KEY_RIGHT)) pos.x += playerSpeed * dt;
    if (IsKeyDown(KEY_LEFT)) pos.x -= playerSpeed * dt;

    pos.x = std::clamp(pos.x, 0.0f,
                       static_cast<float>(gameWidth - textures.player.width));

    player.setPosition(pos);

    for (Laser& laser : lasers)
    {
      laser.update(dt);
    }

    // Remove lasers that have left the top of the screen.
    std::erase_if(lasers,
                  [](const Laser& laser)
                  {
                    const auto bounds = laser.getBounds();
                    return bounds.y + bounds.height < 0.0f;
                  });

    // Only one shot may be on screen.
    if (IsKeyDown(KEY_SPACE) && lasers.empty())
    {
      const auto bounds = player.getBounds();
      lasers.emplace_back(raylib::Vector2{bounds.x + bounds.width / 2.0f - 2.5f,
                                          bounds.y - 15.0f});
    }

    // 1. Draw the game onto the canvas, in game coordinates.
    canvas.BeginMode();
    raylib::Color::Black().ClearBackground();
    textures.background.Draw(
        raylib::Rectangle(textures.background.GetSize()),
        raylib::Rectangle(0, 0, gameWidth, gameHeight), {0, 0}, 0.0f,
        raylib::Color::White().Fade(0.5f));  // 0 = invisible, 1 = full
    raylib::DrawText("Score:", 20, 20, 40, raylib::Color::RayWhite());
    player.draw();
    for (const Laser& laser : lasers)
    {
      laser.draw();
    }
    canvas.EndMode();

    // 2. Scale the canvas to fit the window, keeping its shape. The leftover
    //    space stays black.
    float scale = std::min(window.GetWidth() / float(gameWidth),
                           window.GetHeight() / float(gameHeight));
    raylib::Rectangle fit((window.GetWidth() - gameWidth * scale) / 2,
                          (window.GetHeight() - gameHeight * scale) / 2,
                          gameWidth * scale, gameHeight * scale);

    window.BeginDrawing();
    window.ClearBackground(raylib::Color::Black());
    // OpenGL stores render textures upside down, so flip it with a negative
    // height.
    canvas.GetTexture().Draw(raylib::Rectangle(0, 0, gameWidth, -gameHeight),
                             fit, {0, 0}, 0.0f, raylib::Color::White());
    window.EndDrawing();
  }

  return 0;
}
