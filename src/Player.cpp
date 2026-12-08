
/*******************************************************************************************
 *
 *   raylib [core] example - input keys
 *
 *   Example complexity rating: [★☆☆☆] 1/4
 *
 *   Example originally created with raylib 1.0, last time updated with
 * raylib 1.0
 *
 *   Example licensed under an unmodified zlib/libpng license, which is an
 * OSI-certified, BSD-like license that allows static linking with closed source
 * software
 *
 *   Copyright (c) 2014-2025 Ramon Santamaria (@raysan5)
 *
 ********************************************************************************************/

#include "raylib.h"

//------------------------------------------------------------------------------------
// Program main entry point
//------------------------------------------------------------------------------------
int main(void)
{
  const int screenWidth = 1920;
  const int screenHeight = 1080;

  SetConfigFlags(FLAG_WINDOW_RESIZABLE);
  InitWindow(screenWidth, screenHeight, "Untitled Shooter");
  SetTargetFPS(240);

  Image icon = LoadImage("red.png");
  SetWindowIcon(icon);
  UnloadImage(icon);

  // Option B: one-step (skip the Image entirely)
  Texture2D tex = LoadTexture("assets/player.png");

  Vector2 pos = {(screenWidth - tex.width) / 2.0f,
                 screenHeight - tex.height - 20.0f};

  // Main game loop

  while (!WindowShouldClose())
  {
    if (IsKeyDown(KEY_RIGHT)) pos.x += 2.0f;
    if (IsKeyDown(KEY_LEFT)) pos.x -= 2.0f;

    // follow the real window size
    pos.y = GetScreenHeight() - tex.height - 20.0f;
    if (pos.x < 0) pos.x = 0;
    if (pos.x > GetScreenWidth() - tex.width)
      pos.x = GetScreenWidth() - tex.width;

    BeginDrawing();
    ClearBackground(RAYWHITE);
    DrawText("Score", 10, 10, 20, DARKGRAY);
    DrawTextureV(tex, pos, WHITE);
    EndDrawing();
    //----------------------------------------------------------------------------------
  }

  UnloadTexture(tex);

  CloseWindow();  // Close window and OpenGL context
  return 0;
}
