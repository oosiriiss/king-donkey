
#ifndef DONKEY_KONG_COLLISION_H
#define DONKEY_KONG_COLLISION_H
#include "util/geometry.h"
#include "util/Array.h"

#define NO_COLLISION ((Collision) {(dPoint){0,0},(Vector2D){0,0},-1,0})


typedef struct Collision_t {
	dPoint point;
	Vector2D collisionNormal;
	float collisionRatio;
	char isCollision;
} Collision;

typedef struct CollidedRect_t{
	int originalIndex;
    EntityRect* rect;
    float ratio;
	Vector2D collisionNormal;
}CollidedRect;
typedef struct CollidedRectArray_t{
	CollidedRect *collidedRects;
	size_t usedElements;
	size_t capacity;
}CollidedRectArray;
typedef struct {
	int originalIndex;
	EntityRect *entityRectPtr;
} FilteredRect;
typedef struct FilteredRectArray_t{
	FilteredRect *filteredRects;
	size_t usedElements;
	size_t capacity;
}FilteredRectArray;

CollidedRectArray checkCollisions(const EntityRect *hitbox, const EntityRectArray *entityRects, Vector2D velocity,
                      double deltaTime);
Collision areRectsCollided(const EntityRect *rect, const EntityRect *target,Vector2D velocity,double deltaTime);

Collision rayRectCollision(Vector2D rayPos,  Vector2D rayDirection, const EntityRect * target );

int compCollidedRects(const void *a, const void *b);
int AABBCollision(const EntityRect *rect, const EntityRect *target);


CollidedRectArray collidedRectArrayCreate();
int collidedRectArrayPush(CollidedRectArray *array, CollidedRect element);
void destroyCollidedRectArray(CollidedRectArray *array);


FilteredRectArray filteredRectsArrayCreate();
int filteredRectsArrayPush(FilteredRectArray *array, FilteredRect element);
void filteredRectArrayDestroy(FilteredRectArray *array);

#endif //DONKEY_KONG_COLLISION_H
