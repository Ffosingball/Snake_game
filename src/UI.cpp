#include "UI.h"
#include <SFML/Graphics.hpp>
#include "GameStates.h"
#include "GameHelpers.h"
#include <cmath>

constexpr sf::Vector2f INFO_POSITION{ 400,100 };
constexpr sf::Vector2f SCORE_POSITION{ 400,400 };
constexpr sf::Vector2f GREEN_POSITION{ 50,730 };
constexpr sf::Vector2f RED_POSITION{ 50,660 };
constexpr int FONT_SIZE{ 40 };
constexpr int TIMER_FONT_SIZE{ 70 };
constexpr int SCORE_FONT_SIZE{ 100 };


UI::UI(int score)
{
	//std::cout << "UI created!\n";
	font = new sf::Font("media/fonts/Doto_Rounded-Bold.ttf");
	infoText = new sf::Text(*font);
	scoreText = new sf::Text(*font);
	greenPowerUpText = new sf::Text(*font);
	redPowerUpText = new sf::Text(*font);

	//std::cout << "Font: " << font << '\n';

	scoreText->setCharacterSize(SCORE_FONT_SIZE);
	scoreText->setString(std::to_string(score));
	CentreText(scoreText, SCORE_POSITION);
	prevScore = score;

	infoText->setCharacterSize(FONT_SIZE);

	greenPowerUpText->setCharacterSize(TIMER_FONT_SIZE);
	greenPowerUpText->setFillColor(sf::Color::Green);

	redPowerUpText->setCharacterSize(TIMER_FONT_SIZE);
	redPowerUpText->setFillColor(sf::Color::Red);
}

void UI::Update(int score, GameStates curState, float deltaTime)
{
	greenContdown -= deltaTime;
	redContdown -= deltaTime;

	if (prevState != curState)
	{
		std::string s;

		switch (curState) 
		{
		case GameStates::start:
			s = "Press <Space> to start\nTo move press <Arrows> or <WASD>";
			break;
		case GameStates::playing:
			s = " ";
			break;
		case GameStates::paused:
			s = "Game is paused";
			break;
		case GameStates::gameover:
			s = "Game over!\nPress <Space> to start again";
			break;
		}

		infoText->setString(s);
		CentreText(infoText, INFO_POSITION);
		prevState = curState;
	}

	if (prevScore != score)
	{
		scoreText->setString(std::to_string(score));
		CentreText(scoreText, SCORE_POSITION);
		prevScore = score;
	}

	if (greenContdown > 0) 
	{
		greenPowerUpText->setString(std::to_string(static_cast<int>(greenContdown)));
		CentreText(greenPowerUpText, GREEN_POSITION);
	}
	else 
	{
		greenPowerUpText->setString(" ");
		CentreText(greenPowerUpText, GREEN_POSITION);
	}

	if (redContdown > 0)
	{
		redPowerUpText->setString(std::to_string(static_cast<int>(redContdown)));
		CentreText(redPowerUpText, RED_POSITION);
	}
	else
	{
		redPowerUpText->setString(" ");
		CentreText(redPowerUpText, RED_POSITION);
	}
}

void UI::Render(sf::RenderWindow* window) 
{
	window->draw(*scoreText);
	window->draw(*infoText);
	window->draw(*greenPowerUpText);
	window->draw(*redPowerUpText);
}

void UI::startGreenCountdown(float time) 
{
	greenContdown = time;
}

void UI::startRedCountdown(float time) 
{
	redContdown = time;
}