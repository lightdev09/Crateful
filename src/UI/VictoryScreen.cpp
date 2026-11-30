#include "UI/VictoryScreen.hpp"
#include <algorithm>
#include <string>


// Warning This section is Done by AI
namespace {
constexpr Rectangle playIcon = {70.0f, 283.0f, 100.0f, 113.0f};
constexpr Rectangle restartIcon = {1079.0f, 271.0f, 122.0f, 130.0f};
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

VictoryScreen::VictoryScreen() {
  std::string iconPath = resolveAssetPath("iconpack.png");
  if (FileExists(iconPath.c_str())) {
    iconTexture = LoadTexture(iconPath.c_str());
    isIconTextureLoaded = (iconTexture.id > 0);
    if (isIconTextureLoaded) {
      SetTextureFilter(iconTexture, TEXTURE_FILTER_BILINEAR);
    }
  }

  std::string fontPath = resolveAssetPath("Oxanium-ExtraBold.ttf");
  if (!FileExists(fontPath.c_str()))
    fontPath = resolveAssetPath("Oxanium-SemiBold.ttf");
  if (FileExists(fontPath.c_str())) {
    customFont = LoadFontEx(fontPath.c_str(), 48, nullptr, 0);
    isFontLoaded = (customFont.texture.id > 0);
  }
}

VictoryScreen::~VictoryScreen() {
  if (isIconTextureLoaded) {
    UnloadTexture(iconTexture);
    isIconTextureLoaded = false;
  }
  if (isFontLoaded) {
    UnloadFont(customFont);
    isFontLoaded = false;
  }
}

VictoryScreenLayout VictoryScreen::getLayout() const {
  int screenW = GetScreenWidth();
  int screenH = GetScreenHeight();

  VictoryScreenLayout l;

  float tickBoxSize = std::clamp(screenH * 0.15f, 64.0f, 120.0f);
  float gap1 = std::clamp(screenH * 0.035f, 14.0f, 30.0f);

  l.titleFontSize = std::clamp(screenH * 0.052f, 22.0f, 44.0f);
  float gap2 = std::clamp(screenH * 0.022f, 10.0f, 20.0f);

  l.subFontSize = std::clamp(screenH * 0.030f, 13.0f, 22.0f);
  float gap3 = std::clamp(screenH * 0.045f, 18.0f, 38.0f);

  float btnSize = std::clamp(screenH * 0.11f, 48.0f, 86.0f);
  float nextBtnSize = btnSize * 1.08f;
  float btnGap = std::clamp(screenW * 0.020f, 14.0f, 26.0f);

  float totalH = tickBoxSize + gap1 + l.titleFontSize + gap2 + l.subFontSize +
                 gap3 + nextBtnSize;
  float startY = (screenH - totalH) * 0.5f;

  // 1. Tick Box (Centered Square)
  float boxX = (screenW - tickBoxSize) * 0.5f;
  float boxY = startY;
  l.tickBoxRec = {boxX, boxY, tickBoxSize, tickBoxSize};

  l.tickThickness = tickBoxSize * 0.11f;
  l.tickP1 = Vector2{boxX + tickBoxSize * 0.28f, boxY + tickBoxSize * 0.50f};
  l.tickP2 = Vector2{boxX + tickBoxSize * 0.44f, boxY + tickBoxSize * 0.68f};
  l.tickP3 = Vector2{boxX + tickBoxSize * 0.74f, boxY + tickBoxSize * 0.34f};

  // 2. Title: "LEVEL COMPLETE"
  const char *titleText = "LEVEL COMPLETE";
  Vector2 titleMeasure =
      (isFontLoaded)
          ? MeasureTextEx(customFont, titleText, l.titleFontSize, 2.0f)
          : Vector2{static_cast<float>(MeasureText(
                        titleText, static_cast<int>(l.titleFontSize))),
                    l.titleFontSize};
  float titleY = boxY + tickBoxSize + gap1;
  l.titlePos = Vector2{(screenW - titleMeasure.x) * 0.5f, titleY};

  // 3. Subtitle with Flanking Horizontal Dividers
  Vector2 subMeasure = (isFontLoaded)
                           ? MeasureTextEx(customFont, levelSubtitle.c_str(),
                                           l.subFontSize, 1.2f)
                           : Vector2{static_cast<float>(MeasureText(
                                         levelSubtitle.c_str(),
                                         static_cast<int>(l.subFontSize))),
                                     l.subFontSize};
  float subY = titleY + l.titleFontSize + gap2;
  float subX = (screenW - subMeasure.x) * 0.5f;
  l.subPos = Vector2{subX, subY};

  float dividerLen = std::clamp(screenW * 0.055f, 36.0f, 80.0f);
  float dividerGap = std::clamp(screenW * 0.012f, 10.0f, 18.0f);
  l.subDividerY = subY + subMeasure.y * 0.5f;
  l.subDividerLeftStart = subX - dividerGap - dividerLen;
  l.subDividerLeftEnd = subX - dividerGap;
  l.subDividerRightStart = subX + subMeasure.x + dividerGap;
  l.subDividerRightEnd = subX + subMeasure.x + dividerGap + dividerLen;

  // 4. Action Buttons (Home, Next Level / Play, Restart)
  float btnsY = subY + l.subFontSize + gap3;
  float totalBtnsW = btnSize + btnGap + nextBtnSize + btnGap + btnSize;
  float btnsStartX = (screenW - totalBtnsW) * 0.5f;

  l.homeBtnRec = {btnsStartX, btnsY + (nextBtnSize - btnSize) * 0.5f, btnSize,
                  btnSize};
  l.nextBtnRec = {btnsStartX + btnSize + btnGap, btnsY, nextBtnSize,
                  nextBtnSize};
  l.restartBtnRec = {btnsStartX + btnSize + btnGap + nextBtnSize + btnGap,
                     btnsY + (nextBtnSize - btnSize) * 0.5f, btnSize, btnSize};

  return l;
}

void VictoryScreen::drawSquareButton(Rectangle dest, Rectangle iconSrc,
                                     bool isHovered, bool isYellow) const {
  Color fillCol =
      isYellow
          ? (isHovered ? Color{255, 205, 50, 255} : Color{248, 185, 24, 255})
          : (isHovered ? Color{42, 48, 66, 255} : Color{28, 32, 44, 255});

  Color borderCol =
      isYellow
          ? (isHovered ? Color{255, 225, 120, 255} : Color{190, 140, 18, 255})
          : (isHovered ? Color{248, 185, 24, 255} : Color{64, 72, 94, 255});

  float borderThick =
      (isHovered && !isYellow) ? 2.5f : (isYellow ? 2.0f : 1.8f);

  DrawRectangleRounded(dest, 0.22f, 4, fillCol);
  DrawRectangleRoundedLinesEx(dest, 0.22f, 4, borderThick, borderCol);

  if (isIconTextureLoaded) {
    float iconSize = dest.height * 0.44f;
    Rectangle iconDest = {dest.x + (dest.width - iconSize) * 0.5f,
                          dest.y + (dest.height - iconSize) * 0.5f, iconSize,
                          iconSize};
    Color iconCol = isYellow ? Color{20, 22, 28, 255}
                             : (isHovered ? Color{255, 255, 255, 255}
                                          : Color{220, 226, 240, 255});
    DrawTexturePro(iconTexture, iconSrc, iconDest, Vector2{0.0f, 0.0f}, 0.0f,
                   iconCol);
  }
}

void VictoryScreen::update() {
  VictoryScreenLayout l = getLayout();
  Vector2 mousePos = GetMousePosition();

  isHomeHovered = CheckCollisionPointRec(mousePos, l.homeBtnRec);
  isNextHovered = CheckCollisionPointRec(mousePos, l.nextBtnRec);
  isRestartHovered = CheckCollisionPointRec(mousePos, l.restartBtnRec);

  // Left Button: Home / Main Menu
  if ((isHomeHovered && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) ||
      IsKeyPressed(KEY_ESCAPE)) {
    if (onHome)
      onHome();
  }

  // Center Button: Next Level (or Enter / Space)
  if ((isNextHovered && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) ||
      IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_SPACE)) {
    if (onNextLevel)
      onNextLevel();
  }

  // Right Button: Restart (or R key)
  if ((isRestartHovered && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) ||
      IsKeyPressed(KEY_R)) {
    if (onRestart)
      onRestart();
  }
}

void VictoryScreen::draw() const {
  VictoryScreenLayout l = getLayout();
  int screenW = GetScreenWidth();
  int screenH = GetScreenHeight();

  // Semi-transparent dark slate overlay over the game warehouse
  DrawRectangle(0, 0, screenW, screenH, Color{16, 18, 26, 225});

  // 1. Tick Box (Square with rounded yellow border and centered checkmark,
  // without shine accents)
  DrawRectangleRounded(l.tickBoxRec, 0.22f, 4, Color{20, 24, 34, 255});
  DrawRectangleRoundedLinesEx(l.tickBoxRec, 0.22f, 4, 3.5f,
                              Color{248, 185, 24, 255});

  Color tickColor = Color{248, 185, 24, 255};
  DrawLineEx(l.tickP1, l.tickP2, l.tickThickness, tickColor);
  DrawLineEx(l.tickP2, l.tickP3, l.tickThickness, tickColor);
  DrawCircleV(l.tickP1, l.tickThickness * 0.5f, tickColor);
  DrawCircleV(l.tickP2, l.tickThickness * 0.5f, tickColor);
  DrawCircleV(l.tickP3, l.tickThickness * 0.5f, tickColor);

  // 2. Title: "LEVEL COMPLETE"
  const char *titleText = "LEVEL COMPLETE";
  if (isFontLoaded) {
    DrawTextEx(customFont, titleText, l.titlePos, l.titleFontSize, 2.0f,
               Color{245, 248, 255, 255});
  } else {
    DrawText(titleText, static_cast<int>(l.titlePos.x),
             static_cast<int>(l.titlePos.y), static_cast<int>(l.titleFontSize),
             Color{245, 248, 255, 255});
  }

  // 3. Subtitle with Flanking Horizontal Dividers
  if (isFontLoaded) {
    DrawTextEx(customFont, levelSubtitle.c_str(), l.subPos, l.subFontSize, 1.2f,
               Color{205, 214, 235, 255});
  } else {
    DrawText(levelSubtitle.c_str(), static_cast<int>(l.subPos.x),
             static_cast<int>(l.subPos.y), static_cast<int>(l.subFontSize),
             Color{205, 214, 235, 255});
  }

  // Dividers flanking subtitle
  Color dividerCol = Color{70, 78, 102, 255};
  DrawLineEx(Vector2{l.subDividerLeftStart, l.subDividerY},
             Vector2{l.subDividerLeftEnd, l.subDividerY}, 1.8f, dividerCol);
  DrawLineEx(Vector2{l.subDividerRightStart, l.subDividerY},
             Vector2{l.subDividerRightEnd, l.subDividerY}, 1.8f, dividerCol);

  // 4. Action Buttons (Clean rounded squares with icons)
  drawSquareButton(l.homeBtnRec, homeIcon, isHomeHovered, false);
  drawSquareButton(l.nextBtnRec, playIcon, isNextHovered, true);
  drawSquareButton(l.restartBtnRec, restartIcon, isRestartHovered, false);
}
