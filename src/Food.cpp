#include "GameObject.h"
#include <SFML/Graphics.hpp>
#include "Food.h"
#include "GameConstants.h"

Food::Food(sf::Texture* texture, sf::Vector2f pos, int type) :
	GameObject(texture, sf::IntRect{ {0,GameConstants::SPRITE_SIZE*(type == 1 ? 2:3)},{GameConstants::SPRITE_SIZE,GameConstants::SPRITE_SIZE} }, pos)
{
	setTextureRect(_textureRect);
	setOrigin(sf::Vector2f(GameConstants::SPRITE_SIZE / 2.f, GameConstants::SPRITE_SIZE / 2.f));
	setPosition(pos);
}


void Food::Update(float deltaTime)
{
	timePassedAnimation += deltaTime;

	if (timePassedAnimation >= updateSpeed)
	{
		if (_textureRect.position.x == 0)
			_textureRect.position.x = GameConstants::SPRITE_SIZE;
		else
			_textureRect.position.x = 0;

		setTextureRect(_textureRect);

		timePassedAnimation -= updateSpeed;
	}
}


void Food::Render(sf::RenderWindow* window)
{
	window->draw(*this);
}