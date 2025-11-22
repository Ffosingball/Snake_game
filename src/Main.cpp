#include <filesystem>

#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>

#include "GameConstants.h"
#include "UI.h"
#include "GameStates.h"
#include "SnakeHead.h"
#include <vector>
#include <iostream>
#include "SnakeBody.h"
#include <random>
#include "Food.h"
#include "GameHelpers.h"
#include "Wall.h"
#include "PowerUp.h"

const int NUM_OF_FOOD{ 3 };
const float SPEED_UP_MULTIPLIER{ 0.96f };
const int MIN_X_FREE_OF_WALL{ 10 };
const int MAX_X_FREE_OF_WALL{ 14 };
const int MIN_Y_FREE_OF_WALL{ 13 };
const int MAX_Y_FREE_OF_WALL{ 17 };
const float POWER_UP_CHANCE{ 0.3f };
const float POWER_UP_DURATION{ 10.f };

sf::Texture backgroundText("media/textures/Background.png");
sf::Texture spriteText("media/textures/SnakeSpritesheetQuarter.png");
sf::Texture wallText("media/textures/wall.png");
sf::Sprite background(backgroundText);
std::vector<GameObject*> snake;
std::vector<GameObject*> food;
std::vector<GameObject*> walls;
std::mt19937 random{ std::random_device{}() };
std::uniform_int_distribution<int> position(1,GameConstants::NUMBER_OF_CELLS);
std::uniform_int_distribution<int> foodType(1, 2);
std::uniform_int_distribution<int> wallTypeGen(0, 3);
std::uniform_int_distribution<int> wallLengthGen(4, 6);
std::uniform_int_distribution<int> numOfWallsGen(10, 20);
std::uniform_real_distribution<float> usualRandom(0.f, 1.f);
GameStates state{ GameStates::start };
int score{ 5 };
bool spacePressed{ false };
UI ui(score);

sf::SoundBuffer chompBuf("media/sfx/chomp.wav");
sf::SoundBuffer crashBuf("media/sfx/Crash.wav");
sf::SoundBuffer tickBuf("media/sfx/tick.wav");
sf::Sound chompSFX(chompBuf);
sf::Sound crashSFX(crashBuf);
sf::Sound tickSFX(tickBuf);

const float MUSIC_LENGTH{ 100.f };
float musicTimer{0.f};
sf::Music music("media/music/On the Cool Side.wav");

bool canGoThroughWalls{ false };
bool canGoThroughSnake{ false };
float greenCountdown{ 0.f };
float redCountdown{ 0.f };


GameObject* SpawnFood() 
{
    bool insideWall = true;

    GameObject* food;
    if(usualRandom(random)>POWER_UP_CHANCE)
        food = new Food(&spriteText, sf::Vector2f(position(random) * GameConstants::CELL_SIZE - GameConstants::BORDER_SIZE, position(random) * GameConstants::CELL_SIZE - GameConstants::BORDER_SIZE), foodType(random));
    else
        food = new PowerUp(&spriteText, sf::Vector2f(position(random) * GameConstants::CELL_SIZE - GameConstants::BORDER_SIZE, position(random) * GameConstants::CELL_SIZE - GameConstants::BORDER_SIZE), foodType(random));

    while (insideWall)
    {
        for (int i = 0; i < walls.size(); i++) 
        {
            if (DetectCollision(food, walls[i]) != CollisionSide::NONE) 
            {
                food->setPosition(sf::Vector2f(position(random) * GameConstants::CELL_SIZE - GameConstants::BORDER_SIZE, position(random) * GameConstants::CELL_SIZE - GameConstants::BORDER_SIZE));
            }
        }

        insideWall = false;
    }

    return food;
}


bool ProperPosition(sf::Vector2f pos)
{
    if (pos.x > 0 && pos.x <= GameConstants::NUMBER_OF_CELLS && pos.y > 0 && pos.y <= GameConstants::NUMBER_OF_CELLS)
    {
        if (!(pos.x >= MIN_X_FREE_OF_WALL && pos.x <= MAX_X_FREE_OF_WALL && pos.y >= MIN_Y_FREE_OF_WALL && pos.y <= MAX_Y_FREE_OF_WALL))
        {
            if (pos.x == 12)
            {
                if (pos.y == 12 || pos.y == 11 || pos.y == 10 || pos.y == 9 || pos.y == 8)
                {
                    return false;
                }
            }

            return true;
        }

        return false;
    }

    return false;
}


void GenerateWalls() 
{
    int numOfWalls = numOfWallsGen(random);

    for (int i = 0; i < numOfWalls; i++) 
    {
        bool correctInitPos{ false };
        sf::Vector2f initPos{0,0};
        while (!correctInitPos) 
        {
            initPos.x = position(random);
            initPos.y = position(random);

            correctInitPos = ProperPosition(initPos);
        }

        int wallLength = wallLengthGen(random);
        int direction = wallTypeGen(random);
        int wallType = wallTypeGen(random);

        walls.push_back(new Wall(&wallText, sf::Vector2f{ initPos.x * GameConstants::CELL_SIZE - GameConstants::BORDER_SIZE,initPos.y * GameConstants::CELL_SIZE - GameConstants::BORDER_SIZE },wallType));
        //std::cout << initPos.x << "; " << initPos.y << '\n';

        for (int j = 1; j < wallLength; j++) 
        {
            switch (direction) 
            {
            case 0:
                initPos.y--;
                break;
            case 1:
                initPos.x++;
                break;
            case 2:
                initPos.y++;
                break;
            case 3:
                initPos.x--;
                break;
            }
            //std::cout << initPos.x << "; " << initPos.y << '\n';

            if (ProperPosition(initPos))
                walls.push_back(new Wall(&wallText, sf::Vector2f{ initPos.x * GameConstants::CELL_SIZE - GameConstants::BORDER_SIZE,initPos.y * GameConstants::CELL_SIZE - GameConstants::BORDER_SIZE }, wallType));
            else
                break;
        }
    }
}


void Initialize(int score) 
{
    snake.push_back(new SnakeHead(&spriteText, sf::Vector2f{ GameConstants::WINDOW_SIZE / 2.f, GameConstants::WINDOW_SIZE / 2.f }));

    for (int i = 0; i < score; i++) 
    {
        snake.push_back(new SnakeBody(&spriteText, sf::Vector2f{ GameConstants::WINDOW_SIZE / 2.f, (GameConstants::WINDOW_SIZE / 2.f) - i*GameConstants::SPRITE_SIZE }));
    }

    GenerateWalls();

    for (int i = 0; i < NUM_OF_FOOD; i++)
    {
        food.push_back(SpawnFood());
    }

    canGoThroughWalls = false;
    canGoThroughSnake = false;
    greenCountdown = 0.f;
    redCountdown = 0.f;
    ui.startGreenCountdown(0.f);
    ui.startRedCountdown(0.f);
}

void DeleteALLGameObjects() 
{
    for (int i = 0; i < snake.size(); i++)
    {
        delete snake[i];
    }
    snake.clear();

    for (int i = 0; i < walls.size(); i++)
    {
        delete walls[i];
    }
    walls.clear();

    for (int i = 0; i < NUM_OF_FOOD; i++)
    {
        delete food[i];
    }
    food.clear();
}


void CheckAllCollisions() 
{
    if (snake[0]->getPosition().x<0 || snake[0]->getPosition().x > GameConstants::WINDOW_SIZE || snake[0]->getPosition().y<0 || snake[0]->getPosition().y > GameConstants::WINDOW_SIZE) 
    {
        if(state!=GameStates::gameover)
            crashSFX.play();

        state = GameStates::gameover;
        snake[0]->isDead = true;
    }

    if (!canGoThroughSnake) {
        for (int i = 2; i < snake.size(); i++)
        {
            if (DetectCollision(snake[0], snake[i]) != CollisionSide::NONE)
            {
                if (state != GameStates::gameover)
                    crashSFX.play();

                state = GameStates::gameover;
                snake[0]->isDead = true;
                break;
            }
        }
    }

    if (!canGoThroughWalls) {
        for (int i = 0; i < walls.size(); i++)
        {
            if (DetectCollision(snake[0], walls[i]) != CollisionSide::NONE)
            {
                if (state != GameStates::gameover)
                    crashSFX.play();

                state = GameStates::gameover;
                snake[0]->isDead = true;
                break;
            }
        }
    }

    for (int i = 0; i < NUM_OF_FOOD; i++)
    {
        if (DetectCollision(snake[0], food[i]) != CollisionSide::NONE)
        {
            chompSFX.play();
            if (dynamic_cast<PowerUp*>(food[i])) 
            {
                PowerUp* p = dynamic_cast<PowerUp*>(food[i]);

                if (p->getPowerUpType() == 1)
                {
                    canGoThroughWalls = true;
                    greenCountdown = POWER_UP_DURATION;
                    ui.startGreenCountdown(POWER_UP_DURATION);
                }
                else 
                {
                    canGoThroughSnake = true;
                    redCountdown = POWER_UP_DURATION;
                    ui.startRedCountdown(POWER_UP_DURATION);
                }

                delete food[i];
                food.erase(food.begin() + i);
            }
            else 
            {
                delete food[i];
                food.erase(food.begin() + i);
                score += 3;
                snake[0]->updateSpeed *= SPEED_UP_MULTIPLIER;
            }
            //std::cout << snake[0]->updateSpeed << '\n';
            break;
        }
    }
}


void Update(float deltaTime)
{
    redCountdown -= deltaTime;
    greenCountdown -= deltaTime;
    musicTimer -= deltaTime;

    if (musicTimer < 0.f)
    {
        music.stop();
        musicTimer = MUSIC_LENGTH;
        music.play();
    }

    if (redCountdown < 0.f)
        canGoThroughSnake = false;

    if (greenCountdown < 0.f)
        canGoThroughWalls = false;

    int addedPart{0};
    if (score > snake.size())
    {
        snake.push_back(new SnakeBody(&spriteText, snake[snake.size() - 1]->getPosition()));
        snake[snake.size() - 1]->setRotation(snake[snake.size() - 2]->getRotation());
        addedPart = 1;
    }

    for (int i = 0; i < snake.size()-addedPart; i++)
    {
        snake[i]->Update(deltaTime);
    }

    for (int i = 0; i < NUM_OF_FOOD; i++)
    {
        food[i]->Update(deltaTime);
    }

    if (snake[0]->updatedThisFrame) 
    {
        tickSFX.play();

        for (int i = snake.size()-1; i >0; i--)
        {
            snake[i]->setPosition(snake[i-1]->getPosition());
            snake[i]->setRotation(snake[i - 1]->getRotation());
            //std::cout << i << '\n';
        }

        snake[0]->updatedThisFrame = false;
    }

    CheckAllCollisions();

    if (food.size() < NUM_OF_FOOD)
        food.push_back(SpawnFood());

    ui.Update(score, state, deltaTime);
}


void Render(sf::RenderWindow* window) 
{
    window->draw(background);

    for (int i = 0; i < walls.size(); i++)
    {
        walls[i]->Render(window);
    }

    for (int i = 0; i < NUM_OF_FOOD; i++)
    {
        food[i]->Render(window);
    }

    for (int i = 1; i < snake.size(); i++)
    {
        snake[i]->Render(window);
    }
    snake[0]->Render(window);

    ui.Render(window);
}


void GetInput() 
{
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Space))
    {
        if (!spacePressed)
        {
            if(state == GameStates::paused || state == GameStates::start)
                state = GameStates::playing;
            else if(state==GameStates::playing)
                state = GameStates::paused;
            else if (state == GameStates::gameover)
            {
                state = GameStates::start;
                DeleteALLGameObjects();
                score = 5;
                Initialize(score);
            }

            spacePressed = true;
        }
    }
    else
        spacePressed = false;
}


int main(int argc, char* argv[])
{
    sf::Vector2u windowSize(GameConstants::WINDOW_SIZE, GameConstants::WINDOW_SIZE);
    sf::VideoMode videoMode(windowSize);
    sf::RenderWindow window(videoMode, "Snake");
    window.setVerticalSyncEnabled(true);
    sf::Clock timer;

    musicTimer = MUSIC_LENGTH;
    music.play();
    Initialize(score);

    while (window.isOpen())
    {
        // Process events
        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
                window.close();
        }

        GetInput();

        if (state == GameStates::playing)
            Update(timer.restart().asSeconds());
        else
        {
            timer.restart();
            Update(0.f);
        }

        // Clear & Draw
        window.clear();

        Render(&window);

        window.display();
    }
}