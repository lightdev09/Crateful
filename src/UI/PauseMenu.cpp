#include "UI/PauseMenu.hpp"
#include <string>

namespace {
    constexpr Rectangle yellowNormal = { 757.0f, 42.0f, 658.0f, 123.0f };
    constexpr Rectangle yellowHover  = { 1462.0f, 42.0f, 659.0f, 122.0f };
    constexpr Rectangle slateNormal  = { 52.0f, 44.0f, 659.0f, 122.0f };
    constexpr Rectangle slateHover   = { 757.0f, 184.0f, 658.0f, 118.0f };

    constexpr Rectangle pauseHeaderIcon = { 232.0f, 464.0f, 101.0f, 115.0f };
    constexpr Rectangle playIcon        = { 70.0f, 283.0f, 100.0f, 113.0f };
    constexpr Rectangle restartIcon     = { 1079.0f, 271.0f, 122.0f, 130.0f };
    constexpr Rectangle listIcon        = { 742.0f, 283.0f, 121.0f, 118.0f };
    constexpr Rectangle homeIcon        = { 1379.0f, 275.0f, 133.0f, 126.0f };

    std::string resolveAssetPath(const std::string& filename) {
        const char* appDir = GetApplicationDirectory();
        if (appDir && appDir[0] != '\0') {
            std::string appBase(appDir);
            if (appBase.back() != '/' && appBase.back() != '\\') {
                appBase += '/';
            }
            std::string appAsset = appBase + "assets/" + filename;
            if (FileExists(appAsset.c_str())) {
                return appAsset;
            }
        }
        const char* prefixes[] = {
            "assets/",
            "../assets/",
            "../../assets/",
            "../../../assets/"
        };
        for (const char* pre : prefixes) {
            std::string full = std::string(pre) + filename;
            if (FileExists(full.c_str())) {
                return full;
            }
        }
        return filename;
    }
}

PauseMenu::PauseMenu() {
    std::string btnPath = resolveAssetPath("button_texture.png");
    if (FileExists(btnPath.c_str())) {
        buttonTexture = LoadTexture(btnPath.c_str());
        isButtonTextureLoaded = (buttonTexture.id > 0);
    }

    std::string iconPath = resolveAssetPath("iconpack.png");
    if (FileExists(iconPath.c_str())) {
        iconTexture = LoadTexture(iconPath.c_str());
        isIconTextureLoaded = (iconTexture.id > 0);
    }

    std::string fontPath = resolveAssetPath("Oxanium-ExtraBold.ttf");
    if (!FileExists(fontPath.c_str())) fontPath = resolveAssetPath("Oxanium-SemiBold.ttf");
    if (FileExists(fontPath.c_str())) {
        customFont = LoadFontEx(fontPath.c_str(), 48, nullptr, 0);
        isFontLoaded = (customFont.texture.id > 0);
    }
}

PauseMenu::~PauseMenu() {
    if (isButtonTextureLoaded) {
        UnloadTexture(buttonTexture);
        isButtonTextureLoaded = false;
    }
    if (isIconTextureLoaded) {
        UnloadTexture(iconTexture);
        isIconTextureLoaded = false;
    }
    if (isFontLoaded) {
        UnloadFont(customFont);
        isFontLoaded = false;
    }
}

void PauseMenu::update() {
    int screenW = GetScreenWidth();
    int screenH = GetScreenHeight();

    float boxW = 380.0f;
    float boxH = 325.0f;
    float boxX = (screenW - boxW) / 2.0f;
    float boxY = (screenH - boxH) / 2.0f;

    float btnW = boxW - 40.0f;
    float btnH = 45.0f;
    float btnX = boxX + 20.0f;
    float startY = boxY + 76.0f;
    float spacing = 11.0f;

    Vector2 mousePos = GetMousePosition();
    hoveredIndex = -1;

    for (int i = 0; i < 4; ++i) {
        Rectangle btnRec = { btnX, startY + i * (btnH + spacing), btnW, btnH };
        if (CheckCollisionPointRec(mousePos, btnRec)) {
            hoveredIndex = i;
            if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
                switch (i) {
                    case 0: if (onResume) onResume(); break;
                    case 1: if (onRestart) onRestart(); break;
                    case 2: if (onLevelSelect) onLevelSelect(); break;
                    case 3: if (onMainMenu) onMainMenu(); break;
                }
            }
            break;
        }
    }
}

void PauseMenu::drawButton(Rectangle rec, const char* text, Rectangle iconSrc, bool isYellow, bool isHovered) const {
    //Draw Button Texture
    Rectangle src = isYellow ? (isHovered ? yellowHover : yellowNormal)
                             : (isHovered ? slateHover : slateNormal);

    if (isButtonTextureLoaded) {
        DrawTexturePro(buttonTexture, src, rec, Vector2{ 0.0f, 0.0f }, 0.0f, WHITE);
    } else {
        Color baseCol = isYellow ? Color{ 248, 185, 24, 255 } : Color{ 52, 58, 74, 255 };
        if (isHovered) {
            baseCol = isYellow ? Color{ 255, 205, 50, 255 } : Color{ 65, 72, 92, 255 };
        }
        DrawRectangleRec(rec, baseCol);
        DrawRectangleLinesEx(rec, 1.5f, Color{ 90, 100, 125, 255 });
    }

    Color textColor = isYellow ? Color{ 22, 24, 30, 255 } : Color{ 240, 244, 252, 255 };
    Color iconColor = textColor;

    float iconSize = rec.height * 0.44f;
    float iconX = rec.x + 24.0f;
    float iconY = rec.y + (rec.height - iconSize) / 2.0f;

    if (isIconTextureLoaded && iconSrc.width > 0) {
        Rectangle iconDest = { iconX, iconY, iconSize, iconSize };
        DrawTexturePro(iconTexture, iconSrc, iconDest, Vector2{ 0.0f, 0.0f }, 0.0f, iconColor);
    }

    float fontSize = 17.0f;
    float textX = iconX + iconSize + 16.0f;
    float textY = rec.y + (rec.height - fontSize) / 2.0f;

    if (isFontLoaded) {
        DrawTextEx(customFont, text, Vector2{ textX, textY }, fontSize, 1.5f, textColor);
    } else {
        DrawText(text, static_cast<int>(textX), static_cast<int>(textY), static_cast<int>(fontSize), textColor);
    }
}

void PauseMenu::draw() const {
    int screenW = GetScreenWidth();
    int screenH = GetScreenHeight();

    // Semi-transparent overlay darkening the underlying game level
    DrawRectangle(0, 0, screenW, screenH, Color{ 12, 14, 20, 185 });

    float boxW = 380.0f;
    float boxH = 325.0f;
    float boxX = (screenW - boxW) / 2.0f;
    float boxY = (screenH - boxH) / 2.0f;

    Rectangle panelRec = { boxX, boxY, boxW, boxH };

    // Outer Panel - Square shape with crisp 90-degree corners
    DrawRectangleRec(panelRec, Color{ 30, 34, 46, 255 });
    DrawRectangleLinesEx(panelRec, 2.5f, Color{ 68, 76, 96, 255 });

    // Inner subtle outline
    Rectangle innerRec = { boxX + 3.0f, boxY + 3.0f, boxW - 6.0f, boxH - 6.0f };
    DrawRectangleLinesEx(innerRec, 1.0f, Color{ 20, 23, 32, 255 });

    // Header: Yellow Pause Icon + "PAUSED" Text
    float headerY = boxY + 22.0f;
    float pauseIconW = 20.0f;
    float pauseIconH = 22.0f;
    const char* headerText = "PAUSED";
    float headerFontSize = 24.0f;

    Vector2 textSize;
    if (isFontLoaded) {
        textSize = MeasureTextEx(customFont, headerText, headerFontSize, 2.0f);
    } else {
        textSize = Vector2{ static_cast<float>(MeasureText(headerText, static_cast<int>(headerFontSize))), headerFontSize };
    }

    float gap = 12.0f;
    float totalHeaderW = pauseIconW + gap + textSize.x;
    float headerStartX = boxX + (boxW - totalHeaderW) / 2.0f;

    if (isIconTextureLoaded) {
        Rectangle iconDest = { headerStartX, headerY, pauseIconW, pauseIconH };
        DrawTexturePro(iconTexture, pauseHeaderIcon, iconDest, Vector2{ 0.0f, 0.0f }, 0.0f, WHITE);
    } else {
        DrawRectangle(static_cast<int>(headerStartX), static_cast<int>(headerY), 6, static_cast<int>(pauseIconH), Color{ 248, 185, 24, 255 });
        DrawRectangle(static_cast<int>(headerStartX + 10), static_cast<int>(headerY), 6, static_cast<int>(pauseIconH), Color{ 248, 185, 24, 255 });
    }

    float textX = headerStartX + pauseIconW + gap;
    float textY = headerY + (pauseIconH - textSize.y) / 2.0f;
    if (isFontLoaded) {
        DrawTextEx(customFont, headerText, Vector2{ textX, textY }, headerFontSize, 2.0f, Color{ 240, 244, 252, 255 });
    } else {
        DrawText(headerText, static_cast<int>(textX), static_cast<int>(textY), static_cast<int>(headerFontSize), Color{ 240, 244, 252, 255 });
    }

    // Divider Line
    float dividerY = boxY + 58.0f;
    DrawLineEx(Vector2{ boxX + 16.0f, dividerY }, Vector2{ boxX + boxW - 16.0f, dividerY }, 2.0f, Color{ 48, 54, 70, 255 });
    DrawLineEx(Vector2{ boxX + 16.0f, dividerY + 1.0f }, Vector2{ boxX + boxW - 16.0f, dividerY + 1.0f }, 1.0f, Color{ 20, 22, 30, 255 });

    // Buttons
    float btnW = boxW - 40.0f;
    float btnH = 45.0f;
    float btnX = boxX + 20.0f;
    float startY = boxY + 76.0f;
    float spacing = 11.0f;

    struct BtnData {
        const char* label;
        Rectangle icon;
        bool isYellow;
    };

    BtnData buttons[4] = {
        { "RESUME",        playIcon,     true  },
        { "RESTART LEVEL", restartIcon,  false },
        { "LEVEL SELECT",  listIcon,     false },
        { "MAIN MENU",     homeIcon,     false }
    };

    for (int i = 0; i < 4; ++i) {
        Rectangle btnRec = { btnX, startY + i * (btnH + spacing), btnW, btnH };
        drawButton(btnRec, buttons[i].label, buttons[i].icon, buttons[i].isYellow, (hoveredIndex == i));
    }
}
