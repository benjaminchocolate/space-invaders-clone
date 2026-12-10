#include "Alien.h"

Alien::Alien(raylib::Vector2 position, const raylib::Texture2D& texture,
             int points)
    : Sprite(position, texture), points(points)
{
}

int Alien::getPoints() const { return points; }
