#pragma once

#include <SFML/Graphics.hpp>
#include "GameObject.h"

class SnakeBody : public GameObject
{
public:
	SnakeBody(sf::Texture* texture, sf::Vector2f pos);

	void Update(float deltaTime) override;

	void Render(sf::RenderWindow* window) override;

	virtual ~SnakeBody() = default;

private:
	float timePassedAnimation{ 0.f };
};