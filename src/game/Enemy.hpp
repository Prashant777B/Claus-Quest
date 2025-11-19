#pragma once
#include <SFML/Graphics.hpp>
#include "TileMap.hpp"

class Enemy {
public:
    Enemy();

    void setTileMap(const TileMap* map) { mMap = map; }
    void setPosition(sf::Vector2f pos)  { mShape.setPosition(pos); }

    void update(float dt);
    void render(sf::RenderWindow& window) const;

    sf::FloatRect getBounds() const { return mShape.getGlobalBounds(); }

private:
    sf::RectangleShape mShape;
    sf::Vector2f       mVelocity;
    const TileMap*     mMap = nullptr;
    int                mDirection = -1;
    float              mSpeed = 110.f;
};

