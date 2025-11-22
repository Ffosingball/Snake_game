//Make sure you import this version for Coursework 1
#include "GameHelpers.h"

CollisionSide DetectCollision(sf::Sprite* circle, sf::Sprite* rect)
{
    int ballRadius = circle->getGlobalBounds().size.x / 2.f - 2;
    float rectX = rect->getGlobalBounds().size.x / 2.f;
    float rectY = rect->getGlobalBounds().size.y / 2.f;

    //Collapse to a single quartile
    sf::Vector2f distance;
    distance.x = abs(circle->getPosition().x - rect->getPosition().x);
    distance.y = abs(circle->getPosition().y - rect->getPosition().y);

    //Check if we are way too far away
    if (distance.x > (rectX + ballRadius))
        return CollisionSide::NONE;
    if (distance.y > (rectY + ballRadius))
        return CollisionSide::NONE;

    //Check the simple side cases
    if (distance.x <= (rectX))
        return CollisionSide::TOP_OR_BOTTOM;
    if (distance.y <= (rectY))
        return CollisionSide::LEFT_OR_RIGHT;

    //Check, the fiddly corner case
    float cornerDistance = std::pow(distance.x - rectX, 2) +
        std::pow(distance.y - rectY , 2);

    if (cornerDistance <= std::pow(ballRadius, 2))
        return CollisionSide::CORNER;
    else
        return CollisionSide::NONE;
}

void CentreText(sf::Text* text, sf::Vector2f position)
{
    //Centre Text
    sf::Vector2f centre = text->getGlobalBounds().size / 2.f;
    sf::Vector2f localBounds = centre + text->getLocalBounds().position;
    text->setOrigin(localBounds);
    text->setPosition(position);
}

