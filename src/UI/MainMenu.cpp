#include "UI/MainMenu.hpp"
#include <algorithm>
#include <string>

namespace {
    // Slices from assets/button_texture.png
    constexpr Rectangle yellowNormal = { 757.0f, 42.0f, 658.0f, 123.0f };
    constexpr Rectangle yellowHover  = { 1462.0f, 42.0f, 659.0f, 122.0f };
    constexpr Rectangle slateNormal  = { 52.0f, 44.0f, 659.0f, 122.0f };
    constexpr Rectangle slateHover   = { 757.0f, 184.0f, 658.0f, 118.0f };

    constexpr Rectangle playIcon  = { 70.0f, 283.0f, 100.0f, 113.0f };
    constexpr Rectangle listIcon  = { 742.0f, 283.0f, 121.0f, 118.0f };
    constexpr Rectangle infoIcon  = { 388.0f, 270.0f, 140.0f, 134.0f };
    constexpr Rectangle powerIcon = { 573.0f, 268.0f, 127.0f, 135.0f };

    constexpr Rectangle logoContentRec = { 652.0f, 26.0f, 817.0f, 656.0f };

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

MainMenu::MainMenu() {
    std::string bgPath = resolveAssetPath("mainmenu_bgEnh.png");
    if (!FileExists(bgPath.c_str())) bgPath = resolveAssetPath("mainmenu_bg.png");
    if (FileExists(bgPath.c_str())) {
        backgroundTexture = LoadTexture(bgPath.c_str());
        isBgLoaded = (backgroundTexture.id > 0);
    }

    std::string logoPath = resolveAssetPath("icon.png");
    if (FileExists(logoPath.c_str())) {
        logoTexture = LoadTexture(logoPath.c_str());
        isLogoLoaded = (logoTexture.id > 0);
    }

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

MainMenu::~MainMenu() {
    if (isBgLoaded) {
        UnloadTexture(backgroundTexture);
        isBgLoaded = false;
    }
    if (isLogoLoaded) {
        UnloadTexture(logoTexture);
        isLogoLoaded = false;
    }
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

MainMenuLayout MainMenu::getLayout() const {
    int screenW = GetScreenWidth();
    int screenH = GetScreenHeight();

    MainMenuLayout layout;

    float centerX = screenW * 0.5f;

    layout.btnW = std::clamp(screenW * 0.28f, 260.0f, 440.0f);
    layout.btnH = std::clamp(screenH * 0.084f, 46.0f, 66.0f);
    layout.spacing = std::clamp(screenH * 0.022f, 10.0f, 18.0f);

    layout.btnX = centerX - layout.btnW * 0.5f;

    float logoH = std::clamp(screenH * 0.18f, 70.0f, 140.0f);
    float aspect = logoContentRec.width / logoContentRec.height; // ~1.2454
    float logoW = logoH * aspect;
    float logoX = centerX - logoW * 0.5f;

    layout.titleFontSize = std::clamp(screenH * 0.058f, 24.0f, 38.0f);
    float titleH = layout.titleFontSize;

    int buttonCount = 3;
    float totalButtonsH = buttonCount * layout.btnH + (buttonCount - 1) * layout.spacing;
    float totalMenuH = logoH + 6.0f + titleH + 16.0f + totalButtonsH;

    float startY = (screenH - totalMenuH) * 0.5f;
    float minStartY = std::clamp(screenH * 0.05f, 18.0f, 45.0f);
    if (startY < minStartY) startY = minStartY;

    float logoY = startY;
    layout.logoRec = { logoX, logoY, logoW, logoH };

    float titleY = logoY + logoH + 6.0f;
    layout.titlePos = { centerX, titleY };

    layout.startY = titleY + titleH + 16.0f;

    return layout;
}

void MainMenu::update() {
    MainMenuLayout layout = getLayout();
    Vector2 mousePos = GetMousePosition();
    hoveredIndex = -1;

    for (int i = 0; i < 3; ++i) {
        Rectangle btnRec = { layout.btnX, layout.startY + i * (layout.btnH + layout.spacing), layout.btnW, layout.btnH };
        if (CheckCollisionPointRec(mousePos, btnRec)) {
            hoveredIndex = i;
            if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
                if (i == 0 && onPlay) onPlay();
                if (i == 1 && onCredits) onCredits();
                if (i == 2 && onQuit) onQuit();
            }
            break;
        }
    }
}

void MainMenu::drawBackground(int screenW, int screenH) const {
    if (isBgLoaded) {
        Rectangle source = { 0.0f, 0.0f, static_cast<float>(backgroundTexture.width), static_cast<float>(backgroundTexture.height) };
        Rectangle dest = { 0.0f, 0.0f, static_cast<float>(screenW), static_cast<float>(screenH) };
        DrawTexturePro(backgroundTexture, source, dest, Vector2{ 0.0f, 0.0f }, 0.0f, WHITE);
        SetTextureFilter(backgroundTexture, TEXTURE_FILTER_BILINEAR);
    } else {
        ClearBackground(Color{ 25, 29, 39, 255 });
    }
}

void MainMenu::drawButton(Rectangle rec, const char* text, Rectangle iconSrc, bool isYellow, bool isHovered) const {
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
    float iconX = rec.x + std::clamp(rec.width * 0.065f, 18.0f, 26.0f);
    float iconY = rec.y + (rec.height - iconSize) / 2.0f;

    if (isIconTextureLoaded && iconSrc.width > 0) {
        Rectangle iconDest = { iconX, iconY, iconSize, iconSize };
        DrawTexturePro(iconTexture, iconSrc, iconDest, Vector2{ 0.0f, 0.0f }, 0.0f, iconColor);
    }

    float fontSize = std::clamp(rec.height * 0.42f, 15.0f, 22.0f);
    float textX = iconX + iconSize + std::clamp(rec.width * 0.04f, 12.0f, 16.0f);
    float textY = rec.y + (rec.height - fontSize) / 2.0f;

    if (isFontLoaded) {
        DrawTextEx(customFont, text, Vector2{ textX, textY }, fontSize, 1.2f, textColor);
    } else {
        DrawText(text, static_cast<int>(textX), static_cast<int>(textY), static_cast<int>(fontSize), textColor);
    }
}

void MainMenu::draw() {
    int screenW = GetScreenWidth();
    int screenH = GetScreenHeight();

    drawBackground(screenW, screenH);

    MainMenuLayout layout = getLayout();

    if (isLogoLoaded) {
        DrawTexturePro(logoTexture, logoContentRec, layout.logoRec, Vector2{ 0.0f, 0.0f }, 0.0f, WHITE);
        SetTextureFilter(logoTexture, TEXTURE_FILTER_BILINEAR);
    }

    // Title 
    const char* titleText = "CRATEFUL";
    Vector2 titleSize;
    if (isFontLoaded) {
        titleSize = MeasureTextEx(customFont, titleText, layout.titleFontSize, 2.5f);
    } else {
        titleSize = Vector2{ static_cast<float>(MeasureText(titleText, static_cast<int>(layout.titleFontSize))), layout.titleFontSize };
    }

    float titleX = layout.titlePos.x - titleSize.x * 0.5f;
    float titleY = layout.titlePos.y;

    if (isFontLoaded) {
        DrawTextEx(customFont, titleText, Vector2{ titleX + 2.0f, titleY + 2.0f }, layout.titleFontSize, 2.5f, Color{ 15, 18, 24, 255 });
        DrawTextEx(customFont, titleText, Vector2{ titleX, titleY }, layout.titleFontSize, 2.5f, Color{ 245, 248, 255, 255 });
    } else {
        DrawText(titleText, static_cast<int>(titleX + 2.0f), static_cast<int>(titleY + 2.0f), static_cast<int>(layout.titleFontSize), Color{ 15, 18, 24, 255 });
        DrawText(titleText, static_cast<int>(titleX), static_cast<int>(titleY), static_cast<int>(layout.titleFontSize), Color{ 245, 248, 255, 255 });
    }

    // Draw Buttons
    Rectangle playRec = { layout.btnX, layout.startY, layout.btnW, layout.btnH };
    drawButton(playRec, "PLAY", playIcon, true, (hoveredIndex == 0));

    Rectangle creditsRec = { layout.btnX, layout.startY + 1 * (layout.btnH + layout.spacing), layout.btnW, layout.btnH };
    drawButton(creditsRec, "CREDITS", infoIcon, false, (hoveredIndex == 1));

    Rectangle quitRec = { layout.btnX, layout.startY + 2 * (layout.btnH + layout.spacing), layout.btnW, layout.btnH };
    drawButton(quitRec, "QUIT", powerIcon, false, (hoveredIndex == 2));
}
