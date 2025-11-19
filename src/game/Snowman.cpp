#include "Snowman.hpp"

Snowman::Snowman() {
    mShape.setSize({ 28.f, 28.f });
    mShape.setFillColor(sf::Color::Cyan);
    mShape.setOrigin(14.f, 14.f);
}

void Snowman::update(float) {
    // Stationary hazard
}

void Snowman::render(sf::RenderWindow& window) const {
    window.draw(mShape);
}
