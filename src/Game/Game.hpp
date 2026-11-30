#pragma once

#include "Level/Level.hpp"
#include "UI/MainMenu.hpp"
#include "UI/PauseMenu.hpp"
#include "UI/CreditScreen.hpp"
#include "UI/LevelSelector.hpp"
#include "UI/VictoryScreen.hpp"
#include <optional>
#include <string>

enum class State { MAIN_MENU, SELECTOR, SLECTOR = SELECTOR, RUNNING, PAUSED, CREDITS, VICTORY };

class Game {
private:
    State gameState{State::MAIN_MENU};
    std::optional<Level> currentLevel;
    std::string currentLevelPath{"data/levels/level01.txt"};
    MainMenu currenMenu;
    PauseMenu pauseMenu;
    CreditScreen creditScreen;
    LevelSelector levelSelector;
    VictoryScreen victoryScreen;

    Texture2D iconTexture{};
    Font customFont{};
    bool isIconTextureLoaded{false};
    bool isFontLoaded{false};

    Rectangle getPauseButtonRec() const;
    Rectangle getResetButtonRec() const;
    Rectangle getUndoButtonRec() const;
    void drawHudOverlay() const;

public:
    Game();
    ~Game();

    void update();
    void draw();

    State getState() const { return gameState; }
    void setState(State state) { gameState = state; }
};
