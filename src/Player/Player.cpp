#include "Player.hpp"
#include "Grid/Grid.hpp"
#include "raylib.h"

constexpr Rectangle front = {87, 18, 142, 216};
constexpr Rectangle right = {309, 18, 140, 216};
constexpr Rectangle back  = {516, 18, 147, 216};
constexpr Rectangle left  = {731, 18, 139, 216};

void Player::moveUp()
{
    int targetRow = row -1;
    int targetCol = col;
    if (canMove(row, col, targetRow, targetCol)) {
        row = targetRow;
    }
}
void Player::moveDown()
{   
    int targetRow = row +1;
    int targetCol = col;
    if (canMove(row, col, targetRow, targetCol)) {
        row = targetRow;
    }
}
void Player::moveRight()
{
    int targetRow = row ;
    int targetCol = col+1;
    if (canMove(row, col, targetRow, targetCol)) {
        col = targetCol;
    }
}
void Player::moveLeft()
{
    int targetRow = row;
    int targetCol = col-1;
    if (canMove(row, col, targetRow, targetCol)) {
        col = targetCol;
    }
}
void Player::drawPlayer(Vector2 pos)
{
    float x = pos.x;
    float y = pos.y;
    if (playerSprite.id > 0) {
        Rectangle source = front;
        switch (playerfacing) {
            case FACING::FRONT:
                source = front;
                break;
            case FACING::BACK:
                source = back;
                break;
            case FACING::LEFT:
                source = left;
                break;
            case FACING::RIGHT:
                source = right;
                break;
        }

        float aspect = source.width / source.height;
        float drawH = static_cast<float>(height);
        float drawW = drawH * aspect;
        float drawX = x + (static_cast<float>(width) - drawW) / 2.0f;
        float drawY = y;

        Rectangle dest = { drawX, drawY, drawW, drawH };
        DrawTexturePro(playerSprite, source, dest, Vector2{0.0f, 0.0f}, 0.0f, WHITE);
    } else {
        DrawRectangle(static_cast<int>(x), static_cast<int>(y), width, height, RED);
    }
}
void Player::update(const Crateful::Grid& grid)
{
    if (IsKeyPressed(KEY_W)) {
            playerfacing = FACING::BACK;
            moveUp();
        }
    else if (IsKeyPressed(KEY_S)) {
            playerfacing = FACING::FRONT;
            moveDown();
        }
    else if (IsKeyPressed(KEY_A)) {
            playerfacing = FACING::LEFT;
            moveLeft();
        }
    else if (IsKeyPressed(KEY_D)) {
            playerfacing = FACING::RIGHT;
            moveRight();
        }
}