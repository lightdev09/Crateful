#pragma once

#include "raylib.h"
#include <vector>
enum class ALIGNMENT { TOPLEFT, TOPRIGHT, CENTER, BOTTOMLEFT, BOTTOMRIGHT };
enum class CellType { EMPTY, FLOOR, BOX, WALL, TARGET };
namespace Crateful {
class Grid {
  int m{10};
  int n;
  int offset{10};
  Texture2D cellsTexture;
  Texture2D wallTexture{};
  Texture2D floorTexture{};
  ALIGNMENT gridalignment = ALIGNMENT::CENTER;
  std::vector<std::vector<CellType>> Cells;

public:
  Grid(int m, int n, int offset = 10)
      : m(m), n(n), offset(offset),
        Cells(n, std::vector<CellType>(m, CellType::EMPTY)) {}

  void drawDebug(Color c = RED);
  void drawCentered(Color c);
  void drawTopLeft(Color c);
  void drawTopRight(Color c);
  void drawBottomLeft(Color c);
  void drawBottomRight(Color c);

  void setOffset(int x) { offset = x; }
  void setTexture(Texture2D texture) {cellsTexture = texture;}
  void setWallTexture(Texture2D texture) { wallTexture = texture; }
  void setFloorTexture(Texture2D texture) { floorTexture = texture; }
  int getOffset() const { return offset; }
  int getCols() const { return m; }
  int getRows() const { return n; }
  void setAlignment(ALIGNMENT a) { gridalignment = a; }
  ALIGNMENT getAlignment() const { return gridalignment; }
  static Grid createFull(int offset = 10);
  Vector2 getScreenCordinate(int row, int col) const;
  void setCell(int row, int col, CellType type);
  CellType getCell(int row, int col) const { return Cells[row][col]; }
  void setGrid(const std::vector<std::vector<CellType>> &gridcells);
  void drawCell(int row, int col, CellType type);
  void drawGrid();
  bool requestMove(int fromRow, int fromCol, int toRow, int toCol);
  bool isTarget(int row, int col);
};

} // namespace Crateful
