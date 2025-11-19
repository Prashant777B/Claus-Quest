#include "GameWorld.hpp"
#include <fstream>
#include <iostream>

GameWorld::GameWorld() {
    mPlayer.setTileMap(&mMap);
}

bool GameWorld::loadLevel(const std::string& filename) {
    if (!mMap.loadFromFile(filename)) {
        std::cout << "Failed to load tilemap!\n";
        return false;
    }

    // Reset
    mEnemies.clear();
    mSnowmen.clear();
    mLevelComplete = false;

    // Reset player to start tile
    mPlayer.resetToStart(mMap);

    // Read level file for entity markers
    std::ifstream in(filename);
    if (!in) return false;

    std::string line;
    int y = 0;
    const float tileSize = 32.f;

    while (std::getline(in, line)) {
        if (!line.empty() && line.back() == '\r')
            line.pop_back();

        for (int x = 0; x < (int)line.size(); ++x) {
            char c = line[x];

            sf::Vector2f pos(x * tileSize + 16.f, y * tileSize + 16.f);

            if (c == 'E') {
                Enemy e;
                e.setTileMap(&mMap);
                e.setPosition(pos);
                mEnemies.push_back(e);
            }
            else if (c == 'S') {
                Snowman s;
                s.setPosition(pos);
                mSnowmen.push_back(s);
            }
        }
        ++y;
    }

    // Place the reindeer (goal)
    mReindeer.setPosition(mMap.getReindeerPos() + sf::Vector2f(16.f, 16.f));

    return true;
}

void GameWorld::handleInput() {
    mPlayer.handleInput();
}
void GameWorld::update(float dt) {
    // Player physics + animation
    mPlayer.update(dt);

    // Update enemies
    for (auto& e : mEnemies)
        e.update(dt);

    for (auto& s : mSnowmen)
        s.update(dt);

    // Collision processing
    auto pb = mPlayer.getBounds();

    // Enemy collisions
    for (auto it = mEnemies.begin(); it != mEnemies.end();) {
        if (pb.intersects(it->getBounds())) {

            // If player is falling → kill enemy
            if (mPlayer.getVelocity().y > 0) {
                mPlayer.bounce();
                it = mEnemies.erase(it);
                continue;
            }
            else {
                mPlayer.loseLife();
                mPlayer.resetToStart(mMap);
                break;
            }
        }
        else {
            ++it;
        }
    }

    // Snowman collision (just kills player)
    for (auto& s : mSnowmen) {
        if (pb.intersects(s.getBounds())) {
            mPlayer.loseLife();
            mPlayer.resetToStart(mMap);
            break;
        }
    }

    // Check goal
    if (pb.intersects(mReindeer.getBounds())) {
        mLevelComplete = true;
    }
}

void GameWorld::render(sf::RenderWindow& window) const {
    window.draw(mMap);
    mPlayer.render(window);

    for (auto& e : mEnemies)
        e.render(window);

    for (auto& s : mSnowmen)
        s.render(window);

    mReindeer.render(window);
}
