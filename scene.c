#include "scene.h"
#include "stdio.h"


void addObjectToScene(Scene *scene, Object *obj)
{
    // Simple dynamic array expansion (realloc)
    scene->objects = realloc(scene->objects, (scene->objectCount + 1) * sizeof(Object*));
    scene->objects[scene->objectCount] = obj;
    scene->objectCount++;
}
void addStaticObjectToScene(Scene *scene, StaticObject *obj)
{
    // Simple dynamic array expansion (realloc)
    scene->staticObjects = realloc(scene->staticObjects, (scene->staticObjectCount + 1) * sizeof(StaticObject*));
    scene->staticObjects[scene->staticObjectCount] = obj;
    scene->staticObjectCount++;
}

bool isColliding(Object *a, Object *b)
{
    return !(a->pos.x + a->width  < b->pos.x ||  // a is left of b
             a->pos.x > b->pos.x + b->width ||  // a is right of b
             a->pos.y + a->height < b->pos.y || // a is above b
             a->pos.y > b->pos.y + b->height);  // a is below b
}
bool isCollisionWithGround(Object *obj, StaticObject *g ,vec2 nextPos)
{
    if (!g) return false;

    bool separated =
        nextPos.x + obj->width  < g->pos.x ||        // left of ground
        nextPos.x > g->pos.x + g->width ||           // right of ground
        nextPos.y + obj->height < g->pos.y ||        // above ground
        nextPos.y > g->pos.y + g->height;            // below ground

    return !separated;   // If NOT separated → they overlap
}

void objectCollisionDetection(Scene *scene,float delta) {
    for(int i = 0; i < scene->objectCount; i++) {
        Object *objA = scene->objects[i];

        vec2 objAnextPos = add( objA->pos, seclarMulit(objA->vel, delta ));
        vec2 objAnextXPos = {objAnextPos.x, objA->pos.y};
        vec2 objAnextYPos = {objA->pos.x,objAnextPos.y};

        //  check for each objects
        for(int j = i + 1; j < scene->objectCount; j++) {
            Object *objB = scene->objects[j];
            vec2 objBnextPos = add( objB->pos, seclarMulit(objB->vel, delta ));
            vec2 objBnextXPos = {objBnextPos.x, objB->pos.y};
            vec2 objBnextYPos = { objB->pos.x,objBnextPos.y};

            if(objB == objA) continue;
            if( 
                 (objAnextPos.x <  objBnextPos.x  &&    objAnextPos.x + objA->width < objBnextPos.x)
              || (objBnextPos.x <  objAnextPos.x  &&    objBnextPos.x + objB->width < objAnextPos.x) 
              ){
                objA->pos.x =  objAnextXPos.x;
                objB->pos.x =  objBnextXPos.x;
              }
            else{
                objA->vel.x = -objA->vel.x * objA->damp;
                objB->vel.x = -objB->vel.x * objB->damp;
            }
            if( 
                 (objAnextPos.y <  objBnextPos.y  &&    objAnextPos.y + objA->height < objBnextPos.y)
              || (objBnextPos.y <  objAnextPos.y  &&    objBnextPos.y + objB->height < objAnextPos.y) 
              ){
                objA->pos.y =  objAnextYPos.y;
                objB->pos.y =  objBnextYPos.y;
            }
            else{
                objA->vel.y = -objA->vel.y * objA->damp;
                objB->vel.y = -objB->vel.y * objB->damp;
            }
        }
        for(int j = 0; j < scene->staticObjectCount; j++) {

          // check with static objects
          StaticObject *staticObj = scene->staticObjects[j];

          if(!isCollisionWithGround(objA,staticObj,objAnextXPos))
            objA->pos.x =  objAnextXPos.x;
          else
            objA->vel.x = -objA->vel.x * objA->damp;

          if(!isCollisionWithGround(objA,staticObj,objAnextYPos))
           objA->pos.y =  objAnextYPos.y;
          else
            objA->vel.y = -objA->vel.y * objA->damp;

        }

    }

}

