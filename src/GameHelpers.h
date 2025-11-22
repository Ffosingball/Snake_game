//Make sure you import this version for Coursework 1
#pragma once
#include <SFML/Graphics.hpp>

enum class CollisionSide { NONE, TOP_OR_BOTTOM, LEFT_OR_RIGHT, CORNER };

CollisionSide DetectCollision(sf::Sprite* circle, sf::Sprite* rect);
void CentreText(sf::Text* text, sf::Vector2f position);