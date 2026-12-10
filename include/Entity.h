#pragma once

#include "raylib-cpp.hpp"  // IWYU pragma: keep

class Entity
{
 public:
  Entity(raylib::Vector2 position, raylib::Vector2 size);
  virtual ~Entity() = default;

  virtual void draw() const = 0;

  raylib::Vector2 getPosition() const;
  void setPosition(raylib::Vector2 position);
  raylib::Rectangle getBounds() const;
  bool collidesWith(const Entity& other) const;

  bool isAlive() const;
  void kill();

 private:
  raylib::Vector2 position;
  raylib::Vector2 size;
  bool alive = true;
};
