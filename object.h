#include "vec.h"

#define MAX_FORCES 5

typedef struct Force{
  vec2 vec;
  char type [20]; // Persistent | Instant
}Force;

typedef struct Ground {
    vec2 pos;
    int width, height;
} Ground;
typedef struct Object{
  vec2 pos;
  vec2 vel;
  vec2 acc;
  float mass;
  Force forces[MAX_FORCES];
  int forceCount ;

  int width, height;
  struct Ground *ground; // floor
} Object;


Object createObject(vec2 pos, int width, int height);

// action on obj
void addForce(Object *obj,Force force);
void addGround(Object *obj,Ground *ground);
void move(Object *obj,float delta);
