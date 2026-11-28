#pragma once

#include "raylib.h"
#include <functional>


class CreditScreen {
private:
    Texture2D backgroundTexture{};
    Texture2D buttonTexture{};
    Texture2D iconTexture{};
    Font customFont{};

    bool isBgLoaded{false};
    bool isButtonTextureLoaded{false};
    bool isIconTextureLoaded{false};
    bool isFontLoaded{false};

    bool isBackHovered{false};
    std::function<void()> onBack{nullptr};

    void drawButton(Rectangle rec, const char* text, Rectangle iconSrc, bool isHovered) const;

public:
    CreditScreen();
    ~CreditScreen();

    void update();
    void draw() const;

    void setOnBack(std::function<void()> cb) { onBack = cb; }
};
