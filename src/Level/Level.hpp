#pragma once

#include "Box/Box.hpp"
#include "Grid/Grid.hpp"
#include "Player/Player.hpp"
#include "raylib.h"
#include <filesystem>
#include <vector>

namespace fs = std::filesystem;
enum class Move { UP, DOWN, LEFT, RIGHT };

struct Pos {
  int row;
  int col;
};

struct BoxSnapshot {
  int row;
  int col;
};

struct LevelSnapshot {
  int playerRow;
  int playerCol;
  FACING playerFacing;
  std::vector<BoxSnapshot> boxes;
  int moveCount;
};

class Level {
  std::string name;
  Player activePlayer;
  Crateful::Grid levelGrid;
  std::vector<Box> boxEntities;
  inline static Texture2D gameTexture;
  inline static Texture2D containerTexture;
  inline static Texture2D wallTexture;
  inline static Texture2D floorTexture;
  int onTarget{0};
  int moveCount{0};
  std::vector<LevelSnapshot> undoHistory;

public:
  Level(std::string name, Player player, Crateful::Grid grid,
        std::vector<Box> boxes)
      : name(std::move(name)), activePlayer(std::move(player)),
        levelGrid(std::move(grid)), boxEntities(std::move(boxes)) {}
  bool isCompleted();
  const std::string& getName() const { return name; }
  int getMoves() const { return moveCount; }
  bool canUndo() const { return !undoHistory.empty(); }
  int getUndoCount() const { return static_cast<int>(undoHistory.size()); }
  bool undo();
  void tryMove(int row, int col);
  void reset();
  static Level loadLevel(fs::path filepath);
  void saveLevel(fs::path savepath);
  void draw();
  void update();
  void adjustToWindowSize();
  void setLevelTextures(Texture2D t) {gameTexture = t;}
};