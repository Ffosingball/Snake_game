#pragma once

#include <SFML/Graphics.hpp>
#include "GameObject.h"

class Food : public GameObject
{
public:
	Food(sf::Texture* texture, sf::Vector2f pos, int type);

	void Update(float deltaTime) override;

	void Render(sf::RenderWindow* window) override;

	virtual ~Food() = default;

private:
	float timePassedAnimation{ 0.f };
};