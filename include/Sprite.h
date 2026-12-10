#pragma once

#include "Entity.h"
#include "raylib-cpp.hpp"

class Sprite : public Entity
{
 public:
  Sprite(raylib::Vector2 position, const raylib::Texture2D& texture);

  void draw() const override;

 private:
  const raylib::Texture2D* texture;
};
