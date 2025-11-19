#pragma once
#include <SFML/Graphics.hpp>
#include "TileMap.hpp"

// Mario-style Santa player
class Player {
public:
    Player();

    void setTileMap(const TileMap* map) { mMap = map; }
    void resetToStart(const TileMap& map);

    // keyboard state (A/D/Space) – no events needed
    void handleInput();
    void update(float dt);
    void render(sf::RenderWindow& window) const;

    sf::FloatRect getBounds()    const { return mHitbox.getGlobalBounds(); }
    sf::Vector2f  getVelocity()  const { return mVelocity; }
    void          setVelocity(sf::Vector2f v) { mVelocity = v; }
    void          bounce() { mVelocity.y = -800.f; }   // used when stomping enemies

    int  getLives() const { return mLives; }
    void loseLife();

private:
    // Physics / collision
    sf::RectangleShape mHitbox;
    sf::Vector2f       mVelocity;
    const TileMap* mMap = nullptr;
    bool               mOnGround = false;

    float mSpeed = 320.f;
    float mJumpSpeed = -950.f;
    float mGravity = 2600.f;

    int   mLives = 3;

    // Santa sprite & animation
    sf::Texture mTexture;
    sf::Sprite  mSprite;
    sf::IntRect mFrameRect;
    int         mCurrentFrame = 0;
    float       mAnimTimer = 0.f;
    float       mAnimSpeed = 0.12f;   // seconds per frame

    enum class AnimState {
        Idle,
        Run,
        Jump,
        Fall,
        Dead
    } mState = AnimState::Idle;

    void updateAnimation(float dt);
    void syncSpriteToHitbox();
};
