#pragma once

#include "Sprite.h"
#include "raylib-cpp.hpp"  // IWYU pragma: keep

class Player : public Sprite
{
 public:
  Player(raylib::Vector2 position, const raylib::Texture2D& texture,
         int lives = 3);

  int getScore() const;
  void addScore(int points);

  int getLives() const;
  void loseLife();

 private:
  int score = 0;
  int lives;
};
