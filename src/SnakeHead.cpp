#include "GameObject.h"
#include <SFML/Graphics.hpp>
#include "SnakeHead.h"
#include "GameConstants.h"
#include "SnakeDirection.h"
#include <iostream>


SnakeHead::SnakeHead(sf::Texture* texture, sf::Vector2f pos) :
	GameObject(texture, sf::IntRect{ {0,0},{GameConstants::SPRITE_SIZE,GameConstants::SPRITE_SIZE} }, pos) 
{
	setTextureRect(_textureRect);
	setOrigin(sf::Vector2f(GameConstants::SPRITE_SIZE/2.f, GameConstants::SPRITE_SIZE / 2.f));
	setPosition(pos);
}


void SnakeHead::animate(float deltaTime)
{
	if (isDead)
	{
		if (_textureRect.position.x != GameConstants::SPRITE_SIZE * 2)
		{
			_textureRect.position.x = GameConstants::SPRITE_SIZE * 2;
			setTextureRect(_textureRect);
		}
	}
	else {
		timePassedAnimation += deltaTime;

		if (timePassedAnimation >= updateSpeed)
		{
			//std::cout << timePassedAnimation << '\n';
			if (_textureRect.position.x == 0)
				_textureRect.position.x = GameConstants::SPRITE_SIZE;
			else
				_textureRect.position.x = 0;

			setTextureRect(_textureRect);

			timePassedAnimation -= updateSpeed;
		}
	}
}


void SnakeHead::moveHead(float deltaTime) 
{
	timePassedMovement += deltaTime;

	if (timePassedMovement >= updateSpeed)
	{
		switch (direction)
		{
		case SnakeDirection::up:
			move(sf::Vector2f(0, -GameConstants::CELL_SIZE));
			break;
		case SnakeDirection::down:
			move(sf::Vector2f(0, GameConstants::CELL_SIZE));
			break;
		case SnakeDirection::right:
			move(sf::Vector2f(GameConstants::CELL_SIZE, 0));
			break;
		case SnakeDirection::left:
			move(sf::Vector2f(-GameConstants::CELL_SIZE, 0));
			break;
		}

		keyPressed = false;
		timePassedMovement -= updateSpeed;
		updatedThisFrame = true;
	}
}


void SnakeHead::getInputs() 
{
	if ((sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Up)) && !keyPressed)
	{
		if (direction == SnakeDirection::left || direction == SnakeDirection::right)
		{
			direction = SnakeDirection::up;
			keyPressed = true;
			setRotation(sf::Angle(sf::degrees(180)));
		}
	}

	if ((sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Down)) && !keyPressed)
	{
		if (direction == SnakeDirection::left || direction == SnakeDirection::right)
		{
			direction = SnakeDirection::down;
			keyPressed = true;
			setRotation(sf::Angle(sf::degrees(0)));
		}
	}

	if ((sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right)) && !keyPressed)
	{
		if (direction == SnakeDirection::up || direction == SnakeDirection::down)
		{
			direction = SnakeDirection::right;
			keyPressed = true;
			setRotation(sf::Angle(sf::degrees(270)));
		}
	}

	if ((sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left)) && !keyPressed)
	{
		if (direction == SnakeDirection::up || direction == SnakeDirection::down)
		{
			direction = SnakeDirection::left;
			keyPressed = true;
			setRotation(sf::Angle(sf::degrees(90)));
		}
	}
}


void SnakeHead::Update(float deltaTime) 
{
	animate(deltaTime);

	getInputs();

	moveHead(deltaTime);
}


void SnakeHead::Render(sf::RenderWindow* window) 
{
	window->draw(*this);
}