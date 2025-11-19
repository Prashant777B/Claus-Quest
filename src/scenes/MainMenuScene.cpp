#include "MainMenuScene.hpp"
#include <iostream>

MainMenuScene::MainMenuScene(Game& game)
: Scene(game) {
    if (!mFont.loadFromFile("assets/arial.ttf")) {
        std::cerr << "Failed to load font assets/arial.ttf\n";
    }

    mTitle.setFont(mFont);
    mTitle.setString("Claus Quest");
    mTitle.setCharacterSize(64);
    mTitle.setFillColor(sf::Color::White);
    mTitle.setPosition(100.f, 80.f);

    const std::vector<std::string> labels = { "Start Game", "Options", "Quit" };
    float y = 240.f;
    for (const auto& lbl : labels) {
        sf::Text t;
        t.setFont(mFont);
        t.setString(lbl);
        t.setCharacterSize(36);
        t.setPosition(120.f, y);
        mItems.push_back(t);
        y += 60.f;
    }
}

void MainMenuScene::handleEvent(const sf::Event& evt) {
    if (evt.type == sf::Event::KeyPressed) {
        if (evt.key.code == sf::Keyboard::Down) {
            mSelected = (mSelected + 1) % mItems.size();
        } else if (evt.key.code == sf::Keyboard::Up) {
            if (mSelected == 0) mSelected = mItems.size() - 1;
            else --mSelected;
        } else if (evt.key.code == sf::Keyboard::Enter ||
                   evt.key.code == sf::Keyboard::Space) {

            if (mSelected == 0) {
                mGame.changeScene(SceneID::Game);
            } else if (mSelected == 1) {
                mGame.pushScene(SceneID::Options);
            } else if (mSelected == 2) {
                mGame.quit();
            }
        }
    }
}

void MainMenuScene::update(sf::Time) {}

void MainMenuScene::render(sf::RenderWindow& window) {
    window.draw(mTitle);
    for (std::size_t i = 0; i < mItems.size(); ++i) {
        mItems[i].setFillColor(i == mSelected ? sf::Color::Yellow : sf::Color::White);
        window.draw(mItems[i]);
    }
}
