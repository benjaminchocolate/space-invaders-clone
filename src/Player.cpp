#include "Player.h"

Player::Player(raylib::Vector2 position, const raylib::Texture2D& texture,
               int lives)
    : Sprite(position, texture), lives(lives)
{
}

int Player::getScore() const { return score; }

void Player::addScore(int points) { score += points; }

int Player::getLives() const { return lives; }

void Player::loseLife()
{
  if (lives > 0) --lives;
  if (lives == 0) kill();
}
