#include "Reindeer.hpp"

Reindeer::Reindeer() {
    mShape.setSize({ 32.f, 32.f });
    mShape.setFillColor(sf::Color::Yellow);
    mShape.setOrigin(16.f, 16.f);
}

void Reindeer::render(sf::RenderWindow& window) const {
    window.draw(mShape);
}
