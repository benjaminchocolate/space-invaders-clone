#pragma once

#include "raylib-cpp.hpp"

class Entity
{
 public:
  Entity(const raylib::Texture2D& texture, raylib::Vector2 position);

  const raylib::Texture2D& getTexture() const;
  raylib::Vector2 getPosition() const;

  void raylib::Vector2 setPosition(raylib::Vector2 position);

 private:
  const raylib::Texture2D& texture;
  raylib::Vector2 position;
  // add is alive?
};