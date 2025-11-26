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

    obj.forceCount = 0;
    obj.damp = 0.7f;

    return obj;
}

void addForce(Object *obj, Force *force)
{
  int size = obj-> forceCount;
  if(size >= MAX_FORCES ){
    printf("number of forces excided");
    return;
  }
  obj->forces[size] = force;
  obj->forceCount = size + 1;
}
void applyForces (Object *obj,char type[] )
{
  int  size = obj->forceCount;
  for(int i = 0; i<size; i++){
    if(strcmp( obj->forces[i]->type ,type) == 0){ // if it is a force like gravity)
      obj -> acc = add(
        obj -> acc,
        seclarMulit(obj->forces[i]->vec, 1.0/obj->mass )
      );
    }
  }
}


void move(Object *obj,float delta)
{
  obj->acc = (vec2){0, 0}; // reset acc

  applyForces(obj,"Persistent");

  obj->vel = add( obj->vel, seclarMulit(obj->acc, delta ));

  vec2 nextPos = add( obj->pos, seclarMulit(obj->vel, delta ));
  obj->pos =  nextPos;

}

