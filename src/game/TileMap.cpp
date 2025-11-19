#include "TileMap.hpp"
#include <fstream>
#include <iostream>

bool TileMap::loadFromFile(const std::string& filename) {
    std::ifstream in(filename);
    if (!in) {
        std::cerr << "Failed to open level file: " << filename << "\n";
        return false;
    }
    mData.clear();
    std::string line;
    while (std::getline(in, line)) {
        if (!line.empty() && line.back() == '\r')
            line.pop_back();
        mData.push_back(line);
    }
    if (mData.empty())
        return false;

    mHeight = static_cast<int>(mData.size());
    mWidth  = static_cast<int>(mData[0].size());

    for (int y = 0; y < mHeight; ++y) {
        for (int x = 0; x < mWidth; ++x) {
            char c = mData[y][x];
            if (c == 'P') {
                mPlayerStart = { x * mTileSize, y * mTileSize };
            } else if (c == 'R') {
                mReindeerPos = { x * mTileSize, y * mTileSize };
            }
        }
    }

    return true;
}

char TileMap::getTile(int tx, int ty) const {
    if (ty < 0 || ty >= mHeight || tx < 0 || tx >= mWidth)
        return ' ';
    return mData[ty][tx];
}

bool TileMap::isSolid(int tx, int ty) const {
    char c = getTile(tx, ty);
    return (c == '#' || c == 'X');
}

void TileMap::moveAndCollide(sf::RectangleShape& shape,
                             sf::Vector2f& velocity,
                             float dt,
                             bool& onGround) const
{
    sf::Vector2f pos = shape.getPosition();
    onGround = false;

    // Horizontal
    pos.x += velocity.x * dt;
    sf::FloatRect bounds = shape.getGlobalBounds();
    bounds.left = pos.x;
    int leftTile   = static_cast<int>(bounds.left / mTileSize);
    int rightTile  = static_cast<int>((bounds.left + bounds.width) / mTileSize);
    int topTile    = static_cast<int>(bounds.top / mTileSize);
    int bottomTile = static_cast<int>((bounds.top + bounds.height - 1) / mTileSize);

    if (velocity.x > 0) {
        for (int ty = topTile; ty <= bottomTile; ++ty) {
            if (isSolid(rightTile, ty)) {
                pos.x = rightTile * mTileSize - bounds.width;
                velocity.x = 0.f;
                break;
            }
        }
    } else if (velocity.x < 0) {
        for (int ty = topTile; ty <= bottomTile; ++ty) {
            if (isSolid(leftTile, ty)) {
                pos.x = (leftTile + 1) * mTileSize;
                velocity.x = 0.f;
                break;
            }
        }
    }

    // Vertical
    bounds.left = pos.x;
    pos.y += velocity.y * dt;
    bounds.top = pos.y;
    leftTile   = static_cast<int>(bounds.left / mTileSize);
    rightTile  = static_cast<int>((bounds.left + bounds.width) / mTileSize);
    topTile    = static_cast<int>(bounds.top / mTileSize);
    bottomTile = static_cast<int>((bounds.top + bounds.height) / mTileSize);

    if (velocity.y > 0) {
        for (int tx = leftTile; tx <= rightTile; ++tx) {
            if (isSolid(tx, bottomTile)) {
                pos.y = bottomTile * mTileSize - bounds.height;
                velocity.y = 0.f;
                onGround = true;
                break;
            }
        }
    } else if (velocity.y < 0) {
        for (int tx = leftTile; tx <= rightTile; ++tx) {
            if (isSolid(tx, topTile)) {
                pos.y = (topTile + 1) * mTileSize;
                velocity.y = 0.f;
                break;
            }
        }
    }

    shape.setPosition(pos);
}

void TileMap::draw(sf::RenderTarget& target, sf::RenderStates states) const {
    sf::RectangleShape tile({ mTileSize, mTileSize });

    for (int y = 0; y < mHeight; ++y) {
        for (int x = 0; x < mWidth; ++x) {
            char c = mData[y][x];
            if (c == '#') {
                tile.setFillColor(sf::Color(90, 90, 120));
            } else if (c == 'X') {
                tile.setFillColor(sf::Color(120, 40, 40));
            } else if (c == 'R') {
                tile.setFillColor(sf::Color::Yellow);
            } else {
                continue;
            }
            tile.setPosition(x * mTileSize, y * mTileSize);
            target.draw(tile, states);
        }
    }
}
