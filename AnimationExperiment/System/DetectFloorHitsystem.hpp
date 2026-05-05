#pragma once
#include<SFML/Graphics.hpp>

struct Room;

bool IsHitFloor(sf::Vector2f Position, sf::Vector2f Hitsize, Room& room);
bool IsHitRoof(sf::Vector2f Position, sf::Vector2f Hitsize, Room& room);
bool IsHitWallLeft(sf::Vector2f Position, sf::Vector2f Hitsize, Room& room);
bool IsHitWallRight(sf::Vector2f Position, sf::Vector2f Hitsize, Room& room);

struct HitInfo {
    bool floor;
    bool roof;
    bool wallLeft;
    bool wallRight;
};
HitInfo CalcHit(sf::Vector2f position,sf::Vector2f Hitsize, Room& room);
void HitPositionFix(HitInfo hit, sf::Vector2f* Position, sf::Vector2f* Speed,sf::Vector2f HitSize);
void HitPositionFix_X(HitInfo hit, sf::Vector2f* Position, sf::Vector2f* Speed, sf::Vector2f HitSize);
void HitPositionFix_Y(HitInfo hit, sf::Vector2f* Position, sf::Vector2f* Speed, sf::Vector2f HitSize);
int DetectChangeFloor(sf::Vector2f Position,sf::Vector2f HitSize, Room& room);