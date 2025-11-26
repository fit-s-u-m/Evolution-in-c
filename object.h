#include "vec.h"

#define MAX_FORCES 5

typedef struct Force{
  vec2 vec;
  char type [20]; // Persistent | Instant
}Force;

typedef struct Object{
  vec2 pos;
  vec2 vel;
  vec2 acc;
  float damp; // dumping factor
  float mass;
  Force *forces[MAX_FORCES];
  int forceCount ;

  int width, height;
} Object;


Object createObject(vec2 pos, int width, int height);

// action on obj
void addForce(Object *obj,Force *force);
void move(Object *obj,float delta);
