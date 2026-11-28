#pragma once
#include "raylib.h"

enum class ContainerColor {
    CONTAINER_ORANGE,
    CONTAINER_RED,
    CONTAINER_BLUE
};

class Box {
    int row;
    int col;
    int size{40};
    ContainerColor color{ContainerColor::CONTAINER_ORANGE};
    Texture2D boxTexture{};
    bool onTargetBefore{false};

public:
    Box(int r, int c, int s = 40);

    int getRow() const { return row; }
    int getCol() const { return col; }
    int getSize() const { return size; }
    ContainerColor getColor() const { return color; }

    void setRow(int r) { row = r; }
    void setCol(int c) { col = c; }
    void setSize(int s) { size = s; }
    void setColor(ContainerColor c) { color = c; }
    void setTexture(Texture2D t) { boxTexture = t; }

    void moveTo(int newRow, int newCol); 
    void setOntargetBefore(bool val) { onTargetBefore = val; }
    bool getOntargetbefore() { return onTargetBefore; }
    void draw(Vector2 screenPos, int s = -1);
};