#include "raylib.h"
#include "math.h"
#include "stdio.h"
#include "scene.h" // object.h is here

const int sizeFactor = 100;
const int width = 800;
const int  height = 600;
const float radius = 200;

void displayObject(Object *obj)
{
  DrawRectangle(obj->pos.x,obj->pos.y,obj->width,obj->height,RED);
}

int main(void)
{
  // [[Initalization]]
  InitWindow(width, height, "Evolution Explained" );
  // SetTargetFPS(60);
  float time = 0;
  float dt = GetFrameTime();

  Scene scene = {
    .objects = NULL,
    .objectCount = 0,
    .staticObjects = NULL,
    .staticObjectCount = 0,
  };



  Object box =  createObject(
    (vec2){
      .x = (float)width/2,
      .y = (float)height/2}

    ,20, 10);
  Object box2 =  createObject(
    (vec2){
      .x = (float)width/2 + 50,
      .y = (float)height/2}

    ,20, 50);
  box2.mass = 1.1f;

  StaticObject earth = {
    .pos = (vec2){
        .x  = 0,
        .y  = height - 50
    },
    .width  = width,
    .height = 50,
  };

  StaticObject wallRight = {
    .pos = (vec2){
        .x  = width - 10,
        .y  = 0,
    },
    .width  = 10,
    .height = height,
  };
  StaticObject wallLeft = {
    .pos = (vec2){
        .x  = 10,
        .y  = 0
    },
    .width  = 10,
    .height = height,
  };

  addStaticObjectToScene(&scene,&earth);
  addStaticObjectToScene(&scene,&wallLeft);
  addStaticObjectToScene(&scene,&wallRight);
  addObjectToScene(&scene,&box);
  addObjectToScene(&scene,&box2);


  // addGround(&box,&earth);
  // addGround(&box2,&earth);

  Force gravity = {
    .vec = (vec2){
      .x = 0.0,
      .y = 99.8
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

  addForce(&box,&gravity);
  addForce(&box,&wind);

  // addForce(&box2,&gravity);
  // addForce(&box2,&wind);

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
      displayObject(&box2);
      for(int i=0; i<scene.objectCount; i++) {
        move(scene.objects[i], dt); // move each object
      }
    EndDrawing();


    objectCollisionDetection(&scene,dt); // handle collisions
    
    
    dt = GetFrameTime();
    time += dt;

    windStrength = 2.0f * sinf(time);
    wind.vec.x = windStrength;

  }

  CloseWindow();
}
