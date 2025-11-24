#include "raylib.h"

const int sizeFactor = 100;
const int width = 800;
const int  height = 600;
const float radius = 200;

int main(void)
{
  // [[Initalization]]
  InitWindow(width, height, "Evolution Explained" );
  SetTargetFPS(60);
  int x = radius;
  int muti= 1;

  // [[Game loop]]
  while (!WindowShouldClose()) {

    BeginDrawing();
      ClearBackground(BLACK);
      DrawCircle(x,height/2,radius,WHITE);
    EndDrawing();

    x+= muti;

    // change direction when hit a wal
    if(x > width - radius)
      muti = -1;
    if(x < radius)
      muti = 1;
  }

  CloseWindow();
}
