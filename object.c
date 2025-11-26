#include "object.h"
#include "string.h"
#include "stdio.h"

Object createObject(vec2 pos, int width, int height)
{
    Object obj;
    obj.pos      = pos;
    obj.width    = width;
    obj.height   = height;

    obj.vel      = (vec2){0, 0};
    obj.acc      = (vec2){0, 0};
    obj.mass     = 1.0f;

    obj.ground   = NULL;
    obj.forceCount = 0;

    return obj;
}

void addForce(Object *obj, Force force)
{
  int size = obj-> forceCount;
  if(size >= MAX_FORCES ){
    printf("number of forces excided");
    return;
  }
  obj->forces[size] = force;
  obj->forceCount = size + 1;
}
void addGround(Object *obj,Ground *ground)
{
  obj->ground = ground;
}
void applyForces (Object *obj,char type[] )
{
  int  size = obj->forceCount;
  for(int i = 0; i<size; i++){
    if(strcmp( obj->forces[i].type ,type) == 0){ // if it is a force like gravity)
      obj -> acc = add(
        obj -> acc,
        seclarMulit(obj->forces[i].vec, 1.0/obj->mass )
      );
    }
  }
}
bool isCollisionWithGround(Object *obj, vec2 nextPos)
{
    if (!obj->ground) return false;

    Ground *g = obj->ground;

    bool separated =
        nextPos.x + obj->width  < g->pos.x ||        // left of ground
        nextPos.x > g->pos.x + g->width ||           // right of ground
        nextPos.y + obj->height < g->pos.y ||        // above ground
        nextPos.y > g->pos.y + g->height;            // below ground

    return !separated;   // If NOT separated → they overlap
}


void move(Object *obj,float delta)
{
  obj->acc = (vec2){0, 0}; // reset acc

  applyForces(obj,"Persistent");

  obj->vel = add( obj->vel, seclarMulit(obj->acc, delta ));

  vec2 nextPos = add( obj->pos, seclarMulit(obj->vel, delta ));

  printf("is collision %b x: %f y:%f \n",!isCollisionWithGround(obj,nextPos), nextPos.x,nextPos.y);
  if(!isCollisionWithGround(obj,nextPos))
      obj->pos =  nextPos;
  else{
    obj->vel = (vec2){0,0};
  }
}

