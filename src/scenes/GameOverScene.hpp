#pragma once
#include "../Game.hpp"
#include <SFML/Graphics.hpp>

class GameOverScene : public Scene {
public:
    explicit GameOverScene(Game& game);

    void handleEvent(const sf::Event& evt) override;
    void update(sf::Time dt) override;
    void render(sf::RenderWindow& window) override;

private:
    sf::Font mFont;
    sf::Text mTitle;
    sf::Text mHint;
};
