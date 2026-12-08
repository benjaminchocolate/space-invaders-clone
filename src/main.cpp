#include "raylib.h"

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

  Texture2D tex = LoadTexture("assets/player.png");

  Vector2 pos = {(screenWidth - tex.width) / 2.0f,
                 screenHeight - tex.height - 20.0f};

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
    ClearBackground(BLACK);
    DrawText("Score", 10, 10, 20, RAYWHITE);
    DrawTextureV(tex, pos, WHITE);
    EndDrawing();
  }

  UnloadTexture(tex);
  CloseWindow();  // Close window and OpenGL context

  return 0;
}
