#include "vec.h"

vec2 add(vec2 v1,vec2 v2)
{
  vec2 out;
  out.x = v1.x + v2.x;
  out.y = v1.y + v2.y;
  return out;
}
vec2 sub(vec2 v1,vec2 v2)
{
  vec2 out;
  out.x = v1.x - v2.x;
  out.y = v1.y - v2.y;
  return out;
}
vec2 cross(vec2 v1,vec2 v2)// TODO: not implemented
{
  vec2 out;
  return out;
}
float dot(vec2 v1,vec2 v2)
{
  return (v1.x*v2.x) + (v1.y*v2.y);
}
vec2 muliLinear(vec2 v1,vec2 v2)
{
  vec2 out;
  out.x = v1.x * v2.x;
  out.y = v1.y * v2.y;
  return out;
}
vec2 seclarMulit(vec2 v, float scalar)
{
  vec2 out;
  out.x = v.x * scalar;
  out.y = v.y * scalar;
  return out;
}
bool areVecsEq(vec2 v1, vec2 v2)
{
  bool isX = v1.x == v2.x;
  bool isY = v1.x == v2.x;
  return isX && isY;
}
bool areVecsGEq(vec2 v1, vec2 v2)
{
  bool isX = v1.x >= v2.x;
  bool isY = v1.x >= v2.x;
  return isX && isY;
}
bool areVecsLEq(vec2 v1, vec2 v2)
{
  bool isX = v1.x <= v2.x;
  bool isY = v1.x <= v2.x;
  return isX && isY;
}
