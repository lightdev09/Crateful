#pragma once

#include "Grid/Grid.hpp"
#include "raylib.h"
#include <functional>
namespace Crateful {
class Grid;
};
enum class FACING {FRONT, BACK, LEFT, RIGHT};
class Player {
  int row;
  int col;
  int width;
  int height;
  FACING playerfacing = FACING::FRONT;
  Texture2D playerSprite;
  std::function<bool(int fromRow, int fromCol, int toRow, int toCol)> canMove;

public:
  Player(int x, int y, int w = 25, int h = 25) : row(x), col(y), width(w), height(h) {}
  int getRow() const { return row; }
  int getCol() const { return col; }
  void setRow(int r) { row = r; }
  void setCol(int c) { col = c; }
  FACING getFacing() const { return playerfacing; }
  void setFacing(FACING f) { playerfacing = f; }
  void setTexture(Texture2D tex) {playerSprite = tex;}
  int getWidth() const { return width; }
  int getHeight() const { return height; }
  void setSize(int w, int h) { width = w; height = h; }
  void setWidth(int w) { width = w; }
  void setHeight(int h) { height = h; }
  void setCallback(
      std::function<bool(int fromRow, int fromCol, int toRow, int toCol)>
          callback) {
    canMove = callback;
  };
  void drawPlayer(Vector2 pos);
  void moveUp();
  void moveDown();
  void moveRight();
  void moveLeft();
  void update(const Crateful::Grid &grid);
};