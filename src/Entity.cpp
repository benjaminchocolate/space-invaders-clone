#include "Entity.h"

Entity::Entity(const raylib::Texture2D& texture, raylib::Vector2 position)
    : texture(texture), position(position)
{
}

const raylib::Texture2D& Entity::getTexture() const { return texture; }

raylib::Vector2 Entity::getPosition() const { return position; }

raylib::Vector2 Entity::setPosition(raylib::Vector2 position)
{
  this->position = position;
}