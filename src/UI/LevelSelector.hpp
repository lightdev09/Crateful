#pragma once

#include "raylib.h"
#include <functional>
#include <string>
#include <unordered_set>
#include <vector>

struct LevelMetadata {
    int index{1};
    std::string name;
    std::string description;
    std::string path;
    bool isCompleted{false};
};

struct LevelSelectorLayout {
    float marginL;
    float marginR;
    float headerX;
    float headerY;
    float dividerY;

    float gridStartX;
    float gridStartY;
    float tileSize;
    float gapX;
    float gapY;
    float gridTotalW;
    float gridTotalH;

    Rectangle prevRec;
    Rectangle nextRec;

    float vDividerX;

    float detailsX;
    float detailsW;
    Rectangle badgeRec;
    float titleY;
    float titleFontSize;
    float descY;
    float descFontSize;
    Rectangle playRec;

    Rectangle backRec;
};

class LevelSelector {
private:
    Texture2D buttonTexture{};
    Texture2D iconTexture{};
    Font customFont{};

    bool isButtonTextureLoaded{false};
    bool isIconTextureLoaded{false};
    bool isFontLoaded{false};

    std::vector<LevelMetadata> levels;
    int selectedIndex{0};
    int currentPage{0};

    bool isPlayHovered{false};
    bool isBackHovered{false};
    bool isPrevPageHovered{false};
    bool isNextPageHovered{false};
    int hoveredTileIndex{-1};

    std::function<void(const std::string&)> onPlayLevel{nullptr};
    std::function<void()> onBack{nullptr};

    std::unordered_set<std::string> completedLevels;
    void loadCompletedLevels();

    LevelSelectorLayout getLayout() const;

    void drawTile(Rectangle rec, int levelNum, bool isSelected, bool isHovered, bool isAvailable, bool isCompleted) const;
    void drawPlayButton(Rectangle rec, bool isHovered) const;
    void drawBackButton(Rectangle rec, bool isHovered) const;
    void drawNavButton(Rectangle rec, bool isLeft, bool isHovered, bool isEnabled) const;

public:
    LevelSelector();
    ~LevelSelector();

    void scanLevels();
    void update();
    void draw() const;

    void markLevelCompleted(const std::string& levelName);
    bool isLevelCompleted(const std::string& levelName) const;

    void setOnPlayLevel(std::function<void(const std::string&)> cb) { onPlayLevel = cb; }
    void setOnBack(std::function<void()> cb) { onBack = cb; }

    int getSelectedIndex() const { return selectedIndex; }
    const std::vector<LevelMetadata>& getLevels() const { return levels; }
};
