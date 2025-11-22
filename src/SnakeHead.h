#pragma once

#include <SFML/Graphics.hpp>
#include "GameObject.h"
#include "SnakeDirection.h"

class SnakeHead : public GameObject
{
public:
	SnakeHead(sf::Texture* texture, sf::Vector2f pos);

	void Update(float deltaTime) override;

	void Render(sf::RenderWindow* window) override;

	virtual ~SnakeHead() = default;

private:
	void animate(float deltaTime);

	void moveHead(float deltaTime);

	void getInputs();

	float timePassedAnimation{0.f};
	float timePassedMovement{ 0.f };
	SnakeDirection direction{ SnakeDirection::down };
	bool keyPressed{ false };
};