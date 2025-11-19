#pragma once
#include "../Game.hpp"
#include <SFML/Graphics.hpp>

class LevelCompleteScene : public Scene {
public:
    explicit LevelCompleteScene(Game& game);

    void handleEvent(const sf::Event& evt) override;
    void update(sf::Time dt) override;
    void render(sf::RenderWindow& window) override;

private:
    sf::Font mFont;
    sf::Text mTitle;
    sf::Text mHint;
};
