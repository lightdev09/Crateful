#pragma once

#include "raylib.h"
#include <functional>


class PauseMenu {
private:
    Texture2D buttonTexture{};
    Texture2D iconTexture{};
    Font customFont{};
    bool isButtonTextureLoaded{false};
    bool isIconTextureLoaded{false};
    bool isFontLoaded{false};

    int hoveredIndex{-1};

    std::function<void()> onResume{nullptr};
    std::function<void()> onRestart{nullptr};
    std::function<void()> onLevelSelect{nullptr};
    std::function<void()> onMainMenu{nullptr};

    void drawButton(Rectangle rec, const char* text, Rectangle iconSrc, bool isYellow, bool isHovered) const;

public:
    PauseMenu();
    ~PauseMenu();

    void update();
    void draw() const;

    void setOnResume(std::function<void()> cb) { onResume = cb; }
    void setOnRestart(std::function<void()> cb) { onRestart = cb; }
    void setOnLevelSelect(std::function<void()> cb) { onLevelSelect = cb; }
    void setOnMainMenu(std::function<void()> cb) { onMainMenu = cb; }
};
