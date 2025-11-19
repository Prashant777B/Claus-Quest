#include "Player.hpp"
#include <SFML/Window/Keyboard.hpp>
#include <cmath>
#include <iostream>

// These IntRects are taken from your santa.png (red Santa, top rows)
// Format: {left, top, width, height}

// 4 idle frames (top row)
static const sf::IntRect IDLE_FRAMES[] = {
    {  2,  4, 37, 48},
    { 41,  3, 37, 49},
    { 80,  3, 37, 49},
    {119,  3, 37, 49},
};

// 7 running frames (third row of red Santa)
static const sf::IntRect RUN_FRAMES[] = {
    {  2, 124, 31, 36},
    { 35, 120, 33, 40},
    { 70, 116, 35, 44},
    {107, 116, 39, 44},
    {148, 118, 38, 42},
    {188, 124, 38, 36},
    {228, 120, 36, 40}
};

// 1 jump frame (you can tweak if you like – currently use first run frame)
static const sf::IntRect JUMP_FRAME = RUN_FRAMES[3];
static const sf::IntRect FALL_FRAME = RUN_FRAMES[6];

Player::Player() {
    // physics hitbox – small rectangle used for collisions
    mHitbox.setSize({ 26.f, 32.f });
    mHitbox.setOrigin(13.f, 16.f);
    mHitbox.setFillColor(sf::Color::Transparent); // make visible for debug if you want
    mHitbox.setPosition(64.f, 64.f);

    if (!mTexture.loadFromFile("assets/santa.png")) {
        std::cerr << "Failed to load assets/santa.png\n";
    }

    mSprite.setTexture(mTexture);
    mFrameRect = IDLE_FRAMES[0];
    mSprite.setTextureRect(mFrameRect);

    // scale Santa up a bit
    mSprite.setScale(1.7f, 1.7f);
    mSprite.setOrigin(
        mFrameRect.width / 2.f,
        mFrameRect.height / 2.f
    );

    syncSpriteToHitbox();
}

void Player::resetToStart(const TileMap& map) {
    mVelocity = { 0.f, 0.f };
    mOnGround = false;
    mState = AnimState::Idle;

    sf::Vector2f start = map.getPlayerStart() + sf::Vector2f(16.f, 16.f);
    mHitbox.setPosition(start);
    syncSpriteToHitbox();
}

void Player::handleInput() {
    float vx = 0.f;

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::A) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::Left)) {
        vx -= mSpeed;
    }

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::D) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::Right)) {
        vx += mSpeed;
    }

    mVelocity.x = vx;

    // Jump (only allowed when on ground)
    bool jumpPressed =
        sf::Keyboard::isKeyPressed(sf::Keyboard::Space) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::W) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::Up);

    if (jumpPressed && mOnGround) {
        mVelocity.y = mJumpSpeed;
        mOnGround = false;
    }
}

void Player::update(float dt) {
    if (!mMap) return;

    // Gravity
    mVelocity.y += mGravity * dt;
    if (mVelocity.y > 1800.f) mVelocity.y = 1800.f;

    // Move and collide against tilemap
    // (TileMap::moveAndCollide should update mOnGround)
    mMap->moveAndCollide(mHitbox, mVelocity, dt, mOnGround);

    // Decide animation state
    if (mVelocity.y < -50.f && !mOnGround) {
        mState = AnimState::Jump;
    }
    else if (mVelocity.y > 50.f && !mOnGround) {
        mState = AnimState::Fall;
    }
    else if (std::abs(mVelocity.x) > 5.f) {
        mState = AnimState::Run;
    }
    else {
        mState = AnimState::Idle;
    }

    syncSpriteToHitbox();
    updateAnimation(dt);
}

void Player::render(sf::RenderWindow& window) const {
    // window.draw(mHitbox); // debug
    window.draw(mSprite);
}

void Player::loseLife() {
    mLives--;
    // you could change mState = AnimState::Dead here and play a special pose
}

void Player::updateAnimation(float dt) {
    // Flip sprite based on direction
    if (mVelocity.x > 5.f) {
        mSprite.setScale(1.7f, 1.7f);
    }
    else if (mVelocity.x < -5.f) {
        mSprite.setScale(-1.7f, 1.7f);
    }

    mAnimTimer += dt;

    auto setFrame = [&](const sf::IntRect& rect) {
        mFrameRect = rect;
        mSprite.setTextureRect(mFrameRect);
    };

    switch (mState) {
    case AnimState::Idle: {
        if (mAnimTimer >= mAnimSpeed) {
            mAnimTimer = 0.f;
            mCurrentFrame = (mCurrentFrame + 1) % 4;
            setFrame(IDLE_FRAMES[mCurrentFrame]);
        }
        break;
    }
    case AnimState::Run: {
        if (mAnimTimer >= mAnimSpeed * 0.8f) {
            mAnimTimer = 0.f;
            mCurrentFrame = (mCurrentFrame + 1) % 7;
            setFrame(RUN_FRAMES[mCurrentFrame]);
        }
        break;
    }
    case AnimState::Jump: {
        setFrame(JUMP_FRAME);
        break;
    }
    case AnimState::Fall: {
        setFrame(FALL_FRAME);
        break;
    }
    case AnimState::Dead: {
        // TODO: pick a lying-down frame from lower rows if you want
        setFrame(FALL_FRAME);
        break;
    }
    }
}

void Player::syncSpriteToHitbox() {
    mSprite.setPosition(mHitbox.getPosition());
}
