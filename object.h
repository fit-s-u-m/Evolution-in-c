#include "vec.h"

const int MAX_FORCES = 5;
typedef struct Force{
  vec2 vec;
  char type [10]; // Persistent | Instant
}force;

typedef struct Ground {
    float x, y;
    int width, height;
} ground;
typedef struct Object{
  vec2 pos;
  vec2 vel;
  vec2 acc;
  float mass;
  force forces[MAX_FORCES];
  int forceCount ;

  int width, height;
  struct Ground *ground; // floor
} object;


object createObject(vec2 pos, int width, int hight);

// action on obj
void addForce(object *obj,force force);
void addGround(object *obj,ground *ground);
void move(object *obj,float delta);
