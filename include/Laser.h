#pragma once
#include "Entity.h"

class Laser : public Entity
{
 public:
  Laser(raylib::Vector2 position);
  void draw() const override;
  void update(float deltaTime);

 private:
  float speed = 500.0f;  // pixels per second
};
