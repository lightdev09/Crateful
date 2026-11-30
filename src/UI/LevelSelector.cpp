#include "UI/LevelSelector.hpp"
#include <algorithm>
#include <filesystem>
#include <fstream>
#include <sstream>

namespace fs = std::filesystem;

namespace {
constexpr Rectangle yellowNormal = {757.0f, 42.0f, 658.0f, 123.0f};
constexpr Rectangle yellowHover = {1462.0f, 42.0f, 659.0f, 122.0f};
constexpr Rectangle slateNormal = {52.0f, 44.0f, 659.0f, 122.0f};
constexpr Rectangle slateHover = {757.0f, 184.0f, 658.0f, 118.0f};

constexpr Rectangle playIcon = {70.0f, 283.0f, 100.0f, 113.0f};

std::string trimStr(const std::string &str) {
  size_t first = str.find_first_not_of(" \t\r\n");
  if (first == std::string::npos)
    return "";
  size_t last = str.find_last_not_of(" \t\r\n");
  return str.substr(first, last - first + 1);
}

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
  const char *prefixes[] = {"", "assets/", "../assets/", "../../assets/",
                            "../../../assets/"};
  for (const char *pre : prefixes) {
    std::string full = std::string(pre) + filename;
    if (FileExists(full.c_str())) {
      return full;
    }
  }
  return filename;
}

LevelMetadata parseLevelFile(const fs::path &filepath, int fallbackIndex) {
  LevelMetadata info;
  info.index = fallbackIndex;
  info.path = filepath.string();

  std::string numStr =
      (fallbackIndex < 10 ? "0" : "") + std::to_string(fallbackIndex);
  info.name = "Level " + numStr;
  info.description =
      "Push all crates to designated target locations to complete the level.";

  std::ifstream file(filepath);
  if (!file.is_open())
    return info;

  std::stringstream buffer;
  buffer << file.rdbuf();
  std::string content = buffer.str();

  size_t levelPos = content.find("Level");
  if (levelPos != std::string::npos) {
    size_t openB = content.find('{', levelPos);
    size_t closeB = content.find('}', openB);
    if (openB != std::string::npos && closeB != std::string::npos) {
      std::string block = content.substr(openB + 1, closeB - openB - 1);
      std::stringstream ss(block);
      std::string line;
      while (std::getline(ss, line, ',')) {
        std::stringstream lineSS(line);
        std::string item;
        while (std::getline(lineSS, item)) {
          size_t eqPos = item.find('=');
          if (eqPos != std::string::npos) {
            std::string key = trimStr(item.substr(0, eqPos));
            std::string val = trimStr(item.substr(eqPos + 1));
            if (val.size() >= 2 &&
                ((val.front() == '"' && val.back() == '"') ||
                 (val.front() == '\'' && val.back() == '\''))) {
              val = val.substr(1, val.size() - 2);
            }
            if (key == "name" && !val.empty()) {
              info.name = val;
            } else if ((key == "description" || key == "desc" ||
                        key == "info") &&
                       !val.empty()) {
              info.description = val;
            }
          }
        }
      }
    }
  }
  return info;
}

float measureWrappedTextHeight(Font font, const char *text, float maxWidth,
                               float fontSize, float spacing) {
  if (!text || text[0] == '\0')
    return 0.0f;

  std::stringstream ss(text);
  std::string word;
  std::string currentLine = "";
  float lineHeight = fontSize * 1.38f;
  int lines = 0;

  while (ss >> word) {
    std::string testLine =
        currentLine.empty() ? word : currentLine + " " + word;
    Vector2 size =
        (font.texture.id > 0)
            ? MeasureTextEx(font, testLine.c_str(), fontSize, spacing)
            : Vector2{static_cast<float>(MeasureText(
                          testLine.c_str(), static_cast<int>(fontSize))),
                      fontSize};
    if (size.x > maxWidth && !currentLine.empty()) {
      lines++;
      currentLine = word;
    } else {
      currentLine = testLine;
    }
  }
  if (!currentLine.empty()) {
    lines++;
  }
  return lines * lineHeight;
}

void drawWrappedText(Font font, const char *text, float x, float y,
                     float maxWidth, float fontSize, float spacing, Color color,
                     float maxH) {
  if (!text || text[0] == '\0')
    return;

  std::stringstream ss(text);
  std::string word;
  std::string currentLine = "";
  float lineHeight = fontSize * 1.38f;
  float currentY = y;

  while (ss >> word) {
    std::string testLine =
        currentLine.empty() ? word : currentLine + " " + word;
    Vector2 size =
        (font.texture.id > 0)
            ? MeasureTextEx(font, testLine.c_str(), fontSize, spacing)
            : Vector2{static_cast<float>(MeasureText(
                          testLine.c_str(), static_cast<int>(fontSize))),
                      fontSize};
    if (size.x > maxWidth && !currentLine.empty()) {
      if (maxH > 0.0f && (currentY + lineHeight * 2.0f - y) > maxH) {
        currentLine += "...";
        if (font.texture.id > 0) {
          DrawTextEx(font, currentLine.c_str(), Vector2{x, currentY}, fontSize,
                     spacing, color);
        } else {
          DrawText(currentLine.c_str(), static_cast<int>(x),
                   static_cast<int>(currentY), static_cast<int>(fontSize),
                   color);
        }
        return;
      }
      if (font.texture.id > 0) {
        DrawTextEx(font, currentLine.c_str(), Vector2{x, currentY}, fontSize,
                   spacing, color);
      } else {
        DrawText(currentLine.c_str(), static_cast<int>(x),
                 static_cast<int>(currentY), static_cast<int>(fontSize), color);
      }
      currentY += lineHeight;
      currentLine = word;
    } else {
      currentLine = testLine;
    }
  }
  if (!currentLine.empty()) {
    if (maxH <= 0.0f || (currentY + lineHeight - y) <= maxH) {
      if (font.texture.id > 0) {
        DrawTextEx(font, currentLine.c_str(), Vector2{x, currentY}, fontSize,
                   spacing, color);
      } else {
        DrawText(currentLine.c_str(), static_cast<int>(x),
                 static_cast<int>(currentY), static_cast<int>(fontSize), color);
      }
    }
  }
}
} // namespace

LevelSelector::LevelSelector() {
  std::string btnPath = resolveAssetPath("button_texture.png");
  if (FileExists(btnPath.c_str())) {
    buttonTexture = LoadTexture(btnPath.c_str());
    isButtonTextureLoaded = (buttonTexture.id > 0);
    if (isButtonTextureLoaded) {
      SetTextureFilter(buttonTexture, TEXTURE_FILTER_BILINEAR);
    }
  }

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

  scanLevels();
}

LevelSelector::~LevelSelector() {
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

fs::path resolveLevelsDirectory() {
  std::vector<fs::path> candidates;
  const char *appDir = GetApplicationDirectory();
  bool hasAppDir = (appDir && appDir[0] != '\0');

  // 1. Packaged / installed layout: data/levels (next to executable first, then CWD)
  if (hasAppDir) {
    candidates.push_back(fs::path(appDir) / "data" / "levels");
    candidates.push_back(fs::path(appDir) / "Data" / "levels");
  }
  candidates.emplace_back("data/levels");
  candidates.emplace_back("Data/levels");
  candidates.emplace_back("../data/levels");
  candidates.emplace_back("../../data/levels");
  candidates.emplace_back("../../../data/levels");

  // 2. Development project layout fallback: Levels
  candidates.emplace_back("Levels");
  if (hasAppDir) {
    candidates.push_back(fs::path(appDir) / "Levels");
  }
  candidates.emplace_back("../Levels");
  candidates.emplace_back("../../Levels");
  candidates.emplace_back("../../../Levels");

  for (const auto &dir : candidates) {
    if (fs::exists(dir) && fs::is_directory(dir)) {
      return dir;
    }
  }
  return {};
}

std::string getCompletedLevelsFilePath() {
  fs::path levelsDir = resolveLevelsDirectory();
  if (!levelsDir.empty()) {
    return (levelsDir.parent_path() / "completed_levels.txt").string();
  }
  const char *appDir = GetApplicationDirectory();
  if (appDir && appDir[0] != '\0') {
    return (fs::path(appDir) / "data" / "completed_levels.txt").string();
  }
  return "data/completed_levels.txt";
}

void LevelSelector::loadCompletedLevels() {
  completedLevels.clear();
  std::string path = getCompletedLevelsFilePath();
  std::ifstream file(path);
  if (!file.is_open()) return;
  std::string line;
  while (std::getline(file, line)) {
    std::string trimmed = trimStr(line);
    if (!trimmed.empty()) {
      completedLevels.insert(trimmed);
    }
  }
}

void LevelSelector::markLevelCompleted(const std::string& levelName) {
  std::string trimmed = trimStr(levelName);
  if (trimmed.empty()) return;

  if (completedLevels.find(trimmed) == completedLevels.end()) {
    completedLevels.insert(trimmed);
    std::string path = getCompletedLevelsFilePath();
    fs::path outPath(path);
    if (outPath.has_parent_path()) {
      std::error_code ec;
      fs::create_directories(outPath.parent_path(), ec);
    }
    std::ofstream file(path, std::ios::app);
    if (file.is_open()) {
      file << trimmed << "\n";
    }
  }

  for (auto& lvl : levels) {
    if (lvl.name == trimmed) {
      lvl.isCompleted = true;
    }
  }
}

bool LevelSelector::isLevelCompleted(const std::string& levelName) const {
  std::string trimmed = trimStr(levelName);
  return completedLevels.find(trimmed) != completedLevels.end();
}

void LevelSelector::scanLevels() {
  levels.clear();

  fs::path targetDir = resolveLevelsDirectory();

  if (!targetDir.empty()) {
    std::vector<fs::path> paths;
    for (const auto &entry : fs::directory_iterator(targetDir)) {
      if (entry.is_regular_file() && entry.path().extension() == ".txt") {
        paths.push_back(entry.path());
      }
    }
    std::sort(paths.begin(), paths.end());

    int idx = 1;
    for (const auto &p : paths) {
      levels.push_back(parseLevelFile(p, idx++));
    }
  }

  // Fallback if Levels folder is empty
  if (levels.empty()) {
    const char *testPaths[] = {"test/level1.txt", "../test/level1.txt",
                               "../../test/level1.txt"};
    for (const char *tp : testPaths) {
      if (fs::exists(tp)) {
        levels.push_back(parseLevelFile(tp, 1));
        break;
      }
    }
  }

  loadCompletedLevels();
  for (auto &lvl : levels) {
    if (completedLevels.find(lvl.name) != completedLevels.end()) {
      lvl.isCompleted = true;
    }
  }

  if (!levels.empty()) {
    selectedIndex =
        std::clamp(selectedIndex, 0, static_cast<int>(levels.size()) - 1);
  } else {
    selectedIndex = 0;
  }
}

LevelSelectorLayout LevelSelector::getLayout() const {
  int screenW = GetScreenWidth();
  int screenH = GetScreenHeight();

  LevelSelectorLayout l;

  l.marginL = std::clamp(screenW * 0.040f, 24.0f, 64.0f);
  l.marginR = l.marginL;
  l.headerX = l.marginL;
  l.headerY = std::clamp(screenH * 0.045f, 16.0f, 40.0f);
  l.dividerY = l.headerY + std::clamp(screenH * 0.055f, 28.0f, 48.0f);

  float backH = std::clamp(screenH * 0.060f, 30.0f, 48.0f);
  float backW = std::clamp(backH * 3.0f, 96.0f, 145.0f);
  float backX = l.headerX;
  float backY = screenH - backH - std::clamp(screenH * 0.035f, 12.0f, 26.0f);
  l.backRec = {backX, backY, backW, backH};

  float contentTopY = l.dividerY + std::clamp(screenH * 0.030f, 14.0f, 30.0f);
  float contentBottomY =
      l.backRec.y - std::clamp(screenH * 0.025f, 12.0f, 24.0f);
  float contentH = contentBottomY - contentTopY;

  float availableW = (screenW - l.marginR) - l.marginL;
  float gridRatio =
      std::clamp(0.54f + (screenW - 800.0f) / 1120.0f * 0.07f, 0.54f, 0.61f);
  float gridColW = availableW * gridRatio;

  float navArrowSize = std::clamp(screenH * 0.065f, 26.0f, 52.0f);
  float navGap = std::clamp(screenW * 0.010f, 8.0f, 16.0f);

  l.gapX = std::clamp(screenW * 0.012f, 8.0f, 22.0f);
  l.gapY = std::clamp(screenH * 0.018f, 8.0f, 20.0f);

  float gridTilesW = gridColW - 2.0f * (navArrowSize + navGap);
  float maxTileW = (gridTilesW - 4.0f * l.gapX) / 5.0f;
  float maxTileH = (contentH - 2.0f * l.gapY) / 3.0f;

  l.tileSize = std::clamp(std::min(maxTileW, maxTileH), 54.0f, 220.0f);

  l.gridTotalW = 5.0f * l.tileSize + 4.0f * l.gapX;
  l.gridTotalH = 3.0f * l.tileSize + 2.0f * l.gapY;

  l.gridStartX = l.headerX + navArrowSize + navGap;
  l.gridStartY = contentTopY + (contentH - l.gridTotalH) * 0.5f;

  float arrowY =
      l.gridStartY + (l.tileSize + l.gapY) + (l.tileSize - navArrowSize) * 0.5f;
  l.prevRec = {l.gridStartX - navGap - navArrowSize, arrowY, navArrowSize,
               navArrowSize};
  l.nextRec = {l.gridStartX + l.gridTotalW + navGap, arrowY, navArrowSize,
               navArrowSize};

  float dividerGap = std::clamp(screenW * 0.020f, 14.0f, 36.0f);
  l.vDividerX = l.nextRec.x + l.nextRec.width + dividerGap;

  float detailsGap = std::clamp(screenW * 0.020f, 14.0f, 36.0f);
  l.detailsX = l.vDividerX + detailsGap;
  l.detailsW = (screenW - l.marginR) - l.detailsX;

  // Level Pill Badge
  float badgeH = std::clamp(l.tileSize * 0.22f, 22.0f, 38.0f);
  float badgeW = std::clamp(badgeH * 3.5f, 82.0f, 135.0f);
  l.badgeRec = {l.detailsX, l.gridStartY, badgeW, badgeH};

  const char *activeName = (!levels.empty() && selectedIndex >= 0 &&
                            selectedIndex < static_cast<int>(levels.size()))
                               ? levels[selectedIndex].name.c_str()
                               : "";
  const char *activeDesc = (!levels.empty() && selectedIndex >= 0 &&
                            selectedIndex < static_cast<int>(levels.size()))
                               ? levels[selectedIndex].description.c_str()
                               : "";

  // Title
  l.titleY = l.badgeRec.y + l.badgeRec.height +
             std::clamp(screenH * 0.022f, 8.0f, 18.0f);
  l.titleFontSize = std::clamp(l.tileSize * 0.22f, 18.0f, 38.0f);
  Vector2 titleMeasure =
      (isFontLoaded)
          ? MeasureTextEx(customFont, activeName, l.titleFontSize, 1.2f)
          : Vector2{static_cast<float>(MeasureText(
                        activeName, static_cast<int>(l.titleFontSize))),
                    l.titleFontSize};
  if (titleMeasure.x > l.detailsW && titleMeasure.x > 0.0f) {
    l.titleFontSize *= (l.detailsW / titleMeasure.x) * 0.95f;
  }

  // Description
  l.descY =
      l.titleY + l.titleFontSize + std::clamp(screenH * 0.018f, 8.0f, 16.0f);
  l.descFontSize = std::clamp(l.tileSize * 0.12f, 12.5f, 19.0f);

  // PLAY Button
  float playBtnW = std::clamp(l.detailsW * 0.65f, 175.0f, 400.0f);
  float playBtnH = std::clamp(l.tileSize * 0.36f, 38.0f, 66.0f);
  float playBtnX = l.detailsX;

  // Calculatin the actual height
  float actualDescH = measureWrappedTextHeight(
      customFont, activeDesc, l.detailsW, l.descFontSize, 1.2f);
  float descEndY = l.descY + actualDescH;

  // Align with grid bottom unless we need more vertical space
  float targetPlayY = l.gridStartY + l.gridTotalH - playBtnH;
  float playBtnY = std::max(targetPlayY, descEndY + 16.0f);

  float maxPlayY = l.backRec.y - 12.0f - playBtnH;
  if (playBtnY > maxPlayY) {
    playBtnY = maxPlayY;
  }
  l.playRec = {playBtnX, playBtnY, playBtnW, playBtnH};

  return l;
}

void LevelSelector::drawTile(Rectangle rec, int levelNum, bool isSelected,
                             bool isHovered, bool isAvailable, bool isCompleted) const {
  Color fillCol = isSelected    ? Color{34, 38, 52, 255}
                  : isHovered   ? Color{44, 50, 68, 255}
                  : isAvailable ? Color{26, 30, 42, 255}
                                : Color{20, 22, 30, 255};

  Color borderCol = isSelected    ? Color{248, 185, 24, 255}
                    : isHovered   ? Color{105, 118, 148, 255}
                    : isAvailable ? (isCompleted ? Color{80, 120, 95, 255} : Color{62, 70, 92, 255})
                                  : Color{40, 45, 60, 255};

  float borderThickness = isSelected ? 2.8f : 1.5f;

  DrawRectangleRounded(rec, 0.18f, 4, fillCol);
  DrawRectangleRoundedLinesEx(rec, 0.18f, 4, borderThickness, borderCol);

  char numBuf[8];
  snprintf(numBuf, sizeof(numBuf), "%02d", levelNum);

  Color textCol = isSelected    ? Color{255, 255, 255, 255}
                  : isHovered   ? Color{245, 248, 255, 255}
                  : isAvailable ? Color{220, 226, 240, 255}
                                : Color{75, 82, 102, 255};

  float fontSize = rec.height * 0.38f;
  Vector2 textSize;
  if (isFontLoaded) {
    textSize = MeasureTextEx(customFont, numBuf, fontSize, 1.5f);
  } else {
    textSize = Vector2{
        static_cast<float>(MeasureText(numBuf, static_cast<int>(fontSize))),
        fontSize};
  }

  float textX = rec.x + (rec.width - textSize.x) * 0.5f;
  float textY = rec.y + (rec.height - textSize.y) * 0.5f;

  if (isFontLoaded) {
    DrawTextEx(customFont, numBuf, Vector2{textX, textY}, fontSize, 1.5f,
               textCol);
  } else {
    DrawText(numBuf, static_cast<int>(textX), static_cast<int>(textY),
             static_cast<int>(fontSize), textCol);
  }

  // Draw Tick Mark in top-right corner if completed
  if (isCompleted) {
    float tickSize = rec.height * 0.22f;
    float pad = rec.width * 0.10f;
    float tx = rec.x + rec.width - pad - tickSize;
    float ty = rec.y + pad;

    Vector2 p1 = { tx, ty + tickSize * 0.52f };
    Vector2 p2 = { tx + tickSize * 0.38f, ty + tickSize * 0.90f };
    Vector2 p3 = { tx + tickSize, ty + tickSize * 0.15f };

    Color tickCol = Color{ 248, 185, 24, 255 };
    DrawLineEx(p1, p2, 2.2f, tickCol);
    DrawLineEx(p2, p3, 2.2f, tickCol);
  }
}

void LevelSelector::drawNavButton(Rectangle rec, bool isLeft, bool isHovered,
                                  bool isEnabled) const {
  Color bgCol = !isEnabled  ? Color{22, 24, 32, 220}
                : isHovered ? Color{48, 54, 72, 255}
                            : Color{30, 34, 46, 255};

  Color borderCol = !isEnabled  ? Color{42, 48, 62, 200}
                    : isHovered ? Color{248, 185, 24, 255}
                                : Color{68, 76, 98, 255};

  Color arrowCol = !isEnabled  ? Color{60, 68, 88, 200}
                   : isHovered ? Color{248, 185, 24, 255}
                               : Color{248, 185, 24, 220};

  DrawRectangleRounded(rec, 0.22f, 4, bgCol);
  DrawRectangleRoundedLinesEx(rec, 0.22f, 4, 1.5f, borderCol);

  float cx = rec.x + rec.width * 0.5f;
  float cy = rec.y + rec.height * 0.5f;
  float arm = rec.width * 0.22f;
  float lineThick = std::clamp(rec.width * 0.06f, 2.0f, 3.5f);

  if (isLeft) {
    DrawLineEx(Vector2{cx + arm * 0.5f, cy - arm}, Vector2{cx - arm * 0.5f, cy},
               lineThick, arrowCol);
    DrawLineEx(Vector2{cx - arm * 0.5f, cy}, Vector2{cx + arm * 0.5f, cy + arm},
               lineThick, arrowCol);
  } else {
    DrawLineEx(Vector2{cx - arm * 0.5f, cy - arm}, Vector2{cx + arm * 0.5f, cy},
               lineThick, arrowCol);
    DrawLineEx(Vector2{cx + arm * 0.5f, cy}, Vector2{cx - arm * 0.5f, cy + arm},
               lineThick, arrowCol);
  }
}

void LevelSelector::drawPlayButton(Rectangle rec, bool isHovered) const {
  Rectangle src = isHovered ? yellowHover : yellowNormal;

  if (isButtonTextureLoaded) {
    DrawTexturePro(buttonTexture, src, rec, Vector2{0.0f, 0.0f}, 0.0f, WHITE);
  } else {
    Color baseCol =
        isHovered ? Color{255, 205, 50, 255} : Color{248, 185, 24, 255};
    DrawRectangleRounded(rec, 0.20f, 4, baseCol);
    DrawRectangleRoundedLinesEx(rec, 0.20f, 4, 1.5f, Color{160, 120, 15, 255});
  }

  Color textColor = Color{20, 22, 28, 255};

  float iconSize = rec.height * 0.44f;
  float fontSize = std::clamp(rec.height * 0.42f, 16.0f, 32.0f);
  const char *label = "PLAY";

  Vector2 textSize;
  if (isFontLoaded) {
    textSize = MeasureTextEx(customFont, label, fontSize, 1.5f);
  } else {
    textSize = Vector2{
        static_cast<float>(MeasureText(label, static_cast<int>(fontSize))),
        fontSize};
  }

  float gap = 12.0f;
  float totalW = iconSize + gap + textSize.x;
  float startX = rec.x + (rec.width - totalW) * 0.45f;

  if (isIconTextureLoaded) {
    Rectangle iconDest = {startX, rec.y + (rec.height - iconSize) * 0.5f,
                          iconSize, iconSize};
    DrawTexturePro(iconTexture, playIcon, iconDest, Vector2{0.0f, 0.0f}, 0.0f,
                   textColor);
  }

  float textX = startX + iconSize + gap;
  float textY = rec.y + (rec.height - textSize.y) * 0.5f;

  if (isFontLoaded) {
    DrawTextEx(customFont, label, Vector2{textX, textY}, fontSize, 1.5f,
               textColor);
  } else {
    DrawText(label, static_cast<int>(textX), static_cast<int>(textY),
             static_cast<int>(fontSize), textColor);
  }
}

void LevelSelector::drawBackButton(Rectangle rec, bool isHovered) const {
  Rectangle src = isHovered ? slateHover : slateNormal;

  if (isButtonTextureLoaded) {
    DrawTexturePro(buttonTexture, src, rec, Vector2{0.0f, 0.0f}, 0.0f, WHITE);
  } else {
    Color baseCol = isHovered ? Color{58, 66, 86, 255} : Color{42, 48, 64, 255};
    DrawRectangleRounded(rec, 0.22f, 4, baseCol);
    DrawRectangleRoundedLinesEx(rec, 0.22f, 4, 1.5f, Color{80, 92, 116, 255});
  }

  Color textColor = Color{240, 244, 252, 255};
  float fontSize = std::clamp(rec.height * 0.42f, 13.0f, 20.0f);

  float cx = rec.x + rec.width * 0.18f;
  float cy = rec.y + rec.height * 0.5f;
  float arm = rec.height * 0.14f;
  DrawLineEx(Vector2{cx + arm, cy - arm}, Vector2{cx, cy}, 2.0f, textColor);
  DrawLineEx(Vector2{cx, cy}, Vector2{cx + arm, cy + arm}, 2.0f, textColor);

  float textX = cx + arm + 10.0f;
  float textY = rec.y + (rec.height - fontSize) * 0.5f;

  if (isFontLoaded) {
    DrawTextEx(customFont, "BACK", Vector2{textX, textY}, fontSize, 1.2f,
               textColor);
  } else {
    DrawText("BACK", static_cast<int>(textX), static_cast<int>(textY),
             static_cast<int>(fontSize), textColor);
  }
}

void LevelSelector::update() {
  LevelSelectorLayout l = getLayout();
  Vector2 mousePos = GetMousePosition();

  // Navigation Arrows
  isPrevPageHovered = CheckCollisionPointRec(mousePos, l.prevRec);
  isNextPageHovered = CheckCollisionPointRec(mousePos, l.nextRec);

  int totalPages = std::max(1, (static_cast<int>(levels.size()) + 14) / 15);

  if (isPrevPageHovered && IsMouseButtonPressed(MOUSE_BUTTON_LEFT) &&
      currentPage > 0) {
    currentPage--;
  }
  if (isNextPageHovered && IsMouseButtonPressed(MOUSE_BUTTON_LEFT) &&
      (currentPage + 1 < totalPages)) {
    currentPage++;
  }

  // Tiles
  hoveredTileIndex = -1;
  for (int r = 0; r < 3; ++r) {
    for (int c = 0; c < 5; ++c) {
      int slotIdx = r * 5 + c;
      int levelIdx = currentPage * 15 + slotIdx;

      Rectangle tileRec = {l.gridStartX + c * (l.tileSize + l.gapX),
                           l.gridStartY + r * (l.tileSize + l.gapY), l.tileSize,
                           l.tileSize};

      if (CheckCollisionPointRec(mousePos, tileRec)) {
        hoveredTileIndex = levelIdx;
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
          if (levelIdx < static_cast<int>(levels.size())) {
            selectedIndex = levelIdx;
          }
        }
      }
    }
  }

  // Play Button
  isPlayHovered = CheckCollisionPointRec(mousePos, l.playRec);
  if (isPlayHovered && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
    if (!levels.empty() && selectedIndex >= 0 &&
        selectedIndex < static_cast<int>(levels.size())) {
      if (onPlayLevel) {
        onPlayLevel(levels[selectedIndex].path);
      }
    }
  }

  // Back Button
  isBackHovered = CheckCollisionPointRec(mousePos, l.backRec);
  if (IsKeyPressed(KEY_ESCAPE) ||
      (isBackHovered && IsMouseButtonPressed(MOUSE_BUTTON_LEFT))) {
    if (onBack) {
      onBack();
    }
  }
}

void LevelSelector::draw() const {
  LevelSelectorLayout l = getLayout();
  int screenW = GetScreenWidth();
  ClearBackground(Color{18, 20, 28, 255});

  float headerBarH = std::clamp(l.headerY * 0.95f, 22.0f, 36.0f);
  float headerBarW = std::clamp(screenW * 0.004f, 5.0f, 8.0f);
  DrawRectangle(static_cast<int>(l.headerX), static_cast<int>(l.headerY),
                static_cast<int>(headerBarW), static_cast<int>(headerBarH),
                Color{248, 185, 24, 255});

  const char *headerTitle = "LEVEL SELECT";
  float titleFontSize = headerBarH;
  if (isFontLoaded) {
    DrawTextEx(customFont, headerTitle,
               Vector2{l.headerX + headerBarW + 10.0f, l.headerY},
               titleFontSize, 1.8f, Color{245, 248, 255, 255});
  } else {
    DrawText(headerTitle, static_cast<int>(l.headerX + headerBarW + 10.0f),
             static_cast<int>(l.headerY), static_cast<int>(titleFontSize),
             Color{245, 248, 255, 255});
  }

  DrawLineEx(Vector2{l.headerX, l.dividerY},
             Vector2{screenW - l.marginR, l.dividerY}, 1.5f,
             Color{50, 56, 76, 255});

  // Navigation Arrows
  int totalPages = std::max(1, (static_cast<int>(levels.size()) + 14) / 15);
  drawNavButton(l.prevRec, true, isPrevPageHovered, (currentPage > 0));
  drawNavButton(l.nextRec, false, isNextPageHovered,
                (currentPage + 1 < totalPages));


  for (int r = 0; r < 3; ++r) {
    for (int c = 0; c < 5; ++c) {
      int slotIdx = r * 5 + c;
      int levelIdx = currentPage * 15 + slotIdx;
      int displayNum = levelIdx + 1;

      Rectangle tileRec = {l.gridStartX + c * (l.tileSize + l.gapX),
                           l.gridStartY + r * (l.tileSize + l.gapY), l.tileSize,
                           l.tileSize};

      bool isSelected = (levelIdx == selectedIndex &&
                         levelIdx < static_cast<int>(levels.size()));
      bool isHovered = (levelIdx == hoveredTileIndex);
      bool isAvailable = (levelIdx < static_cast<int>(levels.size()));
      bool isCompleted = isAvailable && levels[levelIdx].isCompleted;

      drawTile(tileRec, displayNum, isSelected, isHovered, isAvailable, isCompleted);
    }
  }


  float badgeCenterY = l.badgeRec.y + l.badgeRec.height * 0.5f;
  float dividerBottomY =
      std::max(l.gridStartY + l.gridTotalH, l.playRec.y + l.playRec.height);

  DrawLineEx(Vector2{l.vDividerX, badgeCenterY},
             Vector2{l.vDividerX, dividerBottomY}, 1.5f,
             Color{48, 54, 72, 255});

  DrawLineEx(Vector2{l.vDividerX, badgeCenterY},
             Vector2{l.badgeRec.x - 6.0f, badgeCenterY}, 1.5f,
             Color{48, 54, 72, 255});


  DrawLineEx(Vector2{l.badgeRec.x + l.badgeRec.width + 6.0f, badgeCenterY},
             Vector2{l.detailsX + l.detailsW, badgeCenterY}, 1.5f,
             Color{58, 66, 88, 255});

  // Right Details Panel
  if (!levels.empty() && selectedIndex >= 0 &&
      selectedIndex < static_cast<int>(levels.size())) {
    const auto &cur = levels[selectedIndex];

    char badgeBuf[16];
    snprintf(badgeBuf, sizeof(badgeBuf), "LEVEL %02d", selectedIndex + 1);

    DrawRectangleRounded(l.badgeRec, 0.25f, 3, Color{248, 185, 24, 255});

    float badgeFontSize = std::clamp(l.badgeRec.height * 0.50f, 11.0f, 17.0f);
    Vector2 badgeTextSize;
    if (isFontLoaded) {
      badgeTextSize = MeasureTextEx(customFont, badgeBuf, badgeFontSize, 1.2f);
    } else {
      badgeTextSize = Vector2{static_cast<float>(MeasureText(
                                  badgeBuf, static_cast<int>(badgeFontSize))),
                              badgeFontSize};
    }
    float bTextX = l.badgeRec.x + (l.badgeRec.width - badgeTextSize.x) * 0.5f;
    float bTextY = l.badgeRec.y + (l.badgeRec.height - badgeTextSize.y) * 0.5f;

    if (isFontLoaded) {
      DrawTextEx(customFont, badgeBuf, Vector2{bTextX, bTextY}, badgeFontSize,
                 1.2f, Color{18, 20, 26, 255});
    } else {
      DrawText(badgeBuf, static_cast<int>(bTextX), static_cast<int>(bTextY),
               static_cast<int>(badgeFontSize), Color{18, 20, 26, 255});
    }

    if (cur.isCompleted) {
      float compIconSize = l.badgeRec.height * 0.52f;
      float compX = l.badgeRec.x + l.badgeRec.width + 12.0f;
      float compY = l.badgeRec.y + (l.badgeRec.height - compIconSize) * 0.5f;

      Vector2 p1 = { compX, compY + compIconSize * 0.52f };
      Vector2 p2 = { compX + compIconSize * 0.38f, compY + compIconSize * 0.90f };
      Vector2 p3 = { compX + compIconSize, compY + compIconSize * 0.15f };

      Color tickCol = Color{ 248, 185, 24, 255 };
      DrawLineEx(p1, p2, 2.0f, tickCol);
      DrawLineEx(p2, p3, 2.0f, tickCol);

      float compFontSize = std::clamp(l.badgeRec.height * 0.44f, 10.0f, 14.0f);
      float compTextX = compX + compIconSize + 6.0f;
      float compTextY = l.badgeRec.y + (l.badgeRec.height - compFontSize) * 0.5f;
      if (isFontLoaded) {
        DrawTextEx(customFont, "COMPLETED", Vector2{ compTextX, compTextY }, compFontSize, 1.2f, Color{ 248, 185, 24, 255 });
      } else {
        DrawText("COMPLETED", static_cast<int>(compTextX), static_cast<int>(compTextY), static_cast<int>(compFontSize), Color{ 248, 185, 24, 255 });
      }
    }

    // Level Name
    if (isFontLoaded) {
      DrawTextEx(customFont, cur.name.c_str(), Vector2{l.detailsX, l.titleY},
                 l.titleFontSize, 1.2f, Color{245, 248, 255, 255});
    } else {
      DrawText(cur.name.c_str(), static_cast<int>(l.detailsX),
               static_cast<int>(l.titleY), static_cast<int>(l.titleFontSize),
               Color{245, 248, 255, 255});
    }

    // Level Description
    float maxDescHeight = l.playRec.y - l.descY - 12.0f;
    drawWrappedText(customFont, cur.description.c_str(), l.detailsX, l.descY,
                    l.detailsW, l.descFontSize, 1.2f, Color{165, 175, 200, 255},
                    maxDescHeight);

    // PLAY Button
    drawPlayButton(l.playRec, isPlayHovered);
  }

  // Bottom left BACK Button
  drawBackButton(l.backRec, isBackHovered);
}
