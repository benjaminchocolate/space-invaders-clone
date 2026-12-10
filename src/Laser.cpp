#include "Laser.h"

Laser::Laser(raylib::Vector2 position)
    : Entity(position, raylib::Vector2{5.0f, 15.0f})
{
}

void Laser::update(float deltaTime)
{
  raylib::Vector2 position = getPosition();
  position.y -= speed * deltaTime;
  setPosition(position);
}

void Laser::draw() const { DrawRectangleRec(getBounds(), WHITE); }
