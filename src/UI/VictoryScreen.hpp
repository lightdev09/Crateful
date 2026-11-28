#pragma once

#include "raylib.h"
#include <functional>
#include <string>

struct VictoryScreenLayout {
    Rectangle tickBoxRec;
    Vector2 tickP1;
    Vector2 tickP2;
    Vector2 tickP3;
    float tickThickness;

    Vector2 titlePos;
    float titleFontSize;

    Vector2 subPos;
    float subFontSize;
    float subDividerLeftStart;
    float subDividerLeftEnd;
    float subDividerRightStart;
    float subDividerRightEnd;
    float subDividerY;

    Rectangle homeBtnRec;
    Rectangle nextBtnRec;
    Rectangle restartBtnRec;
};

class VictoryScreen {
private:
    Texture2D iconTexture{};
    Font customFont{};

    bool isIconTextureLoaded{false};
    bool isFontLoaded{false};

    std::string levelSubtitle{"Level 01"};

    bool isHomeHovered{false};
    bool isNextHovered{false};
    bool isRestartHovered{false};

    std::function<void()> onHome{nullptr};
    std::function<void()> onNextLevel{nullptr};
    std::function<void()> onRestart{nullptr};

    VictoryScreenLayout getLayout() const;
    void drawSquareButton(Rectangle dest, Rectangle iconSrc, bool isHovered, bool isYellow) const;

public:
    VictoryScreen();
    ~VictoryScreen();

    void setLevelSubtitle(const std::string& subtitle) { levelSubtitle = subtitle; }
    void setOnHome(std::function<void()> cb) { onHome = cb; }
    void setOnNextLevel(std::function<void()> cb) { onNextLevel = cb; }
    void setOnRestart(std::function<void()> cb) { onRestart = cb; }

    void update();
    void draw() const;
};
