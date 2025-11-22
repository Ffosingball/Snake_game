#include "GameObject.h"
#include <SFML/Graphics.hpp>
#include "PowerUp.h"
#include "GameConstants.h"

PowerUp::PowerUp(sf::Texture* texture, sf::Vector2f pos, int type) :
	GameObject(texture, sf::IntRect{ {GameConstants::SPRITE_SIZE*3,GameConstants::SPRITE_SIZE * (type == 1 ? 2 : 3)},{GameConstants::SPRITE_SIZE,GameConstants::SPRITE_SIZE} }, pos), type{type}
{
	setTextureRect(_textureRect);
	setOrigin(sf::Vector2f(GameConstants::SPRITE_SIZE / 2.f, GameConstants::SPRITE_SIZE / 2.f));
	setPosition(pos);
}


void PowerUp::Update(float deltaTime)
{
	timePassedAnimation += deltaTime;

	if (timePassedAnimation >= updateSpeed)
	{
		if (_textureRect.position.x == GameConstants::SPRITE_SIZE*2)
			_textureRect.position.x = GameConstants::SPRITE_SIZE*3;
		else
			_textureRect.position.x = GameConstants::SPRITE_SIZE*2;

		setTextureRect(_textureRect);

		timePassedAnimation -= updateSpeed;
	}
}


void PowerUp::Render(sf::RenderWindow* window)
{
	window->draw(*this);
}


int PowerUp::getPowerUpType() 
{
	return type;
}