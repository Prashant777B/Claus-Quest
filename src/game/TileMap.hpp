#pragma once
#include <SFML/Graphics.hpp>
#include <string>
#include <vector>

class TileMap : public sf::Drawable {
public:
    bool loadFromFile(const std::string& filename);

    void moveAndCollide(sf::RectangleShape& shape,
                        sf::Vector2f& velocity,
                        float dt,
                        bool& onGround) const;

    sf::Vector2f getPlayerStart() const { return mPlayerStart; }
    sf::Vector2f getReindeerPos() const { return mReindeerPos; }

private:
    virtual void draw(sf::RenderTarget& target, sf::RenderStates states) const override;

    char getTile(int tx, int ty) const;
    bool isSolid(int tx, int ty) const;

private:
    std::vector<std::string> mData;
    int mWidth = 0;
    int mHeight = 0;
    float mTileSize = 32.f;

    sf::Vector2f mPlayerStart{64.f, 64.f};
    sf::Vector2f mReindeerPos{0.f, 0.f};
};
