#pragma once
#include <SFML/Graphics.hpp>

class Snowman {
public:
    Snowman();

    void setPosition(sf::Vector2f pos) { mShape.setPosition(pos); }
    void update(float dt);
    void render(sf::RenderWindow& window) const;

    sf::FloatRect getBounds() const { return mShape.getGlobalBounds(); }

private:
    sf::RectangleShape mShape;
};
