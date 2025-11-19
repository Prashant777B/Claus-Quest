#pragma once
#include "../Game.hpp"
#include <SFML/Graphics.hpp>
#include <vector>

class PauseScene : public Scene {
public:
    explicit PauseScene(Game& game);

    void handleEvent(const sf::Event& evt) override;
    void update(sf::Time dt) override;
    void render(sf::RenderWindow& window) override;

private:
    sf::Font mFont;
    sf::Text mTitle;
    std::vector<sf::Text> mItems;
    std::size_t mSelected = 0;
};
