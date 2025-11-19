#pragma once
#include "../Game.hpp"
#include "../game/GameWorld.hpp"

class GameScene : public Scene {
public:
    explicit GameScene(Game& game);

    void handleEvent(const sf::Event& evt) override;
    void update(sf::Time dt) override;
    void render(sf::RenderWindow& window) override;

private:
    GameWorld mWorld;
};