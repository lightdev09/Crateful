#include "Game/Game.hpp"
#include "raylib.h"
#include <algorithm>
#include <string>

namespace {
constexpr Rectangle restartIcon = {1079.0f, 271.0f, 122.0f, 130.0f};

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

std::string resolveLevelPath(const std::string &filename) {
  const char *appDir = GetApplicationDirectory();
  if (appDir && appDir[0] != '\0') {
    std::string appBase(appDir);
    if (appBase.back() != '/' && appBase.back() != '\\') {
      appBase += '/';
    }
    const char *appPrefixes[] = {"", "data/levels/", "Data/levels/", "Levels/"};
    for (const char *pre : appPrefixes) {
      std::string full = appBase + pre + filename;
      if (FileExists(full.c_str())) {
        return full;
      }
    }
  }
  const char *prefixes[] = {"",
                            "data/levels/",
                            "../data/levels/",
                            "../../data/levels/",
                            "../../../data/levels/",
                            "Data/levels/",
                            "../Data/levels/",
                            "../../Data/levels/",
                            "../../../Data/levels/",
                            "Levels/",
                            "../Levels/",
                            "../../Levels/",
                            "../../../Levels/",
                            "test/",
                            "../test/",
                            "../../test/",
                            "../../../test/"};
  for (const char *pre : prefixes) {
    std::string full = std::string(pre) + filename;
    if (FileExists(full.c_str())) {
      return full;
    }
  }
  return filename;
}
} // namespace

Game::Game() {
  SetExitKey(KEY_NULL); // Dont fucking close the window when i press ESC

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

  currenMenu.setOnPlay([this]() {
    levelSelector.scanLevels();
    gameState = State::SELECTOR;
  });

  currenMenu.setOnCredits([this]() { gameState = State::CREDITS; });

  currenMenu.setOnQuit([]() { CloseWindow(); });

  creditScreen.setOnBack([this]() { gameState = State::MAIN_MENU; });

  levelSelector.setOnPlayLevel([this](const std::string &path) {
    currentLevelPath = path;
    currentLevel = Level::loadLevel(currentLevelPath);
    gameState = State::RUNNING;
  });

  levelSelector.setOnBack([this]() { gameState = State::MAIN_MENU; });

  pauseMenu.setOnResume([this]() { gameState = State::RUNNING; });

  pauseMenu.setOnRestart([this]() {
    currentLevel = Level::loadLevel(currentLevelPath);
    gameState = State::RUNNING;
  });

  pauseMenu.setOnLevelSelect([this]() {
    levelSelector.scanLevels();
    gameState = State::SELECTOR;
  });

  pauseMenu.setOnMainMenu([this]() { gameState = State::MAIN_MENU; });

  victoryScreen.setOnNextLevel([this]() {
    levelSelector.scanLevels();
    const auto &allLevels = levelSelector.getLevels();
    int curIdx = -1;
    for (size_t i = 0; i < allLevels.size(); ++i) {
      if (allLevels[i].path == currentLevelPath) {
        curIdx = static_cast<int>(i);
        break;
      }
    }
    if (curIdx >= 0 && curIdx + 1 < static_cast<int>(allLevels.size())) {
      currentLevelPath = allLevels[curIdx + 1].path;
      currentLevel = Level::loadLevel(currentLevelPath);
      gameState = State::RUNNING;
    } else {
      gameState = State::SELECTOR;
    }
  });

  victoryScreen.setOnRestart([this]() {
    currentLevel = Level::loadLevel(currentLevelPath);
    gameState = State::RUNNING;
  });

  victoryScreen.setOnHome([this]() { gameState = State::MAIN_MENU; });
}

Game::~Game() {
  if (isIconTextureLoaded) {
    UnloadTexture(iconTexture);
    isIconTextureLoaded = false;
  }
  if (isFontLoaded) {
    UnloadFont(customFont);
    isFontLoaded = false;
  }
}

Rectangle Game::getPauseButtonRec() const {
  int screenW = GetScreenWidth();
  int screenH = GetScreenHeight();
  float size = std::clamp(screenH * 0.082f, 36.0f, 48.0f);
  float margin = std::clamp(screenH * 0.032f, 14.0f, 22.0f);
  return Rectangle{screenW - size - margin, margin, size, size};
}

Rectangle Game::getResetButtonRec() const {
  Rectangle pauseRec = getPauseButtonRec();
  float gap = 10.0f;
  return Rectangle{pauseRec.x - pauseRec.width - gap, pauseRec.y,
                   pauseRec.width, pauseRec.height};
}

Rectangle Game::getUndoButtonRec() const {
  Rectangle resetRec = getResetButtonRec();
  float gap = 10.0f;
  return Rectangle{resetRec.x - resetRec.width - gap, resetRec.y,
                   resetRec.width, resetRec.height};
}

void Game::drawHudOverlay() const {
  Vector2 mousePos = GetMousePosition();

  //Undo Button
  Rectangle undoRec = getUndoButtonRec();
  bool canUndo = currentLevel && currentLevel->canUndo();
  bool isUndoHovered = CheckCollisionPointRec(mousePos, undoRec) && canUndo;
  Color undoBg = !canUndo        ? Color{20, 24, 32, 170}
                 : isUndoHovered ? Color{48, 54, 72, 240}
                                 : Color{28, 32, 44, 210};
  Color undoBorder = !canUndo        ? Color{45, 52, 68, 160}
                     : isUndoHovered ? Color{248, 185, 24, 255}
                                     : Color{70, 78, 100, 220};

  DrawRectangleRounded(undoRec, 0.22f, 4, undoBg);
  DrawRectangleRoundedLinesEx(undoRec, 0.22f, 4, 1.8f, undoBorder);

  Color undoIconCol = !canUndo        ? Color{70, 80, 102, 180}
                      : isUndoHovered ? Color{248, 185, 24, 255}
                                      : Color{220, 226, 240, 255};

  float undoIconPad = undoRec.height * 0.22f;
  float undoIconSize = undoRec.height - undoIconPad * 2.0f;
  Rectangle undoIconDest = {undoRec.x + undoIconPad, undoRec.y + undoIconPad,
                            undoIconSize, undoIconSize};

  if (isIconTextureLoaded) {
    Rectangle undoSrc = {restartIcon.x, restartIcon.y, -restartIcon.width,
                         restartIcon.height};
    DrawTexturePro(iconTexture, undoSrc, undoIconDest, Vector2{0.0f, 0.0f},
                   0.0f, undoIconCol);
  } else {
    DrawRectangleLinesEx(undoIconDest, 2.0f, undoIconCol);
  }

  if (canUndo) {
    int undos = currentLevel ? currentLevel->getUndoCount() : 0;
    std::string undoNum = std::to_string(undos);
    float numSize = undoRec.height * 0.28f;
    Vector2 numMeasure =
        isFontLoaded ? MeasureTextEx(customFont, undoNum.c_str(), numSize, 1.0f)
                     : Vector2{static_cast<float>(MeasureText(
                                   undoNum.c_str(), static_cast<int>(numSize))),
                               numSize};
    float numX = undoRec.x + undoRec.width - numMeasure.x - 4.0f;
    float numY = undoRec.y + undoRec.height - numMeasure.y - 3.0f;
    if (isFontLoaded) {
      DrawTextEx(customFont, undoNum.c_str(), Vector2{numX, numY}, numSize,
                 1.0f, Color{248, 185, 24, 255});
    } else {
      DrawText(undoNum.c_str(), static_cast<int>(numX), static_cast<int>(numY),
               static_cast<int>(numSize), Color{248, 185, 24, 255});
    }
  }

  //Reset Button
  Rectangle resetRec = getResetButtonRec();
  bool isResetHovered = CheckCollisionPointRec(mousePos, resetRec);
  Color resetBg =
      isResetHovered ? Color{48, 54, 72, 240} : Color{28, 32, 44, 210};
  Color resetBorder =
      isResetHovered ? Color{248, 185, 24, 255} : Color{70, 78, 100, 220};

  DrawRectangleRounded(resetRec, 0.22f, 4, resetBg);
  DrawRectangleRoundedLinesEx(resetRec, 0.22f, 4, 1.8f, resetBorder);

  Color resetIconCol =
      isResetHovered ? Color{248, 185, 24, 255} : Color{220, 226, 240, 255};
  float iconPad = resetRec.height * 0.22f;
  float iconSize = resetRec.height - iconPad * 2.0f;
  Rectangle resetIconDest = {resetRec.x + iconPad, resetRec.y + iconPad,
                             iconSize, iconSize};

  if (isIconTextureLoaded) {
    DrawTexturePro(iconTexture, restartIcon, resetIconDest, Vector2{0.0f, 0.0f},
                   0.0f, resetIconCol);
  } else {
    DrawRectangleLinesEx(resetIconDest, 2.0f, resetIconCol);
  }

  // Pause Button
  Rectangle pauseRec = getPauseButtonRec();
  bool isPauseHovered = CheckCollisionPointRec(mousePos, pauseRec);
  Color pauseBg =
      isPauseHovered ? Color{48, 54, 72, 240} : Color{28, 32, 44, 210};
  Color pauseBorder =
      isPauseHovered ? Color{248, 185, 24, 255} : Color{70, 78, 100, 220};

  DrawRectangleRounded(pauseRec, 0.22f, 4, pauseBg);
  DrawRectangleRoundedLinesEx(pauseRec, 0.22f, 4, 1.8f, pauseBorder);

  Color pauseIconCol =
      isPauseHovered ? Color{248, 185, 24, 255} : Color{220, 226, 240, 255};
  float barW = pauseRec.width * 0.16f;
  float barH = pauseRec.height * 0.44f;
  float barGap = pauseRec.width * 0.12f;
  float totalBarW = barW * 2.0f + barGap;
  float startX = pauseRec.x + (pauseRec.width - totalBarW) / 2.0f;
  float startY = pauseRec.y + (pauseRec.height - barH) / 2.0f;

  DrawRectangleRounded(Rectangle{startX, startY, barW, barH}, 0.2f, 2,
                       pauseIconCol);
  DrawRectangleRounded(Rectangle{startX + barW + barGap, startY, barW, barH},
                       0.2f, 2, pauseIconCol);

  int moves = currentLevel ? currentLevel->getMoves() : 0;
  std::string movesStr = "MOVES: " + std::to_string(moves);
  float fontSize = std::clamp(pauseRec.height * 0.44f, 15.0f, 20.0f);

  Vector2 textSize;
  if (isFontLoaded) {
    textSize = MeasureTextEx(customFont, movesStr.c_str(), fontSize, 1.5f);
  } else {
    textSize = Vector2{static_cast<float>(MeasureText(
                           movesStr.c_str(), static_cast<int>(fontSize))),
                       fontSize};
  }

  float badgePadX = 16.0f;
  float badgeW = textSize.x + badgePadX * 2.0f;
  float badgeH = pauseRec.height;
  Rectangle badgeRec = {pauseRec.y, pauseRec.y, badgeW, badgeH};

  DrawRectangleRounded(badgeRec, 0.22f, 4, Color{28, 32, 44, 210});
  DrawRectangleRoundedLinesEx(badgeRec, 0.22f, 4, 1.8f,
                              Color{70, 78, 100, 220});

  float textX = badgeRec.x + (badgeW - textSize.x) * 0.5f;
  float textY = badgeRec.y + (badgeH - textSize.y) * 0.5f;

  if (isFontLoaded) {
    std::string label = "MOVES: ";
    std::string count = std::to_string(moves);
    Vector2 labelSize =
        MeasureTextEx(customFont, label.c_str(), fontSize, 1.5f);

    DrawTextEx(customFont, label.c_str(), Vector2{textX, textY}, fontSize, 1.5f,
               Color{248, 185, 24, 255});
    DrawTextEx(customFont, count.c_str(), Vector2{textX + labelSize.x, textY},
               fontSize, 1.5f, Color{245, 248, 255, 255});
  } else {
    DrawText(movesStr.c_str(), static_cast<int>(textX), static_cast<int>(textY),
             static_cast<int>(fontSize), Color{245, 248, 255, 255});
  }
}

void Game::update() {
  switch (gameState) {
  case State::MAIN_MENU:
    currenMenu.update();
    break;

  case State::RUNNING: {
    Rectangle pauseBtn = getPauseButtonRec();
    Rectangle resetBtn = getResetButtonRec();
    Rectangle undoBtn = getUndoButtonRec();
    Vector2 mousePos = GetMousePosition();
    bool isPauseHovered = CheckCollisionPointRec(mousePos, pauseBtn);
    bool isResetHovered = CheckCollisionPointRec(mousePos, resetBtn);
    bool isUndoHovered = CheckCollisionPointRec(mousePos, undoBtn);

    // Undo
    if (currentLevel && currentLevel->canUndo()) {
      if ((isUndoHovered && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) ||
          IsKeyPressed(KEY_Z) || IsKeyPressed(KEY_U)) {
        currentLevel->undo();
      }
    }

    // Reset
    if ((isResetHovered && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) ||
        IsKeyPressed(KEY_R)) {
      currentLevel = Level::loadLevel(currentLevelPath);
      break;
    }

    // Pause
    if (IsKeyPressed(KEY_ESCAPE) || IsKeyPressed(KEY_P) ||
        (isPauseHovered && IsMouseButtonPressed(MOUSE_BUTTON_LEFT))) {
      gameState = State::PAUSED;
      break;
    }

    if (currentLevel) {
      currentLevel->update();
      if (currentLevel->isCompleted()) {
        levelSelector.markLevelCompleted(currentLevel->getName());
        levelSelector.scanLevels();
        const auto &allLevels = levelSelector.getLevels();
        int curIdx = 1;
        for (size_t i = 0; i < allLevels.size(); ++i) {
          if (allLevels[i].path == currentLevelPath) {
            curIdx = allLevels[i].index;
            break;
          }
        }
        char subBuf[32];
        snprintf(subBuf, sizeof(subBuf), "Level %02d", curIdx);
        victoryScreen.setLevelSubtitle(subBuf);
        gameState = State::VICTORY;
      }
    }
    break;
  }

  case State::PAUSED:
    if (IsKeyPressed(KEY_ESCAPE)) {
      gameState = State::RUNNING;
      break;
    }
    pauseMenu.update();
    break;

  case State::VICTORY:
    victoryScreen.update();
    break;

  case State::CREDITS:
    creditScreen.update();
    break;

  case State::SELECTOR:
    levelSelector.update();
    break;
  }
}

void Game::draw() {
  switch (gameState) {
  case State::MAIN_MENU:
    currenMenu.draw();
    break;

  case State::RUNNING:
    if (currentLevel) {
      currentLevel->draw();
    }
    drawHudOverlay();
    break;

  case State::PAUSED:
    if (currentLevel) {
      currentLevel->draw();
    }
    pauseMenu.draw();
    break;

  case State::VICTORY:
    if (currentLevel) {
      currentLevel->draw();
    }
    victoryScreen.draw();
    break;

  case State::CREDITS:
    creditScreen.draw();
    break;

  case State::SELECTOR:
    levelSelector.draw();
    break;
  }
}
