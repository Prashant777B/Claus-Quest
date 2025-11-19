#pragma once
#include <SFML/Graphics.hpp>
#include <memory>
#include <vector>
#include <string>

class Scene;

enum class SceneID {
    None,
    MainMenu,
    Game,
    Pause,
    Options,
    LevelComplete,
    GameOver
};

class Game {
public:
    Game(unsigned int width, unsigned int height, const std::string& title);

    void run();
    void quit() { mRunning = false; }

    void changeScene(SceneID id);
    void pushScene(SceneID id);
    void popScene();
    void clearScenes();

    sf::RenderWindow& getWindow() { return mWindow; }

private:
    std::unique_ptr<Scene> createScene(SceneID id);

    void processEvents();
    void update(sf::Time dt);
    void render();

private:
    sf::RenderWindow mWindow;
    bool mRunning;

    std::vector<std::unique_ptr<Scene>> mScenes;
};

// Base Scene class
class Scene {
public:
    explicit Scene(Game& game) : mGame(game) {}
    virtual ~Scene() = default;

    virtual void handleEvent(const sf::Event& evt) = 0;
    virtual void update(sf::Time dt) = 0;
    virtual void render(sf::RenderWindow& window) = 0;

protected:
    Game& mGame;
};
