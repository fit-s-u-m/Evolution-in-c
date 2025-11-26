#include "stdbool.h"
typedef struct vec2{
  float x;
  float y;
} vec2;

// maths
vec2 add(vec2 v1,vec2 v2);
vec2 sub(vec2 v1,vec2 v2);
vec2 cross(vec2 v1,vec2 v2);
float dot(vec2 v1,vec2 v2);
vec2 muliLinear(vec2 v1,vec2 v2);
vec2 seclarMulit(vec2 v, float scalar);
bool areVecsEq(vec2 v1, vec2 v2);
bool areVecsGEq(vec2 v1, vec2 v2);
bool areVecsLEq(vec2 v1, vec2 v2);
