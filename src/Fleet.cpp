#include "Fleet.h"

#include <algorithm>

Fleet::Fleet(float left, float right, float speed)
    : left(left), right(right), speed(speed)
{
}

void Fleet::add(const Alien& alien) { aliens.push_back(alien); }

void Fleet::update(float deltaTime)
{
  if (aliens.empty()) return;

  float step = direction * speed * deltaTime;
  if (rightEdge() + step > right)
  {
    shift({right - rightEdge(), dropDistance});
    direction = -1.0f;
  }
  else if (leftEdge() + step < left)
  {
    shift({left - leftEdge(), dropDistance});
    direction = 1.0f;
  }
  else
  {
    shift({step, 0.0f});
  }
}

int Fleet::hit(const Entity& shot)
{
  for (auto it = aliens.begin(); it != aliens.end(); ++it)
  {
    if (it->collidesWith(shot))
    {
      int points = it->getPoints();
      aliens.erase(it);
      return points;
    }
  }
  return 0;
}

const std::vector<Alien>& Fleet::getAliens() const { return aliens; }

bool Fleet::isEmpty() const { return aliens.empty(); }

float Fleet::getBottom() const
{
  float bottom = 0.0f;
  for (const Alien& alien : aliens)
  {
    raylib::Rectangle bounds = alien.getBounds();
    bottom = std::max(bottom, bounds.y + bounds.height);
  }
  return bottom;
}

void Fleet::shift(raylib::Vector2 offset)
{
  for (Alien& alien : aliens)
  {
    alien.setPosition(alien.getPosition() + offset);
  }
}

float Fleet::leftEdge() const
{
  float edge = aliens.front().getBounds().x;
  for (const Alien& alien : aliens)
  {
    edge = std::min(edge, alien.getBounds().x);
  }
  return edge;
}

float Fleet::rightEdge() const
{
  float edge = leftEdge();
  for (const Alien& alien : aliens)
  {
    raylib::Rectangle bounds = alien.getBounds();
    edge = std::max(edge, bounds.x + bounds.width);
  }
  return edge;
}
