#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include "TileMap.hpp"
#include "Player.hpp"
#include "Enemy.hpp"
#include "Snowman.hpp"
#include "Reindeer.hpp"

class GameWorld {
public:
    GameWorld();

    bool loadLevel(const std::string& filename);

    void handleInput();
    void update(float dt);
    void render(sf::RenderWindow& window) const;

    bool isPlayerDead() const { return mPlayer.getLives() <= 0; }
    bool isLevelComplete() const { return mLevelComplete; }

private:
    TileMap              mMap;
    Player               mPlayer;
    std::vector<Enemy>   mEnemies;
    std::vector<Snowman> mSnowmen;
    Reindeer             mReindeer;

    bool                 mLevelComplete = false;
};
