#include "LevelCompleteScene.hpp"
#include <iostream>

LevelCompleteScene::LevelCompleteScene(Game& game)
: Scene(game) {
    if (!mFont.loadFromFile("assets/arial.ttf")) {
        std::cerr << "Failed to load font assets/arial.ttf\n";
    }

    mTitle.setFont(mFont);
    mTitle.setString("Level Complete!");
    mTitle.setCharacterSize(64);
    mTitle.setFillColor(sf::Color::Green);
    mTitle.setPosition(140.f, 160.f);

    mHint.setFont(mFont);
    mHint.setCharacterSize(28);
    mHint.setFillColor(sf::Color::White);
    mHint.setPosition(140.f, 260.f);
    mHint.setString("Press Enter to play again, or Esc for Main Menu.");
}

void LevelCompleteScene::handleEvent(const sf::Event& evt) {
    if (evt.type == sf::Event::KeyPressed) {
        if (evt.key.code == sf::Keyboard::Enter ||
            evt.key.code == sf::Keyboard::Space) {
            mGame.changeScene(SceneID::Game);
        } else if (evt.key.code == sf::Keyboard::Escape) {
            mGame.changeScene(SceneID::MainMenu);
        }
    }
}

void LevelCompleteScene::update(sf::Time) {}

void LevelCompleteScene::render(sf::RenderWindow& window) {
    window.draw(mTitle);
    window.draw(mHint);
}
