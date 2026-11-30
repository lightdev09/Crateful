#include "UI/CreditScreen.hpp"
#include <algorithm>
#include <string>
// Thois Section is Done by ai

namespace {
constexpr Rectangle slateNormal = {52.0f, 44.0f, 659.0f, 122.0f};
constexpr Rectangle slateHover = {757.0f, 184.0f, 658.0f, 118.0f};

constexpr Rectangle infoIcon = {388.0f, 270.0f, 140.0f, 134.0f};
constexpr Rectangle homeIcon = {1379.0f, 275.0f, 133.0f, 126.0f};

std::string resolveAssetPath(const std::string &filename) {
  const char *appDir = GetApplicationDirectory();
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
  const char *prefixes[] = {"assets/", "../assets/", "../../assets/",
                            "../../../assets/"};
  for (const char *pre : prefixes) {
    std::string full = std::string(pre) + filename;
    if (FileExists(full.c_str())) {
      return full;
    }
  }
  return filename;
}
} // namespace

CreditScreen::CreditScreen() {
  std::string bgPath = resolveAssetPath("mainmenu_bgEnh.png");
  if (!FileExists(bgPath.c_str()))
    bgPath = resolveAssetPath("mainmenu_bg.png");
  if (FileExists(bgPath.c_str())) {
    backgroundTexture = LoadTexture(bgPath.c_str());
    isBgLoaded = (backgroundTexture.id > 0);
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
  if (!FileExists(fontPath.c_str()))
    fontPath = resolveAssetPath("Oxanium-SemiBold.ttf");
  if (FileExists(fontPath.c_str())) {
    customFont = LoadFontEx(fontPath.c_str(), 48, nullptr, 0);
    isFontLoaded = (customFont.texture.id > 0);
  }
}

CreditScreen::~CreditScreen() {
  if (isBgLoaded) {
    UnloadTexture(backgroundTexture);
    isBgLoaded = false;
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

void CreditScreen::drawButton(Rectangle rec, const char *text,
                              Rectangle iconSrc, bool isHovered) const {
  Rectangle src = isHovered ? slateHover : slateNormal;

  if (isButtonTextureLoaded) {
    DrawTexturePro(buttonTexture, src, rec, Vector2{0.0f, 0.0f}, 0.0f, WHITE);
  } else {
    Color baseCol = isHovered ? Color{58, 66, 86, 255} : Color{42, 48, 64, 255};
    DrawRectangleRec(rec, baseCol);
    DrawRectangleLinesEx(rec, 1.5f, Color{80, 92, 116, 255});
  }

  Color textColor = Color{240, 244, 252, 255};
  float iconSize = rec.height * 0.44f;
  float iconX = rec.x + 20.0f;
  float iconY = rec.y + (rec.height - iconSize) / 2.0f;

  if (isIconTextureLoaded && iconSrc.width > 0) {
    Rectangle iconDest = {iconX, iconY, iconSize, iconSize};
    DrawTexturePro(iconTexture, iconSrc, iconDest, Vector2{0.0f, 0.0f}, 0.0f,
                   textColor);
  }

  float fontSize = std::clamp(rec.height * 0.42f, 14.0f, 18.0f);
  float textX = iconX + iconSize + 14.0f;
  float textY = rec.y + (rec.height - fontSize) / 2.0f;

  if (isFontLoaded) {
    DrawTextEx(customFont, text, Vector2{textX, textY}, fontSize, 1.2f,
               textColor);
  } else {
    DrawText(text, static_cast<int>(textX), static_cast<int>(textY),
             static_cast<int>(fontSize), textColor);
  }
}

void CreditScreen::update() {
  int screenW = GetScreenWidth();
  int screenH = GetScreenHeight();

  float panelW = std::clamp(screenW * 0.65f, 480.0f, 720.0f);
  float panelH = std::clamp(screenH * 0.82f, 370.0f, 540.0f);
  float panelX = (screenW - panelW) * 0.5f;
  float panelY = (screenH - panelH) * 0.5f;

  float btnW = std::clamp(panelW * 0.38f, 180.0f, 240.0f);
  float btnH = std::clamp(panelH * 0.088f, 34.0f, 44.0f);
  float btnX = panelX + (panelW - btnW) * 0.5f;
  float btnY = panelY + panelH - btnH - 18.0f;

  Rectangle backRec = {btnX, btnY, btnW, btnH};
  Vector2 mousePos = GetMousePosition();
  isBackHovered = CheckCollisionPointRec(mousePos, backRec);

  if (IsKeyPressed(KEY_ESCAPE) ||
      (isBackHovered && IsMouseButtonPressed(MOUSE_BUTTON_LEFT))) {
    if (onBack) {
      onBack();
    }
  }
}

void CreditScreen::draw() const {
  int screenW = GetScreenWidth();
  int screenH = GetScreenHeight();

  // Background
  if (isBgLoaded) {
    Rectangle source = {0.0f, 0.0f, static_cast<float>(backgroundTexture.width),
                        static_cast<float>(backgroundTexture.height)};
    Rectangle dest = {0.0f, 0.0f, static_cast<float>(screenW),
                      static_cast<float>(screenH)};
    DrawTexturePro(backgroundTexture, source, dest, Vector2{0.0f, 0.0f}, 0.0f,
                   WHITE);
  } else {
    ClearBackground(Color{25, 29, 39, 255});
  }

  DrawRectangle(0, 0, screenW, screenH, Color{14, 16, 24, 195});

  float panelW = std::clamp(screenW * 0.65f, 480.0f, 720.0f);
  float panelH = std::clamp(screenH * 0.82f, 370.0f, 540.0f);
  float panelX = (screenW - panelW) * 0.5f;
  float panelY = (screenH - panelH) * 0.5f;

  Rectangle panelRec = {panelX, panelY, panelW, panelH};
  DrawRectangleRec(panelRec, Color{26, 30, 42, 252});
  DrawRectangleLinesEx(panelRec, 2.5f, Color{62, 72, 94, 255});

  Rectangle innerRec = {panelX + 3.0f, panelY + 3.0f, panelW - 6.0f,
                        panelH - 6.0f};
  DrawRectangleLinesEx(innerRec, 1.0f, Color{18, 20, 28, 255});

  // Header
  float headerY = panelY + 20.0f;
  float headerIconSize = 22.0f;
  const char *headerText = "CREDITS";
  float headerFontSize = 24.0f;

  Vector2 headerSize;
  if (isFontLoaded) {
    headerSize = MeasureTextEx(customFont, headerText, headerFontSize, 2.0f);
  } else {
    headerSize = Vector2{static_cast<float>(MeasureText(
                             headerText, static_cast<int>(headerFontSize))),
                         headerFontSize};
  }

  float gap = 12.0f;
  float totalHeaderW = headerIconSize + gap + headerSize.x;
  float headerStartX = panelX + (panelW - totalHeaderW) * 0.5f;

  if (isIconTextureLoaded) {
    Rectangle iconDest = {headerStartX, headerY, headerIconSize,
                          headerIconSize};
    DrawTexturePro(iconTexture, infoIcon, iconDest, Vector2{0.0f, 0.0f}, 0.0f,
                   Color{248, 185, 24, 255});
  }

  float headerTextX = headerStartX + headerIconSize + gap;
  float headerTextY = headerY + (headerIconSize - headerSize.y) * 0.5f;
  if (isFontLoaded) {
    DrawTextEx(customFont, headerText, Vector2{headerTextX, headerTextY},
               headerFontSize, 2.0f, Color{245, 248, 255, 255});
  } else {
    DrawText(headerText, static_cast<int>(headerTextX),
             static_cast<int>(headerTextY), static_cast<int>(headerFontSize),
             Color{245, 248, 255, 255});
  }

  float dividerY = panelY + 54.0f;
  DrawLineEx(Vector2{panelX + 20.0f, dividerY},
             Vector2{panelX + panelW - 20.0f, dividerY}, 1.5f,
             Color{52, 60, 80, 255});

  // Content Sections
  float contentX = panelX + 32.0f;
  float currY = dividerY + 16.0f;

  auto drawSectionHeader = [&](const char *title) {
    float fSize = 15.0f;
    if (isFontLoaded) {
      DrawTextEx(customFont, title, Vector2{contentX, currY}, fSize, 1.5f,
                 Color{248, 185, 24, 255});
    } else {
      DrawText(title, static_cast<int>(contentX), static_cast<int>(currY),
               static_cast<int>(fSize), Color{248, 185, 24, 255});
    }
    currY += fSize + 6.0f;
  };

  auto drawCreditItem = [&](const char *primary, const char *secondary) {
    float pSize = 14.0f;
    float sSize = 12.0f;
    if (isFontLoaded) {
      DrawTextEx(customFont, primary, Vector2{contentX + 12.0f, currY}, pSize,
                 1.2f, Color{235, 240, 252, 255});
      currY += pSize + 3.0f;
      if (secondary && secondary[0] != '\0') {
        DrawTextEx(customFont, secondary, Vector2{contentX + 12.0f, currY},
                   sSize, 1.0f, Color{145, 155, 180, 255});
        currY += sSize + 7.0f;
      } else {
        currY += 4.0f;
      }
    } else {
      DrawText(primary, static_cast<int>(contentX + 12.0f),
               static_cast<int>(currY), static_cast<int>(pSize),
               Color{235, 240, 252, 255});
      currY += pSize + 3.0f;
      if (secondary && secondary[0] != '\0') {
        DrawText(secondary, static_cast<int>(contentX + 12.0f),
                 static_cast<int>(currY), static_cast<int>(sSize),
                 Color{145, 155, 180, 255});
        currY += sSize + 7.0f;
      } else {
        currY += 4.0f;
      }
    }
  };

  drawSectionHeader("DEVELOPMENT & SYSTEMS");
  drawCreditItem("Gameplay Mechanics, systems and Architecture", "Me :)");
  drawCreditItem("UI", "gemini 3.8");
  currY += 6.0f;

  drawSectionHeader("ASSETS & ARTWORK");
  drawCreditItem("Circuit Foundry - Sci-Fi Factory Tileset (v1.1)",
                 "by dotplays (dotplays.itch.io)");
  drawCreditItem("Pixel Cyberpunk Interior",
                 "Created by dylestorm (livingtheindie.com)");
  drawCreditItem("AI Art & Creative Design", "GPT Image 2.0");

  float btnW = std::clamp(panelW * 0.38f, 180.0f, 240.0f);
  float btnH = std::clamp(panelH * 0.088f, 34.0f, 44.0f);
  float btnX = panelX + (panelW - btnW) * 0.5f;
  float btnY = panelY + panelH - btnH - 18.0f;

  Rectangle backRec = {btnX, btnY, btnW, btnH};
  drawButton(backRec, "MAIN MENU", homeIcon, isBackHovered);
}
