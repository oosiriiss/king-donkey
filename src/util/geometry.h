//
// Created by oosir on 04.01.2024.
//

#ifndef DONKEY_KONG_GEOMETRY_H
#define DONKEY_KONG_GEOMETRY_H
#include "SDL_rect.h"
typedef struct Vector_t {
	float x;
	float y;
} Vector2D;

Vector2D vec2d(float x, float y);

Vector2D vec2dAdd(Vector2D a, Vector2D b);

Vector2D vec2dSub(Vector2D a, Vector2D b);

Vector2D vec2dMulVec2d(Vector2D a, Vector2D b);

Vector2D vec2dMul(Vector2D a, float b);

Vector2D vec2dDivVec2d(Vector2D a, Vector2D b);

float vec2dDotProd(Vector2D a, Vector2D b);

float vec2dLen(Vector2D a);

Vector2D vec2dNorm(Vector2D a);

typedef struct point_t{
	int x;
	int y;
} Point;

Point point(int x, int y);

typedef struct dPoint_t {
	float x;
	float y;
} dPoint;
typedef struct EntityRect_t {
	double x;
	double y;
	double width;
	double height;
} EntityRect;

SDL_Rect entityRectToSDL_Rect(EntityRect rect);

typedef struct EntityRectArray_t {
	EntityRect* rects;
	size_t usedElements;
	size_t capacity;
} EntityRectArray;

typedef struct EntityRectPtrArray_t {
	EntityRect**rects;
	size_t usedElements;
	size_t capacity;
} EntityRectPtrArray;

EntityRectArray createEntityRectArray();
int entityRectArrayPush(EntityRectArray *array, EntityRect element);
void destroyEntityRectArray(EntityRectArray *array);

EntityRectPtrArray createEntityRectPtrArray();
int entityRectPtrArrayPush(EntityRectPtrArray *array, EntityRect *element);
void destroyEntityRectPtrArray(EntityRectPtrArray *array);

char sign(float x);
int objectIsMoving(Vector2D velocity);
float distanceBetweenEntities(EntityRect *f, EntityRect *s);

typedef enum HorizontalDirection_t {
	LEFT = -1,
	RIGHT = 1
} HorizontalDirection;

int entityMovingOnTiltedPlatform(Vector2D collisionNormal, EntityRect hitbox, EntityRect platform);
#endif //DONKEY_KONG_GEOMETRY_H
