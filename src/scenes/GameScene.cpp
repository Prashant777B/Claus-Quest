#include "GameScene.hpp"
#include <SFML/Window/Keyboard.hpp>
#include <iostream>

GameScene::GameScene(Game& game)
    : Scene(game) {
    if (!mWorld.loadLevel("assets/level1.txt")) {
        std::cerr << "Failed to load assets/level1.txt\n";
    }
}

void GameScene::handleEvent(const sf::Event& evt) {
    if (evt.type == sf::Event::KeyPressed &&
        evt.key.code == sf::Keyboard::Escape) {
        mGame.pushScene(SceneID::Pause);
    }
}

void GameScene::update(sf::Time dt) {
    mWorld.handleInput();              // checks keyboard state
    mWorld.update(dt.asSeconds());     // moves Santa + enemies

    if (mWorld.isLevelComplete()) {
        mGame.changeScene(SceneID::LevelComplete);
    }
    else if (mWorld.isPlayerDead()) {
        mGame.changeScene(SceneID::GameOver);
    }
}

void GameScene::render(sf::RenderWindow& window) {
    mWorld.render(window);
}
