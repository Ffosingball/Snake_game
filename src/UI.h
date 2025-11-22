#pragma once

#include <SFML/Graphics.hpp>
#include "GameStates.h"

class UI
{
public:
	UI(int score);

	void Update(int score, GameStates state, float deltaTime);

	void Render(sf::RenderWindow* window);

	void startGreenCountdown(float time);

	void startRedCountdown(float time);

private:
	sf::Font* font;
	sf::Text* infoText;
	sf::Text* scoreText;
	sf::Text* greenPowerUpText;
	sf::Text* redPowerUpText;
	GameStates prevState{ GameStates::playing };
	int prevScore{ 0 };
	float greenContdown{ 0.f };
	float redContdown{ 0.f };
};
