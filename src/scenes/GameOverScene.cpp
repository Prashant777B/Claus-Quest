#include "GameOverScene.hpp"
#include <iostream>

GameOverScene::GameOverScene(Game& game)
: Scene(game) {
    if (!mFont.loadFromFile("assets/arial.ttf")) {
        std::cerr << "Failed to load font assets/arial.ttf\n";
    }

    mTitle.setFont(mFont);
    mTitle.setString("Game Over");
    mTitle.setCharacterSize(64);
    mTitle.setFillColor(sf::Color::Red);
    mTitle.setPosition(160.f, 160.f);

    mHint.setFont(mFont);
    mHint.setCharacterSize(28);
    mHint.setFillColor(sf::Color::White);
    mHint.setPosition(160.f, 260.f);
    mHint.setString("Press Enter to retry, or Esc for Main Menu.");
}

void GameOverScene::handleEvent(const sf::Event& evt) {
    if (evt.type == sf::Event::KeyPressed) {
        if (evt.key.code == sf::Keyboard::Enter ||
            evt.key.code == sf::Keyboard::Space) {
            mGame.changeScene(SceneID::Game);
        } else if (evt.key.code == sf::Keyboard::Escape) {
            mGame.changeScene(SceneID::MainMenu);
        }
    }
}

void GameOverScene::update(sf::Time) {}

void GameOverScene::render(sf::RenderWindow& window) {
    window.draw(mTitle);
    window.draw(mHint);
}
