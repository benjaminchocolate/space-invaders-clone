#pragma once

#include <vector>

#include "Alien.h"
#include "Entity.h"
#include "raylib-cpp.hpp"  // IWYU pragma: keep

class Fleet
{
 public:
  Fleet(float left, float right, float speed = 60.0f);

  void add(const Alien& alien);
  void update(float deltaTime);

  // Removes the alien `shot` hits and returns its points, or 0 on a miss.
  int hit(const Entity& shot);

  const std::vector<Alien>& getAliens() const;
  bool isEmpty() const;
  float getBottom() const;

  static constexpr float dropDistance = 30.0f;

 private:
  void shift(raylib::Vector2 offset);
  float leftEdge() const;
  float rightEdge() const;

  std::vector<Alien> aliens;
  float left;
  float right;
  float speed;             // pixels per second
  float direction = 1.0f;  // 1 = right, -1 = left
};
