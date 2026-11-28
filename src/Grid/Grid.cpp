#include "Grid.hpp"
#include "raylib.h"

constexpr Rectangle floorTile = {42, 518, 92, 89};
constexpr Rectangle hazardOutline = {1962, 520, 169, 179};

void Crateful::Grid::drawCentered(Color c) {
  float startX = (GetScreenWidth() - m * offset) / 2.0f;
  float startY = (GetScreenHeight() - n * offset) / 2.0f;
  // Vertical lines
  for (int i = 0; i <= m; i++) {
    float x = startX + i * offset;
    DrawLine(x, 0, x, GetScreenHeight(), c);
  }
  // Horizontal lines
  for (int j = 0; j <= n; j++) {
    float y = startY + j * offset;
    DrawLine(0, y, GetScreenWidth(), y, c);
  }
}

void Crateful::Grid::drawTopLeft(Color c) {
  int current = 0;
  for (int i = 0; i <= m; i++) {
    DrawLine(current, 0, current, GetScreenHeight(), c);
    current += offset;
  }

  int current_y = 0;
  for (int j = 0; j <= n; j++) {
    DrawLine(0, current_y, GetScreenWidth(), current_y, c);
    current_y += offset;
  }
}

void Crateful::Grid::drawTopRight(Color c) {
  int current = GetScreenWidth();
  for (int i = 0; i <= m; i++) {
    DrawLine(current, 0, current, GetScreenHeight(), c);
    current -= offset;
  }

  int current_y = 0;
  for (int j = 0; j <= n; j++) {
    DrawLine(0, current_y, GetScreenWidth(), current_y, c);
    current_y += offset;
  }
}

void Crateful::Grid::drawBottomLeft(Color c) {
  int current = 0;
  for (int i = 0; i <= m; i++) {
    DrawLine(current, 0, current, GetScreenHeight(), c);
    current += offset;
  }

  int current_y = GetScreenHeight();
  for (int j = 0; j <= n; j++) {
    DrawLine(0, current_y, GetScreenWidth(), current_y, c);
    current_y -= offset;
  }
}

void Crateful::Grid::drawBottomRight(Color c) {
  int current = GetScreenWidth();
  for (int i = 0; i <= m; i++) {
    DrawLine(current, 0, current, GetScreenHeight(), c);
    current -= offset;
  }

  int current_y = GetScreenHeight();
  for (int j = 0; j <= n; j++) {
    DrawLine(0, current_y, GetScreenWidth(), current_y, c);
    current_y -= offset;
  }
}

void Crateful::Grid::drawDebug(Color c) {
  switch (gridalignment) {
  case ALIGNMENT::TOPLEFT:
    drawTopLeft(c);
    break;
  case ALIGNMENT::TOPRIGHT:
    drawTopRight(c);
    break;
  case ALIGNMENT::CENTER:
    drawCentered(c);
    break;
  case ALIGNMENT::BOTTOMLEFT:
    drawBottomLeft(c);
    break;
  case ALIGNMENT::BOTTOMRIGHT:
    drawBottomRight(c);
    break;
  }
}

Crateful::Grid Crateful::Grid::createFull(int offset) {
  Grid g(GetScreenWidth() / offset, GetScreenHeight() / offset);
  g.setOffset(offset);
  return g;
}

Vector2 Crateful::Grid::getScreenCordinate(int row, int col) const {
  float startX = 0.0f;
  float startY = 0.0f;

  switch (gridalignment) {
  case ALIGNMENT::TOPLEFT:
    startX = 0.0f;
    startY = 0.0f;
    break;
  case ALIGNMENT::TOPRIGHT:
    startX = static_cast<float>(GetScreenWidth() - m * offset);
    startY = 0.0f;
    break;
  case ALIGNMENT::CENTER:
    startX = (GetScreenWidth() - m * offset) / 2.0f;
    startY = (GetScreenHeight() - n * offset) / 2.0f;
    break;
  case ALIGNMENT::BOTTOMLEFT:
    startX = 0.0f;
    startY = static_cast<float>(GetScreenHeight() - n * offset);
    break;
  case ALIGNMENT::BOTTOMRIGHT:
    startX = static_cast<float>(GetScreenWidth() - m * offset);
    startY = static_cast<float>(GetScreenHeight() - n * offset);
    break;
  }

  return Vector2{startX + col * offset, startY + row * offset};
}

void Crateful::Grid::setCell(int row, int col, CellType type) {
  Cells[row][col] = type;
}
void Crateful::Grid::drawCell(int row, int col, CellType type) {
  Vector2 cellPos = getScreenCordinate(row, col);
  Rectangle dest = { cellPos.x, cellPos.y, static_cast<float>(offset), static_cast<float>(offset) };

  switch (type) {
  case CellType::EMPTY: {
    break;
  }
  case CellType::FLOOR: {
    if (floorTexture.id > 0) {
      constexpr Rectangle floorSrc = {0.0f, 1.0f, 32.0f, 32.0f};
      DrawTexturePro(floorTexture, floorSrc, dest, Vector2{0.0f, 0.0f}, 0.0f, WHITE);
    } else {
      Color floorColor = Color{65, 65, 77, 255};
      Color borderColor = Color{50, 50, 62, 255};
      float borderThick = 2.0f;
      DrawRectangle(cellPos.x, cellPos.y, offset, offset, floorColor);
      DrawRectangleLinesEx(dest, borderThick, borderColor);
    }
    break;
  }
  case CellType::WALL: {
    if (wallTexture.id > 0) {
      constexpr Rectangle wallSrc = {0.0f, 64.0f, 64.0f, 64.0f};
      DrawTexturePro(wallTexture, wallSrc, dest, Vector2{0.0f, 0.0f}, 0.0f, WHITE);
    } else {
      Color wallColor = Color{118, 120, 134, 255};
      DrawRectangle(cellPos.x, cellPos.y, offset, offset, wallColor);
    }
    break;
  }
  case CellType::TARGET: {
    if (floorTexture.id > 0) {
      constexpr Rectangle floorSrc = {0.0f, 1.0f, 32.0f, 32.0f};
      DrawTexturePro(floorTexture, floorSrc, dest, Vector2{0.0f, 0.0f}, 0.0f, WHITE);
    } else {
      Color floorColor = Color{65, 65, 77, 255};
      Color borderColor = Color{50, 50, 62, 255};
      float borderThick = std::max(2.0f, offset * 0.055f);
      DrawRectangle(cellPos.x, cellPos.y, offset, offset, floorColor);
      DrawRectangleLinesEx(dest, borderThick, borderColor);
    }

    if (cellsTexture.id > 0) {
      DrawTexturePro(cellsTexture, hazardOutline, dest, Vector2{0.0f, 0.0f}, 0.0f, WHITE);
    } else {
      DrawRectangle(cellPos.x, cellPos.y, offset, offset, GREEN);
    }
    break;
  }
  case CellType::BOX: {
    DrawRectangle(cellPos.x, cellPos.y, offset, offset, GOLD);
    break;
  }
  }
}
void Crateful::Grid::setGrid(
    const std::vector<std::vector<CellType>> &gridcells) {
  Cells = gridcells;
  n = Cells.size();
  if (n > 0)
    m = Cells[0].size();
}
void Crateful::Grid::drawGrid() {
  for (int i{}; i < Cells.size(); ++i) {
    for (int j{}; j < Cells[i].size(); ++j) {
      drawCell(i, j, Cells[i][j]);
    }
  }
}

bool Crateful::Grid::requestMove(int fromRow, int fromCol, int toRow,
                                 int toCol) {
  if (toRow < 0 || toRow >= n || toCol < 0 || toCol >= m) {
    return false;
  }
  if (Cells[toRow][toCol] == CellType::WALL || Cells[toRow][toCol] == CellType::EMPTY) {
    return false;
  }
  return true;
}

bool Crateful::Grid::isTarget(int row, int col)
{
  return Cells[row][col] == CellType::TARGET;
}