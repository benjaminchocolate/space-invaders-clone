#include "Entity.h"

Entity::Entity(raylib::Vector2 position, raylib::Vector2 size)
    : position(position), size(size)
{
}

// Getters
raylib::Vector2 Entity::getPosition() const { return position; }
bool Entity::isAlive() const { return this->alive; }
raylib::Rectangle Entity::getBounds() const
{
  return raylib::Rectangle(position, size);
}

// Setters
void Entity::setPosition(raylib::Vector2 newPosition)
{
  this->position = newPosition;
}
void Entity::kill() { this->alive = false; }
