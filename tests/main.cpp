#include <cstdio>

#include "Alien.h"
#include "Fleet.h"
#include "Laser.h"
#include "Player.h"
#include "raylib-cpp.hpp"  // IWYU pragma: keep

namespace
{
int failures = 0;

// assert() is disabled in Release builds.
#define check(condition)                                                 \
  do                                                                     \
  {                                                                      \
    if (!(condition))                                                    \
    {                                                                    \
      std::printf("FAILED %s:%d: %s\n", __FILE__, __LINE__, #condition); \
      ++failures;                                                        \
    }                                                                    \
  } while (false)

// Stand-in textures with no image, since tests run without a window.
const raylib::Texture2D alienTexture(::Texture{0, 40, 32, 1, 0});
const raylib::Texture2D playerTexture(::Texture{0, 60, 30, 1, 0});

void testLaserMovesUp()
{
  Laser laser({100.0f, 500.0f});
  float startY = laser.getBounds().y;
  check(startY + laser.getBounds().height == 500.0f);
  laser.update(0.5f);
  check(laser.getBounds().y == startY - 250.0f);
}

void testBombMovesDown()
{
  Laser bomb({100.0f, 500.0f}, 300.0f);
  check(bomb.getBounds().y == 500.0f);
  bomb.update(1.0f);
  check(bomb.getBounds().y == 800.0f);
}

void testCollision()
{
  Alien alien({100.0f, 100.0f}, alienTexture, 10);
  check(alien.collidesWith(Laser({120.0f, 140.0f})));
  check(!alien.collidesWith(Laser({300.0f, 140.0f})));
}

void testPlayerScore()
{
  Player player({0.0f, 0.0f}, playerTexture);
  check(player.getScore() == 0);
  player.addScore(30);
  player.addScore(10);
  check(player.getScore() == 40);
}

void testPlayerLives()
{
  Player player({0.0f, 0.0f}, playerTexture);
  check(player.getLives() == 3);
  player.loseLife();
  player.loseLife();
  check(player.getLives() == 1);
  check(player.isAlive());
  player.loseLife();
  check(player.getLives() == 0);
  check(!player.isAlive());
  player.loseLife();
  check(player.getLives() == 0);
}

void testFleetHit()
{
  Fleet fleet(0.0f, 1000.0f);
  fleet.add(Alien({100.0f, 100.0f}, alienTexture, 30));
  fleet.add(Alien({200.0f, 100.0f}, alienTexture, 10));

  check(fleet.hit(Laser({500.0f, 140.0f})) == 0);
  check(fleet.getAliens().size() == 2);
  check(fleet.hit(Laser({120.0f, 140.0f})) == 30);
  check(fleet.getAliens().size() == 1);
  check(fleet.hit(Laser({220.0f, 140.0f})) == 10);
  check(fleet.isEmpty());
}

void testFleetBottom()
{
  Fleet fleet(0.0f, 1000.0f);
  check(fleet.getBottom() == 0.0f);
  fleet.add(Alien({100.0f, 100.0f}, alienTexture, 10));
  fleet.add(Alien({100.0f, 200.0f}, alienTexture, 10));
  check(fleet.getBottom() == 232.0f);
}

void testFleetMarchesSideways()
{
  Fleet fleet(0.0f, 1000.0f, 100.0f);
  fleet.add(Alien({100.0f, 100.0f}, alienTexture, 10));
  fleet.update(0.5f);
  check(fleet.getAliens()[0].getPosition().x == 150.0f);
  check(fleet.getAliens()[0].getPosition().y == 100.0f);
}

void testFleetDropsAndTurnsAtEdge()
{
  Fleet fleet(0.0f, 1000.0f, 100.0f);
  fleet.add(Alien({950.0f, 100.0f}, alienTexture, 10));
  fleet.update(0.5f);
  raylib::Rectangle bounds = fleet.getAliens()[0].getBounds();
  check(bounds.x + bounds.width <= 1000.0f);
  check(bounds.y == 100.0f + Fleet::dropDistance);

  float x = bounds.x;
  fleet.update(0.5f);
  check(fleet.getAliens()[0].getPosition().x < x);
  check(fleet.getAliens()[0].getPosition().y == bounds.y);
}

void testEmptyFleetUpdate()
{
  Fleet fleet(0.0f, 1000.0f);
  fleet.update(1.0f);
  check(fleet.isEmpty());
}
}  // namespace

int main()
{
  testLaserMovesUp();
  testBombMovesDown();
  testCollision();
  testPlayerScore();
  testPlayerLives();
  testFleetHit();
  testFleetBottom();
  testFleetMarchesSideways();
  testFleetDropsAndTurnsAtEdge();
  testEmptyFleetUpdate();

  if (failures == 0) std::printf("All tests passed.\n");
  return failures == 0 ? 0 : 1;
}
