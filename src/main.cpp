#include "Game/Game.hpp"
#include "raylib.h"

int main() {
  constexpr int screenWidth = 800;
  constexpr int screenHeight = 450;

  SetConfigFlags(FLAG_WINDOW_RESIZABLE);
  InitWindow(screenWidth, screenHeight, "Crateful");
  SetExitKey(KEY_NULL);
  SetTargetFPS(60);

  Game game;
  while (!WindowShouldClose()) {
    game.update();

    BeginDrawing();
    game.draw();
    EndDrawing();
  }

  CloseWindow();
  return 0;
}
