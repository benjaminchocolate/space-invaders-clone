#pragma once

#include "raylib-cpp.hpp"

class Entity
{
 public:
  Entity(raylib::Vector2 position, raylib::Vector2 size);
  virtual ~Entity() = default;

  // Getters
  raylib::Vector2 getPosition() const;
  bool isAlive() const;
  raylib::Rectangle getBounds() const;

  // Setters

  void setPosition(raylib::Vector2 position);
  void kill();

  virtual void draw() const = 0;

 private:
  raylib::Vector2 position;
  raylib::Vector2 size;
  bool alive = true;  // I want to change the name of this
};
