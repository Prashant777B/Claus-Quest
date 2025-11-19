#include "OptionsScene.hpp"
#include <iostream>

OptionsScene::OptionsScene(Game& game)
: Scene(game) {
    if (!mFont.loadFromFile("assets/arial.ttf")) {
        std::cerr << "Failed to load font assets/arial.ttf\n";
    }

    mTitle.setFont(mFont);
    mTitle.setString("Options");
    mTitle.setCharacterSize(48);
    mTitle.setFillColor(sf::Color::White);
    mTitle.setPosition(100.f, 80.f);

    mBody.setFont(mFont);
    mBody.setCharacterSize(24);
    mBody.setPosition(100.f, 160.f);
    mBody.setString(
        "Controls:\n"
        "  Move: A/D or Arrow Keys\n"
        "  Jump: Space / W / Up\n"
        "  Pause: Esc\n\n"
        "This demo build uses fixed controls.\n"
        "You can extend it to support remapping and saving settings."
    );

    mHint.setFont(mFont);
    mHint.setCharacterSize(20);
    mHint.setFillColor(sf::Color::Yellow);
    mHint.setPosition(100.f, 420.f);
    mHint.setString("Press Esc or Enter to go back.");
}

void OptionsScene::handleEvent(const sf::Event& evt) {
    if (evt.type == sf::Event::KeyPressed) {
        if (evt.key.code == sf::Keyboard::Escape ||
            evt.key.code == sf::Keyboard::Enter ||
            evt.key.code == sf::Keyboard::Space) {
            mGame.popScene();
        }
    }
}

void OptionsScene::update(sf::Time) {}

void OptionsScene::render(sf::RenderWindow& window) {
    window.draw(mTitle);
    window.draw(mBody);
    window.draw(mHint);
}
