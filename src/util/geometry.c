//
// Created by oosir on 04.01.2024.
//
#include "geometry.h"
#include "../constants.h"
#include <math.h>
#include <malloc.h>


Vector2D vec2d(float x, float y) {
	return (Vector2D) {x, y};
}

Vector2D vec2dAdd(Vector2D a, Vector2D b) {
	return (Vector2D) {a.x + b.x, a.y + b.y};
}

Vector2D vec2dSub(Vector2D a, Vector2D b) {
	return (Vector2D) {a.x - b.x, a.y - b.y};
}

Vector2D vec2dMul(Vector2D a, float b) {
	return (Vector2D) {a.x * b, a.y * b};
}

Vector2D vec2dMulVec2d(Vector2D a, Vector2D b) {
	return (Vector2D) {a.x * b.x, a.y * b.y};
}

Vector2D vec2dDivVec2d(Vector2D a, Vector2D b) {
	return (Vector2D) {a.x / b.x, a.y / b.y};
}

float vec2dDotProd(Vector2D a, Vector2D b) {
	return a.x * b.x + a.y * b.y;
}

float vec2dLen(Vector2D a) {
	return sqrt(a.x * a.x + a.y * a.y);
}

Vector2D vec2dNorm(Vector2D a) {
	float dist = vec2dLen(a);

	return vec2d(a.x / dist, a.y / dist);
}

SDL_Rect entityRectToSDL_Rect(EntityRect rect) {
	return (SDL_Rect) {
			(int) rect.x,
			(int) rect.y,
			(int) rect.width,
			(int) rect.height
	};
}

Point point(int x, int y) {
	return (Point) {x, y};
}

char sign(float x) {
	return x >= 0 ? 1 : -1;
}

int objectIsMoving(Vector2D velocity) {
	return velocity.x != 0 || velocity.y != 0;
}

float distanceBetweenEntities(EntityRect *f, EntityRect *s) {
	float l1 = fabs(f->x + f->width / 2 - s->x - s->width / 2);
	float l2 = fabs(f->y + f->height / 2 - s->y - s->height / 2);
	return sqrtf(l1 * l1 + l2 * l2);
}

EntityRectArray createEntityRectArray() {
	EntityRectArray array;
	array.capacity = 10;
	array.usedElements = 0;
	array.rects = malloc(sizeof(EntityRect) * array.capacity);
	return array;
}

int entityRectArrayPush(EntityRectArray *array, EntityRect element) {
	if (array->usedElements >= array->capacity) {
		void *mallocResult = realloc(array->rects, sizeof(EntityRect) * array->capacity * 2);
		if (mallocResult == NULL) {
			return 0;
		}
		array->capacity *= 2;
		array->rects = mallocResult;
	}
	array->rects[array->usedElements++] = element;
	return 1;
}

void destroyEntityRectArray(EntityRectArray *array) {
	free(array->rects);
}

EntityRectPtrArray entityRectPtrArrayCreate() {
	EntityRectPtrArray array;
	array.capacity = 10;
	array.usedElements = 0;
	array.rects = malloc(sizeof(EntityRect *) * array.capacity);
	return array;
}

int entityRectPtrArrayPush(EntityRectPtrArray *array, EntityRect *element) {
	if (array->usedElements >= array->capacity) {
		void *mallocResult = realloc(array->rects, sizeof(EntityRect *) * array->capacity * 2);
		if (mallocResult == NULL) {
			return 0;
		}
		array->capacity *= 2;
		array->rects = mallocResult;
	}
	array->rects[array->usedElements++] = element;
	return 1;
}

void destroyEntityRectPtrArray(EntityRectPtrArray *array) {
	free(array->rects);
}

int entityMovingOnTiltedPlatform(Vector2D collisionNormal, EntityRect hitbox, EntityRect platform) {
	if (collisionNormal.x == 0)
		return 0;
	if (hitbox.y < platform.y && hitbox.y + hitbox.height > platform.y &&
	    fabs(hitbox.y + hitbox.height - platform.y) < MAX_CLIMB_HEIGHT_DIFFERENCE)
		return 1;

	return 0;
}