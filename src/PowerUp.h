#pragma once

#include <SFML/Graphics.hpp>
#include "GameObject.h"

class PowerUp : public GameObject
{
public:
	PowerUp(sf::Texture* texture, sf::Vector2f pos, int type);

	void Update(float deltaTime) override;

	void Render(sf::RenderWindow* window) override;

	virtual ~PowerUp() = default;

	int getPowerUpType();

private:
	float timePassedAnimation{ 0.f };
	//type 1(yellow=green) - through walls, type 2(brown=red) - through snake
	int type{ 0 };
};