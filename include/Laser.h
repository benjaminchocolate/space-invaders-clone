#pragma once

#include "Entity.h"
#include "raylib-cpp.hpp"  // IWYU pragma: keep

class Laser : public Entity
{
 public:
  // Negative velocity moves up, positive moves down.
  explicit Laser(raylib::Vector2 muzzle, float velocity = -500.0f);

  void update(float deltaTime);
  void draw() const override;

 private:
  static constexpr float width = 5.0f;
  static constexpr float height = 15.0f;
  float velocity;  // pixels per second
};
