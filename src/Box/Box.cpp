#include "Box.hpp"

constexpr Rectangle orangeContainer = {26.0f, 21.0f, 190.0f, 198.0f};
constexpr Rectangle redContainer    = {265.0f, 21.0f, 190.0f, 198.0f};
constexpr Rectangle blueContainer   = {503.0f, 21.0f, 190.0f, 198.0f};

Box::Box(int r, int c, int s) : row(r), col(c), size(s) {
  // Randomly select one container color at initialization
  color = static_cast<ContainerColor>(GetRandomValue(0, 2));
}

void Box::moveTo(int newRow, int newCol) {
  row = newRow;
  col = newCol;
}

void Box::draw(Vector2 screenPos, int s) {
  float drawSize = static_cast<float>((s > 0) ? s : size);

  if (boxTexture.id > 0) {
    Rectangle sourceRec = orangeContainer;
    switch (color) {
      case ContainerColor::CONTAINER_ORANGE:
        sourceRec = orangeContainer;
        break;
      case ContainerColor::CONTAINER_RED:
        sourceRec = redContainer;
        break;
      case ContainerColor::CONTAINER_BLUE:
        sourceRec = blueContainer;
        break;
    }

    float boxWidth = drawSize * 0.75f;
    float aspect = sourceRec.width / sourceRec.height;
    float boxHeight = boxWidth / aspect;

    float drawX = screenPos.x + (drawSize - boxWidth) / 2.0f;
    float drawY = screenPos.y + (drawSize - boxHeight) / 2.0f;

    Rectangle dest = { drawX, drawY, boxWidth, boxHeight };
    DrawTexturePro(boxTexture, sourceRec, dest, Vector2{0.0f, 0.0f}, 0.0f, WHITE);
  } else {
    DrawRectangle(static_cast<int>(screenPos.x), static_cast<int>(screenPos.y),
                  static_cast<int>(drawSize), static_cast<int>(drawSize), GOLD);
  }
}