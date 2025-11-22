#include "GameObject.h"
#include <SFML/Graphics.hpp>
#include "SnakeBody.h"
#include "GameConstants.h"

SnakeBody::SnakeBody(sf::Texture* texture, sf::Vector2f pos) :
	GameObject(texture, sf::IntRect{ {0,GameConstants::SPRITE_SIZE},{GameConstants::SPRITE_SIZE,GameConstants::SPRITE_SIZE} }, pos)
{
	setTextureRect(_textureRect);
	setOrigin(sf::Vector2f(GameConstants::SPRITE_SIZE / 2.f, GameConstants::SPRITE_SIZE / 2.f));
	setPosition(pos);
}


void SnakeBody::Update(float deltaTime)
{
	timePassedAnimation += deltaTime;

	if (timePassedAnimation >= updateSpeed)
	{
		if (_textureRect.position.x == 0)
			_textureRect.position.x = GameConstants::SPRITE_SIZE;
		else if (_textureRect.position.x == 34)
			_textureRect.position.x = GameConstants::SPRITE_SIZE*2;
		else if (_textureRect.position.x == 68)
			_textureRect.position.x = GameConstants::SPRITE_SIZE * 3;
		else
			_textureRect.position.x = 0;

		setTextureRect(_textureRect);

		timePassedAnimation -= updateSpeed;
	}
}


void SnakeBody::Render(sf::RenderWindow* window)
{
	window->draw(*this);
}