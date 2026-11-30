#include "Level.hpp"
#include "Box/Box.hpp"
#include "Grid/Grid.hpp"
#include "Player/Player.hpp"
#include "Reader/Reader.hpp"
#include "raylib.h"
#include <cstddef>
#include <cstdlib>
#include <iostream>
#include <string>
#include <vector>

namespace {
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
  return "assets/" + filename;
}
} // namespace

std::string trim(const std::string &str) {
  size_t first = str.find_first_not_of(" \t\r\n");
  if (first == std::string::npos)
    return "";
  size_t last = str.find_last_not_of(" \t\r\n");
  return str.substr(first, (last - first + 1));
}
void parseKeyValue(std::string source, std::string &key, std::string &value) {
    // expects something like name=Mia (trimmed)
  size_t eqPos = source.find("=");
  if (eqPos == std::string::npos) {
    std::cerr << "Could not find Equal\n";
    return;
  }
  key = trim(source.substr(0, eqPos));
  value = trim(source.substr(eqPos + 1));
}
std::vector<std::string> splitBlock(std::string source) {
  // expectes something like {1,1} or {name = "Shreak", info = "Shreak writes Shitty Code"}
  // returns [1,1], [name="Shreak", info="Shreak writes Shitty Code"]
  std::string ts = trim(source);
  std::vector<std::string> result;
  size_t openB = ts.find("{");
  size_t closeB = ts.find("}");
  if (openB == std::string::npos || closeB == std::string::npos) {
    return {};
  }
  std::string content = ts.substr(openB + 1, closeB - openB - 1);
  std::string currentToken;
  bool inParen = false;
  bool inQuote = false;

  for (char c : content) {
    if (c == '"') {
      inQuote = !inQuote;
      currentToken += c;
    } else if (c == '(' && !inQuote) {
      inParen = true;
      currentToken += c;
    } else if (c == ')' && !inQuote) {
      inParen = false;
      currentToken += c;
    } else if (c == ',' && !inParen && !inQuote) {
      result.push_back(currentToken);
      currentToken.clear();
    } else {
      currentToken += c;
    }
  }
  if (!currentToken.empty()) {
    result.push_back(currentToken);
  }
  return result;
}
std::string extractBlock(const std::string& source, const std::string& blockName) {
    size_t namePos = source.find(blockName);
    if (namePos == std::string::npos) return {};

    size_t openBrace = source.find('{', namePos);
    size_t closeBrace = source.find('}', openBrace);
    if (openBrace == std::string::npos || closeBrace == std::string::npos) return {};

    std::string content = source.substr(openBrace , closeBrace - openBrace +1);
    return content;
}

Level Level::loadLevel(fs::path filepath) {
  std::string source = Reader::Read(filepath);
  std::string name{};
  int row{};
  int col{};
  int offset{};
  Pos playerPos{};
  size_t pos{};
  std::vector<Pos> boxPos;
  std::vector<Pos> wallPos;
  std::vector<Pos> targetPos;

  // Level Metadata
  if ((pos = source.find("Level")) != std::string::npos) {
    // expecting something like Level{name=Level2,rows=10,col=9,offset=40,grid=full,align=center,}
    std::vector<std::string> block = splitBlock(extractBlock(source, "Level"));
    for (const auto& s : block) {
      std::string key;
      std::string value;
      parseKeyValue(s, key, value);
      if (key == "name") {
        name = value;
      }
      else if (key == "row" || key == "rows") {
        row = std::stoi(value);
      } else if (key == "col" || key == "cols") {
        col = std::stoi(value);
      } else if (key == "offset") {
        offset = std::stoi(value);
      }
    }
  }
  // Player Position 
  if ((pos = source.find("Player")) != std::string::npos) {
    // expecting something like Player{1,1}
    std::vector<std::string> block = splitBlock(extractBlock(source, "Player"));
    if (block.size() != 2) {
      std::cerr << "Player position contain " << block.size() << " number, needs 2\n";
    } else {
      playerPos = {std::stoi(block[0]), std::stoi(block[1])};
    }
  }
  // Boxes Position 
  std::string boxTag = (source.find("Boxes") != std::string::npos) ? "Boxes" : "boxes";
  if ((pos = source.find(boxTag)) != std::string::npos) {
    // expecting something like boxes{(2,3), (4,5)}
    std::vector<std::string> block = splitBlock(extractBlock(source, boxTag));
    for (const auto& s : block) {
      std::string ts = trim(s);
      if (ts.size() >= 5 && ts.front() == '(' && ts.back() == ')') {
        size_t comma = ts.find(',');
        if (comma != std::string::npos) {
          int r = std::stoi(trim(ts.substr(1, comma - 1)));
          int c = std::stoi(trim(ts.substr(comma + 1, ts.size() - comma - 2)));
          boxPos.push_back({r, c});
        }
      }
    }
  }
  // Walls Position 
  std::string wallTag = (source.find("Walls") != std::string::npos) ? "Walls" : "walls";
  if ((pos = source.find(wallTag)) != std::string::npos) {
    // expecting something like walls{(1,2), (3,4)}
    std::vector<std::string> block = splitBlock(extractBlock(source, wallTag));
    for (const auto& s : block) {
      std::string ts = trim(s);
      if (ts.size() >= 5 && ts.front() == '(' && ts.back() == ')') {
        size_t comma = ts.find(',');
        if (comma != std::string::npos) {
          int r = std::stoi(trim(ts.substr(1, comma - 1)));
          int c = std::stoi(trim(ts.substr(comma + 1, ts.size() - comma - 2)));
          wallPos.push_back({r, c});
        }
      }
    }
  }
  // Targets Position 
  std::string targetTag = (source.find("Targets") != std::string::npos) ? "Targets" : "targets";
  if ((pos = source.find(targetTag)) != std::string::npos) {
    // expecting something like targets{(1,2), (3,4)}
    std::vector<std::string> block = splitBlock(extractBlock(source, targetTag));
    for (const auto& s : block) {
      std::string ts = trim(s);
      if (ts.size() >= 5 && ts.front() == '(' && ts.back() == ')') {
        size_t comma = ts.find(',');
        if (comma != std::string::npos) {
          int r = std::stoi(trim(ts.substr(1, comma - 1)));
          int c = std::stoi(trim(ts.substr(comma + 1, ts.size() - comma - 2)));
          targetPos.push_back({r, c});
        }
      }
    }
  }

  std::string spritePath = resolveAssetPath("game_sprite.png");
  if (FileExists(spritePath.c_str())) {
    Image img = LoadImage(spritePath.c_str());
    //ImageColorTransparent(&img, Color{25, 26, 32, 255});
    gameTexture = LoadTextureFromImage(img);
    UnloadImage(img);
  }

  std::string containerPath = resolveAssetPath("container.png");
  if (FileExists(containerPath.c_str())) {
    containerTexture = LoadTexture(containerPath.c_str());
  }

  std::string wallPath = resolveAssetPath("bgwall@4x.png");
  if (FileExists(wallPath.c_str())) {
    wallTexture = LoadTexture(wallPath.c_str());
  }

  std::string floorPath = resolveAssetPath("floor.png");
  if (FileExists(floorPath.c_str())) {
    floorTexture = LoadTexture(floorPath.c_str());
  }
  
  Crateful::Grid levelgrid(col, row, offset);
  levelgrid.setTexture(gameTexture);
  levelgrid.setWallTexture(wallTexture);
  levelgrid.setFloorTexture(floorTexture);
  for (auto wp: wallPos) {
    levelgrid.setCell(wp.row, wp.col, CellType::WALL);
  }
  for (auto tp: targetPos) {
    levelgrid.setCell(tp.row, tp.col, CellType::TARGET);
  }

  // Flood-fill to mark playable interior room cells as FLOOR
  std::vector<std::pair<int, int>> floodQueue;
  floodQueue.push_back({playerPos.row, playerPos.col});
  for (const auto& bp : boxPos) {
    floodQueue.push_back({bp.row, bp.col});
  }
  for (const auto& tp : targetPos) {
    floodQueue.push_back({tp.row, tp.col});
  }

  std::vector<std::vector<bool>> visited(row, std::vector<bool>(col, false));
  int dr[] = {-1, 1, 0, 0};
  int dc[] = {0, 0, -1, 1};
  size_t queueHead = 0;

  while (queueHead < floodQueue.size()) {
    auto [currR, currC] = floodQueue[queueHead++];
    if (currR < 0 || currR >= row || currC < 0 || currC >= col) continue;
    if (visited[currR][currC]) continue;
    visited[currR][currC] = true;

    if (levelgrid.getCell(currR, currC) == CellType::WALL) continue;

    if (levelgrid.getCell(currR, currC) == CellType::EMPTY) {
      levelgrid.setCell(currR, currC, CellType::FLOOR);
    }

    for (int i = 0; i < 4; ++i) {
      int nr = currR + dr[i];
      int nc = currC + dc[i];
      if (nr >= 0 && nr < row && nc >= 0 && nc < col && !visited[nr][nc]) {
        if (levelgrid.getCell(nr, nc) != CellType::WALL) {
          floodQueue.push_back({nr, nc});
        }
      }
    }
  }
  Player p(playerPos.row, playerPos.col, offset, offset);
  p.setTexture(gameTexture);
  std::vector<Box>b;
  for (auto boxP : boxPos) {
    Box box(boxP.row, boxP.col);
    box.setTexture(containerTexture);
    b.push_back(box);
  }
  Level result(name, p, levelgrid, b);
  result.adjustToWindowSize();
  return result;

}

void Level::adjustToWindowSize() {
  int screenW = GetScreenWidth();
  int screenH = GetScreenHeight();

  int availableW = static_cast<int>(screenW * 0.9f);
  int availableH = static_cast<int>(screenH * 0.9f);

  if (levelGrid.getCols() > 0 && levelGrid.getRows() > 0) {
    int cellW = availableW / levelGrid.getCols();
    int cellH = availableH / levelGrid.getRows();
    int newOffset = std::min(cellW, cellH);
    if (newOffset < 10) newOffset = 10;

    levelGrid.setOffset(newOffset);
    activePlayer.setSize(newOffset, newOffset);
    for (auto &b : boxEntities) {
      b.setSize(newOffset);
    }
  }
}

void Level::draw() {
  ClearBackground(Color{32, 30, 41, 255});
  levelGrid.drawGrid();
  for (auto &box : boxEntities) {
    box.draw(levelGrid.getScreenCordinate(box.getRow(), box.getCol()), levelGrid.getOffset());
  }
  activePlayer.drawPlayer(levelGrid.getScreenCordinate(activePlayer.getRow(), activePlayer.getCol()));
}
// Warning: Shitty Code ahead
void Level::update() {
  if (IsWindowResized()) {
    adjustToWindowSize();
  }
  activePlayer.setCallback([this](int fromR, int fromC, int toR, int toC) {
    if (levelGrid.requestMove(fromR, fromC, toR, toC)) {
      Box* targetBox = nullptr;
      // is that a box ?
      for (auto& b : boxEntities) {
        if (b.getRow() == toR && b.getCol() == toC) {
          targetBox = &b;
          break;
        }
      }
      if (targetBox!= nullptr) {
        int pushR = toR + (toR - fromR);
        int pushC = toC + (toC - fromC);
        // ask the grid if i can move the box
        if (levelGrid.requestMove(toR, toC, pushR, pushC)) {
          // check if the pushed cell is another box
          for (const auto &b : boxEntities) {
            if (b.getRow() == pushR && b.getCol() == pushC) {
              return false;
            }
          }
          // Move the box
          targetBox->moveTo(pushR, pushC);
          return true;
        }
      } else {
        return true;
      }
    }
    return false;
  });

  // Snapshot
  LevelSnapshot preState;
  preState.playerRow = activePlayer.getRow();
  preState.playerCol = activePlayer.getCol();
  preState.playerFacing = activePlayer.getFacing();
  preState.moveCount = moveCount;
  preState.boxes.reserve(boxEntities.size());
  for (const auto& b : boxEntities) {
    preState.boxes.push_back({ b.getRow(), b.getCol() });
  }

  activePlayer.update(levelGrid);

  if (activePlayer.getRow() != preState.playerRow || activePlayer.getCol() != preState.playerCol) {
    undoHistory.push_back(preState);
    if (undoHistory.size() > 3) {
      undoHistory.erase(undoHistory.begin());
    }
    ++moveCount;
  }
  if (isCompleted()) {
    std::cout<<"You Won\n";
  }
}

bool Level::undo() {
  if (undoHistory.empty()) {
    return false;
  }
  LevelSnapshot last = undoHistory.back();
  undoHistory.pop_back();

  activePlayer.setRow(last.playerRow);
  activePlayer.setCol(last.playerCol);
  activePlayer.setFacing(last.playerFacing);

  for (size_t i = 0; i < last.boxes.size() && i < boxEntities.size(); ++i) {
    boxEntities[i].setRow(last.boxes[i].row);
    boxEntities[i].setCol(last.boxes[i].col);
  }

  moveCount = last.moveCount;
  return true;
}

bool Level::isCompleted() 
{ 
  if (boxEntities.empty()) return false;
  for (const auto& b : boxEntities) {
    if (!levelGrid.isTarget(b.getRow(), b.getCol())) {
      return false;
    }
  }
  return true;
}
void Level::reset() {}
void Level::saveLevel(fs::path savepath) {}
