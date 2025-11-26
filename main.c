#include "raylib.h"
#include "object.h"
#include "math.h"

const int sizeFactor = 100;
const int width = 800;
const int  height = 600;
const float radius = 200;

void displayObject(Object *obj )
{
  DrawRectangle(obj->pos.x,obj->pos.y,obj->width,obj->height,RED);
}

int main(void)
{
  // [[Initalization]]
  InitWindow(width, height, "Evolution Explained" );
  SetTargetFPS(60);
  float time = 0;
  float dt = 0.1;
  Object box =  createObject(
    (vec2){
      .x = (float)width/2,
      .y = (float)height/2}

    ,20, 10);
  Ground earth = {
    .pos = (vec2){
        .x  = 0,
        .y  = height - 50
    },
    .width  = width,
    .height = 50,
  };
  addGround(&box,&earth);

  Force gravity = {
    .vec = (vec2){
      .x = 0.0,
      .y = 9.8
    },
    .type = "Persistent",
  };

  float windStrength = 20.0f * sinf(time * 20.0f);
  Force wind = {
    .vec = (vec2){
      .x = windStrength,
      .y = 0
    },

   .type = "Persistent",
  };

  addForce(&box,gravity);
  addForce(&box,wind);

  // [[Game loop]]
  while (!WindowShouldClose()) {
    BeginDrawing();
      ClearBackground(BLACK);
    
     // show groud
     DrawRectangleLines(earth.pos.x,earth.pos.y,earth.width,earth.height,WHITE);
    // debuging showing net forces
      DrawLine( box.pos.x + (float) box.width/2,
                box.pos.y + (float)box.height/2,
                box.pos.x + (float)box.width/2 + box.acc.x*50,
                box.pos.y + (float)box.height/2 + box.acc.y*50,
             BLUE);

      displayObject(&box);
    EndDrawing();

    time += dt*100;
    move(&box, dt);
  }

  CloseWindow();
}
