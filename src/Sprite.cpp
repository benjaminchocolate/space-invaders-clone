#include "Sprite.h"

Sprite::Sprite(raylib::Vector2 position, const raylib::Texture2D& texture)
    : Entity(position, texture.GetSize()), texture(&texture)
{
}

void Sprite::draw() const { texture->Draw(getPosition()); }
