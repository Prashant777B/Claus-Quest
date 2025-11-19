#include "Enemy.hpp"

Enemy::Enemy() {
    mShape.setSize({ 28.f, 28.f });
    mShape.setFillColor(sf::Color::Green);
    mShape.setOrigin(14.f, 14.f);
}

void Enemy::update(float dt) {
    if (!mMap) return;

    mVelocity.x = mSpeed * mDirection;
    bool onGround = false;
    mMap->moveAndCollide(mShape, mVelocity, dt, onGround);

    if (mVelocity.x == 0.f) {
        mDirection *= -1;
    }
}

void Enemy::render(sf::RenderWindow& window) const {
    window.draw(mShape);
}
