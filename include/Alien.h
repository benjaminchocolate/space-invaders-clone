#pragma once

#include "Sprite.h"
#include "raylib-cpp.hpp"  // IWYU pragma: keep

class Alien : public Sprite
{
 public:
  Alien(raylib::Vector2 position, const raylib::Texture2D& texture, int points);

  int getPoints() const;

 private:
  int points;
};
