#include "Entity.h"

Entity::Entity(raylib::Vector2 position, raylib::Vector2 size)
    : position(position), size(size)
{
}

raylib::Vector2 Entity::getPosition() const { return position; }

void Entity::setPosition(raylib::Vector2 position)
{
  this->position = position;
}

raylib::Rectangle Entity::getBounds() const
{
  return raylib::Rectangle(position, size);
}

bool Entity::collidesWith(const Entity& other) const
{
  return getBounds().CheckCollision(other.getBounds());
}

bool Entity::isAlive() const { return alive; }

void Entity::kill() { alive = false; }
