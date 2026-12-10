#include <algorithm>
#include <vector>

#include "Alien.h"
#include "Fleet.h"
#include "Laser.h"
#include "Player.h"
#include "raylib-cpp.hpp"  // IWYU pragma: keep

constexpr int gameWidth = 1920;
constexpr int gameHeight = 1080;

// Draws the canvas as large as fits in the window, keeping its shape.
void drawScaled(const raylib::RenderTexture2D& canvas,
                const raylib::Window& window)
{
  float scale = std::min(window.GetWidth() / float(gameWidth),
                         window.GetHeight() / float(gameHeight));
  raylib::Rectangle fit((window.GetWidth() - gameWidth * scale) / 2,
                        (window.GetHeight() - gameHeight * scale) / 2,
                        gameWidth * scale, gameHeight * scale);

  // Render textures are stored upside down, so flip with a negative height.
  canvas.GetTexture().Draw(raylib::Rectangle(0, 0, gameWidth, -gameHeight), fit,
                           {0, 0}, 0.0f, raylib::Color::White());
}

int main()
{
  raylib::Window window(1280, 720, "Space Invaders Clone",
                        FLAG_WINDOW_RESIZABLE | FLAG_VSYNC_HINT);
  window.SetTargetFPS(GetMonitorRefreshRate(GetCurrentMonitor()));
  {
    raylib::Image icon("assets/red.png");
    window.SetIcon(icon);
  }

  // The game is drawn at a fixed size onto the canvas, then scaled to the
  // window.
  raylib::RenderTexture2D canvas(gameWidth, gameHeight);
  SetTextureFilter(canvas.texture, TEXTURE_FILTER_BILINEAR);

  struct Textures
  {
    raylib::Texture2D background{"assets/background.png"};
    raylib::Texture2D green{"assets/green.png"};
    raylib::Texture2D red{"assets/red.png"};
    raylib::Texture2D player{"assets/player.png"};
    raylib::Texture2D yellow{"assets/yellow.png"};
  } textures;

  constexpr float playerSpeed = 480.0f;  // pixels per second
  constexpr float bombSpeed = 300.0f;    // pixels per second
  constexpr float bombInterval = 1.0f;   // seconds between alien shots

  auto newPlayer = [&]
  {
    return Player({(gameWidth - textures.player.width) / 2.0f,
                   gameHeight - textures.player.height - 20.0f},
                  textures.player);
  };

  auto newWave = [&]
  {
    struct Row
    {
      const raylib::Texture2D& texture;
      int points;
    };
    const Row rows[] = {{textures.yellow, 30},
                        {textures.green, 20},
                        {textures.green, 20},
                        {textures.red, 10},
                        {textures.red, 10}};
    constexpr int columns = 11;
    constexpr float spacingX = 80.0f;
    constexpr float spacingY = 60.0f;
    float startX = (gameWidth - columns * spacingX) / 2.0f;

    Fleet fleet(20.0f, gameWidth - 20.0f);
    for (int row = 0; row < 5; ++row)
    {
      for (int column = 0; column < columns; ++column)
      {
        fleet.add(Alien({startX + column * spacingX, 100.0f + row * spacingY},
                        rows[row].texture, rows[row].points));
      }
    }
    return fleet;
  };

  Player player = newPlayer();
  Fleet fleet = newWave();
  std::vector<Laser> lasers;
  std::vector<Laser> bombs;
  float bombTimer = bombInterval;

  // Start audio last. If there is no sound device (e.g. a VM), play without
  // music instead of throwing: an empty Music ignores Play() and Update().
  raylib::AudioDevice audio(true);
  raylib::Music music;
  InitAudioDevice();
  if (audio.IsReady())
  {
    music.Load("assets/music.mp3");
    music.SetVolume(1.2f);
    music.Play();
  }

  while (!window.ShouldClose())
  {
    float dt = window.GetFrameTime();

    music.Update();

    // Update
    if (!player.isAlive())
    {
      if (IsKeyPressed(KEY_ENTER))
      {
        player = newPlayer();
        fleet = newWave();
        lasers.clear();
        bombs.clear();
      }
    }
    else
    {
      raylib::Vector2 position = player.getPosition();
      if (IsKeyDown(KEY_RIGHT)) position.x += playerSpeed * dt;
      if (IsKeyDown(KEY_LEFT)) position.x -= playerSpeed * dt;
      position.x = std::clamp(position.x, 0.0f,
                              float(gameWidth - textures.player.width));
      player.setPosition(position);

      // Only one shot may be on screen.
      if (IsKeyDown(KEY_SPACE) && lasers.empty())
      {
        raylib::Rectangle bounds = player.getBounds();
        lasers.emplace_back(
            raylib::Vector2{bounds.x + bounds.width / 2.0f, bounds.y});
      }

      fleet.update(dt);

      bombTimer -= dt;
      if (bombTimer <= 0.0f && !fleet.isEmpty())
      {
        bombTimer = bombInterval;
        const std::vector<Alien>& aliens = fleet.getAliens();
        raylib::Rectangle bounds =
            aliens[GetRandomValue(0, int(aliens.size()) - 1)].getBounds();
        bombs.emplace_back(raylib::Vector2{bounds.x + bounds.width / 2.0f,
                                           bounds.y + bounds.height},
                           bombSpeed);
      }

      for (Laser& laser : lasers)
      {
        laser.update(dt);
        int points = fleet.hit(laser);
        if (points > 0)
        {
          player.addScore(points);
          laser.kill();
        }
      }
      for (Laser& bomb : bombs)
      {
        bomb.update(dt);
        if (bomb.collidesWith(player))
        {
          player.loseLife();
          bomb.kill();
        }
      }
      std::erase_if(lasers,
                    [](const Laser& laser)
                    {
                      raylib::Rectangle bounds = laser.getBounds();
                      return !laser.isAlive() || bounds.y + bounds.height < 0;
                    });
      std::erase_if(
          bombs, [](const Laser& bomb)
          { return !bomb.isAlive() || bomb.getBounds().y > gameHeight; });

      if (fleet.getBottom() >= player.getBounds().y)
      {
        while (player.isAlive()) player.loseLife();
      }

      if (fleet.isEmpty())
      {
        fleet = newWave();
        bombs.clear();
      }
    }

    // Draw
    canvas.BeginMode();
    raylib::Color::Black().ClearBackground();
    textures.background.Draw(raylib::Rectangle(textures.background.GetSize()),
                             raylib::Rectangle(0, 0, gameWidth, gameHeight),
                             {0, 0}, 0.0f, raylib::Color::White().Fade(0.5f));
    raylib::DrawText(TextFormat("Score: %d", player.getScore()), 20, 20, 40,
                     raylib::Color::RayWhite());
    for (int i = 0; i < player.getLives(); ++i)
    {
      textures.player.Draw(raylib::Vector2{
          gameWidth - (i + 1) * (textures.player.width + 10.0f) - 10.0f,
          25.0f});
    }
    for (const Alien& alien : fleet.getAliens())
    {
      alien.draw();
    }
    for (const Laser& laser : lasers)
    {
      laser.draw();
    }
    for (const Laser& bomb : bombs)
    {
      bomb.draw();
    }
    if (player.isAlive())
    {
      player.draw();
    }
    else
    {
      const char* text = "GAME OVER - press Enter to play again";
      int size = 60;
      raylib::DrawText(text, (gameWidth - MeasureText(text, size)) / 2,
                       gameHeight / 2 - size / 2, size,
                       raylib::Color::RayWhite());
    }
    canvas.EndMode();

    window.BeginDrawing();
    window.ClearBackground(raylib::Color::Black());
    drawScaled(canvas, window);
    window.EndDrawing();
  }

  return 0;
}
