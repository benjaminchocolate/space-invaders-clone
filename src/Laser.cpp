#include "Laser.h"

Laser::Laser(raylib::Vector2 muzzle, float velocity)
    : Entity({muzzle.x - width / 2.0f,
              velocity < 0.0f ? muzzle.y - height : muzzle.y},
             {width, height}),
      velocity(velocity)
{
}

void Laser::update(float deltaTime)
{
  raylib::Vector2 position = getPosition();
  position.y += velocity * deltaTime;
  setPosition(position);
}

void Laser::draw() const
{
  DrawRectangleRec(getBounds(), velocity < 0.0f ? WHITE : YELLOW);
}
