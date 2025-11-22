//Make sure you import this version for Coursework 1
#pragma once
#include <SFML/Graphics.hpp>
class GameObject : public sf::Sprite
{
public:
	GameObject(sf::Texture* texture, sf::IntRect rect, sf::Vector2f pos) :
		Sprite(*texture), _textureRect(rect), _pos(pos) {};
	virtual void Update(float dt) {};
	virtual void Render(sf::RenderWindow* window) = 0;
	virtual ~GameObject() {};
	
	bool updatedThisFrame = false;
	bool isDead = false;
	float updateSpeed = 0.5f;

protected:
	sf::IntRect _textureRect;
	sf::Vector2f _pos;
};

