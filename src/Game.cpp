#include "Game.hpp"
#include "scenes/MainMenuScene.hpp"
#include "scenes/GameScene.hpp"
#include "scenes/PauseScene.hpp"
#include "scenes/OptionsScene.hpp"
#include "scenes/LevelCompleteScene.hpp"
#include "scenes/GameOverScene.hpp"
#include <iostream>

Game::Game(unsigned int width, unsigned int height, const std::string& title)
: mWindow(sf::VideoMode(width, height), title)
, mRunning(true)
{
    mWindow.setVerticalSyncEnabled(true);
    changeScene(SceneID::MainMenu);
}

void Game::run() {
    sf::Clock clock;
    const sf::Time timePerFrame = sf::seconds(1.f/60.f);
    sf::Time accumulator = sf::Time::Zero;

    while (mWindow.isOpen() && mRunning) {
        sf::Time dt = clock.restart();
        accumulator += dt;

        while (accumulator >= timePerFrame) {
            accumulator -= timePerFrame;
            processEvents();
            update(timePerFrame);
        }

        render();
    }
}

void Game::processEvents() {
    sf::Event evt;
    while (mWindow.pollEvent(evt)) {
        if (evt.type == sf::Event::Closed) {
            mWindow.close();
            mRunning = false;
        }
        if (!mScenes.empty()) {
            mScenes.back()->handleEvent(evt);
        }
    }
}

void Game::update(sf::Time dt) {
    if (!mScenes.empty()) {
        mScenes.back()->update(dt);
    }
}

void Game::render() {
    mWindow.clear(sf::Color(10, 10, 25));
    // draw all scenes in order so pause menu overlays game, etc.
    for (auto& s : mScenes) {
        s->render(mWindow);
    }
    mWindow.display();
}

void Game::changeScene(SceneID id) {
    clearScenes();
    pushScene(id);
}

void Game::pushScene(SceneID id) {
    auto scene = createScene(id);
    if (scene) {
        mScenes.push_back(std::move(scene));
    }
}

void Game::popScene() {
    if (!mScenes.empty()) {
        mScenes.pop_back();
    }
    if (mScenes.empty()) {
        // if stack becomes empty, go back to main menu
        pushScene(SceneID::MainMenu);
    }
}

void Game::clearScenes() {
    mScenes.clear();
}

std::unique_ptr<Scene> Game::createScene(SceneID id) {
    switch (id) {
        case SceneID::MainMenu:       return std::make_unique<MainMenuScene>(*this);
        case SceneID::Game:           return std::make_unique<GameScene>(*this);
        case SceneID::Pause:          return std::make_unique<PauseScene>(*this);
        case SceneID::Options:        return std::make_unique<OptionsScene>(*this);
        case SceneID::LevelComplete:  return std::make_unique<LevelCompleteScene>(*this);
        case SceneID::GameOver:       return std::make_unique<GameOverScene>(*this);
        default: break;
    }
    return nullptr;
}
