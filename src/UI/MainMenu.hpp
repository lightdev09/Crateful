#pragma once

#include "raylib.h"
#include <functional>


struct MainMenuLayout {
    Rectangle logoRec;
    Vector2 titlePos;
    float titleFontSize;
    float btnX;
    float startY;
    float btnW;
    float btnH;
    float spacing;
};

class MainMenu {
private:
    Texture2D backgroundTexture{};
    Texture2D logoTexture{};
    Texture2D buttonTexture{};
    Texture2D iconTexture{};
    Font customFont{};

    bool isBgLoaded{false};
    bool isLogoLoaded{false};
    bool isButtonTextureLoaded{false};
    bool isIconTextureLoaded{false};
    bool isFontLoaded{false};

    int hoveredIndex{-1};

    std::function<void()> onPlay{nullptr};
    std::function<void()> onCredits{nullptr};
    std::function<void()> onQuit{nullptr};

    MainMenuLayout getLayout() const;
    void drawBackground(int screenW, int screenH) const;
    void drawButton(Rectangle rec, const char* text, Rectangle iconSrc, bool isYellow, bool isHovered) const;

public:
    MainMenu();
    ~MainMenu();

    void update();
    void draw();
    void drawMainMenu() { draw(); }

    void setOnPlay(std::function<void()> cb) { onPlay = cb; }
    void setOnCredits(std::function<void()> cb) { onCredits = cb; }
    void setOnQuit(std::function<void()> cb) { onQuit = cb; }
};
