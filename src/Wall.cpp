#include "GameObject.h"
#include <SFML/Graphics.hpp>
#include "Wall.h"
#include "GameConstants.h"

Wall::Wall(sf::Texture* texture, sf::Vector2f pos, int type) :
	GameObject(texture, sf::IntRect{ {GameConstants::SPRITE_SIZE * type,0},{GameConstants::SPRITE_SIZE,GameConstants::SPRITE_SIZE} }, pos)
{
	setTextureRect(_textureRect);
	setOrigin(sf::Vector2f(GameConstants::SPRITE_SIZE / 2.f, GameConstants::SPRITE_SIZE / 2.f));
	setPosition(pos);
}


void Wall::Update(float deltaTime)
{
}


void Wall::Render(sf::RenderWindow* window)
{
	window->draw(*this);
}