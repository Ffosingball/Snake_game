#pragma once

#include <SFML/Graphics.hpp>
#include "GameObject.h"

class Wall : public GameObject
{
public:
	//type - 0,1,2,3
	Wall(sf::Texture* texture, sf::Vector2f pos, int type);

	void Update(float deltaTime) override;

	void Render(sf::RenderWindow* window) override;

	virtual ~Wall() = default;
};