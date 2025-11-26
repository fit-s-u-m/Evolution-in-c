#include "object.h"
#include "stdlib.h"

typedef struct StaticObject {
    vec2 pos;
    int width, height;
} StaticObject;

typedef struct Scene {
    Object **objects;
    StaticObject **staticObjects;
    int staticObjectCount;
    int objectCount;
} Scene;



void addObjectToScene(Scene *scene,Object *obj);
void addStaticObjectToScene(Scene *scene, StaticObject *obj);
void objectCollisionDetection(Scene *scene,float delta);
