#include "object.h"
#include "string.h"
#include "stdio.h"

// const int MAX_FORCES = 5;
object createObject(vec2 pos, int width, int hight){
  object obj;
  obj.pos = pos;
  obj.width = width;
  obj.height = hight;
  obj.forceCount = 0;
  return obj;
}

void addForce(object *obj, force force){
  int size = obj-> forceCount;
  if(size > MAX_FORCES ){
    printf("number of forces excided");
    return;
  }
  obj->forces[size] = force;
  obj->forceCount = size + 1;
}
void addGround(object *obj,ground *ground){
  obj->ground = ground;
}
void applyForces (object *obj,char type[] ){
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

void move(object *obj,float delta){
  applyForces(obj,"Persistant");
  obj->vel = add(
        obj->vel, 
        seclarMulit(obj->acc, delta )
  );
  obj->pos = add(
        obj->pos, 
        seclarMulit(obj->vel, delta )
  );
}
