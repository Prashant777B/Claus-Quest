#include "PauseScene.hpp"
#include <iostream>

PauseScene::PauseScene(Game& game)
: Scene(game) {
    if (!mFont.loadFromFile("assets/arial.ttf")) {
        std::cerr << "Failed to load font assets/arial.ttf\n";
    }

    mTitle.setFont(mFont);
    mTitle.setString("Paused");
    mTitle.setCharacterSize(48);
    mTitle.setFillColor(sf::Color::White);
    mTitle.setPosition(400.f, 150.f);

    const char* labels[] = { "Resume", "Main Menu" };
    float y = 260.f;
    for (auto lbl : labels) {
        sf::Text t;
        t.setFont(mFont);
        t.setString(lbl);
        t.setCharacterSize(32);
        t.setPosition(420.f, y);
        mItems.push_back(t);
        y += 50.f;
    }
}

void PauseScene::handleEvent(const sf::Event& evt) {
    if (evt.type == sf::Event::KeyPressed) {
        if (evt.key.code == sf::Keyboard::Down) {
            mSelected = (mSelected + 1) % mItems.size();
        } else if (evt.key.code == sf::Keyboard::Up) {
            if (mSelected == 0) mSelected = mItems.size() - 1;
            else --mSelected;
        } else if (evt.key.code == sf::Keyboard::Enter ||
                   evt.key.code == sf::Keyboard::Space) {

            if (mSelected == 0) {
                // resume
                mGame.popScene();
            } else if (mSelected == 1) {
                // back to main menu
                mGame.changeScene(SceneID::MainMenu);
            }
        } else if (evt.key.code == sf::Keyboard::Escape) {
            mGame.popScene();
        }
    }
}

void PauseScene::update(sf::Time) {}

void PauseScene::render(sf::RenderWindow& window) {
    // underlying game scene is rendered by Game::render before this
    sf::RectangleShape overlay(sf::Vector2f(window.getSize()));
    overlay.setFillColor(sf::Color(0, 0, 0, 150));
    window.draw(overlay);

    window.draw(mTitle);
    for (std::size_t i = 0; i < mItems.size(); ++i) {
        mItems[i].setFillColor(i == mSelected ? sf::Color::Yellow : sf::Color::White);
        window.draw(mItems[i]);
    }
}
