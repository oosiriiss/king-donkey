#include "collision.h"
#include "SDL.h"
#include "stdlib.h"
#include "util/geometry.h"
#include "util/utils.h"
#include <math.h>

int compCollidedRects(const void *a, const void *b) {
  CollidedRect *x = (CollidedRect *)a;
  CollidedRect *y = (CollidedRect *)b;

  if (x->ratio > y->ratio)
    return 1;
  if (x->ratio < y->ratio)
    return -1;
  return 0;
}

void filterUnnecessaryRects(FilteredRectArray *filteredRects,
                            const EntityRectArray *const sourceRects,
                            const EntityRect *const hitbox,
                            const Vector2D velocity, double deltaTime) {

  float higherX, upperY, lowerX, lowerY;

  if (velocity.x > 0) {
    higherX = hitbox->x + velocity.x * deltaTime;
    lowerX = hitbox->x;
  } else {
    higherX = hitbox->x;
    lowerX = hitbox->x + velocity.x * deltaTime;
  }
  if (velocity.y > 0) {
    upperY = hitbox->y;
    lowerY = hitbox->y + velocity.y * deltaTime;
  } else {
    upperY = hitbox->y + velocity.y * deltaTime;
    lowerY = hitbox->y;
  }
  EntityRect areaToCheck = (EntityRect){
      .x = lowerX - hitbox->width / 2,
      .y = upperY - hitbox->height / 2,
      .width = higherX + 2 * hitbox->width - lowerX,
      .height = lowerY + 2 * hitbox->height - upperY,
  };
  int x = 0;
  for (int i = 0; i < sourceRects->usedElements; ++i) {
    EntityRect *cur = &sourceRects->rects[i];
    if (AABBCollision(cur, &areaToCheck)) {
      x += 1;
      FilteredRect filtered = {.originalIndex = i, .entityRectPtr = cur};
      filteredRectsArrayPush(filteredRects, filtered);
    }
  }
}

CollidedRectArray calculateCollidedRects(const EntityRect *rect,
                                         const FilteredRectArray *filteredRects,
                                         Vector2D velocity, double deltaTime) {
  CollidedRectArray collidedRects = collidedRectArrayCreate();
  for (int i = 0; i < filteredRects->usedElements; i++) {

    FilteredRect *filteredRect = &filteredRects->filteredRects[i];

    Collision col = areRectsCollided(rect, filteredRect->entityRectPtr,
                                     velocity, deltaTime);

    CollidedRect collidedRect = {.rect = filteredRect->entityRectPtr,
                                 .ratio = col.collisionRatio,
                                 .originalIndex = filteredRect->originalIndex,
                                 .collisionNormal = col.collisionNormal};

    if (col.isCollision) {
      collidedRectArrayPush(&collidedRects, collidedRect);
    }
  }

  qsort(collidedRects.collidedRects, collidedRects.usedElements,
        sizeof(CollidedRect), compCollidedRects);
  return collidedRects;
}

// -------------------
// @returns Array of CollideRect;
CollidedRectArray checkCollisions(const EntityRect *hitbox,
                                  const EntityRectArray *entityRects,
                                  Vector2D velocity, double deltaTime) {

  // removing unnecessary collision checks
  FilteredRectArray filteredRects = filteredRectsArrayCreate();

  filterUnnecessaryRects(&filteredRects, entityRects, hitbox, velocity,
                         deltaTime);

  CollidedRectArray collidedRects =
      calculateCollidedRects(hitbox, &filteredRects, velocity, deltaTime);

  filteredRectArrayDestroy(&filteredRects);

  return collidedRects;
}

Collision areRectsCollided(const EntityRect *const rect,
                           const EntityRect *const target,
                           const Vector2D velocity, double deltaTime) {
  if (velocity.x == 0 && velocity.y == 0) {
    return NO_COLLISION;
  }
  EntityRect expandedTarget = {
      .x = target->x - rect->width / 2,
      .y = target->y - rect->height / 2,
      .width = target->width + rect->width,
      .height = target->height + rect->height,
  };

  Collision rayCol = rayRectCollision(
      vec2d(rect->x + rect->width / 2, rect->y + rect->height / 2),
      vec2d(velocity.x * deltaTime, velocity.y * deltaTime), &expandedTarget);

  if (rayCol.isCollision && rayCol.collisionRatio >= 0.0f &&
      rayCol.collisionRatio < 1.0f) {
    return rayCol;
  }
  return NO_COLLISION;
}

Collision rayRectCollision(const Vector2D rayPos, const Vector2D rayDirection,
                           const EntityRect *const target) {

  // division cache
  Vector2D directionInverse =
      vec2d(1.0f / rayDirection.x, 1.0f / rayDirection.y);

  Vector2D nearPoint = vec2d((target->x - rayPos.x) * directionInverse.x,
                             (target->y - rayPos.y) * directionInverse.y);

  Vector2D farPoint =
      vec2d((target->x + target->width - rayPos.x) * directionInverse.x,
            (target->y + target->height - rayPos.y) * directionInverse.y);

  if (isnan(farPoint.x) || isnan(farPoint.y)) {
    return NO_COLLISION;
  }
  if (isnan(nearPoint.x) || isnan(nearPoint.y)) {
    return NO_COLLISION;
  }

  if (nearPoint.x > farPoint.x)
    memswap(&nearPoint.x, &farPoint.x, sizeof(nearPoint.x));
  if (nearPoint.y > farPoint.y)
    memswap(&nearPoint.y, &farPoint.y, sizeof(nearPoint.y));

  if (nearPoint.x > farPoint.y || nearPoint.y > farPoint.x)
    return NO_COLLISION;

  float nearHitRatio = fmax(nearPoint.x, nearPoint.y);
  float farHitRatio = fmin(farPoint.x, farPoint.y);

  if (farHitRatio < 0)
    return NO_COLLISION;

  // contactNormal is a vector going the opposite direction perpendicular to the
  // collision (contact point) side  of the target rect
  Vector2D contactNormal = {0, 0};

  if (nearPoint.x > nearPoint.y) {
    if (directionInverse.x < 0)
      contactNormal = (Vector2D){1, 0};
    else
      contactNormal = (Vector2D){-1, 0};
  } else if (nearPoint.x < nearPoint.y) {
    if (directionInverse.y < 0) {
      contactNormal = (Vector2D){0, 1};
    } else {
      contactNormal = (Vector2D){0, -1};
    }
  }

  return (Collision){
      .point = (dPoint){.x = rayPos.x + rayDirection.x * nearHitRatio,
                        .y = rayPos.y + rayDirection.y * nearHitRatio},
      .collisionNormal = contactNormal,
      .collisionRatio = nearHitRatio,
      .isCollision = 1,
  };
}

int AABBCollision(const EntityRect *const rect,
                  const EntityRect *const target) {
  return rect->x < target->x + target->width &&
         rect->x + rect->width > target->x &&
         rect->y < target->y + target->height &&
         rect->y + rect->height > target->y;
}

CollidedRectArray collidedRectArrayCreate() {
  CollidedRectArray arrray;
  arrray.usedElements = 0;
  arrray.capacity = 10;
  arrray.collidedRects = malloc(sizeof(CollidedRect) * arrray.capacity);
  return arrray;
}

int collidedRectArrayPush(CollidedRectArray *array, CollidedRect element) {
  if (array->usedElements >= array->capacity) {
    void *mallocResult = realloc(array->collidedRects,
                                 sizeof(EntityRect *) * array->capacity * 2);
    if (mallocResult == NULL) {
      return 0;
    }
    array->capacity *= 2;
    array->collidedRects = mallocResult;
  }
  array->collidedRects[array->usedElements++] = element;
  return 1;
}

void destroyCollidedRectArray(CollidedRectArray *array) {
  free(array->collidedRects);
}

FilteredRectArray filteredRectsArrayCreate() {
  FilteredRectArray arrray;
  arrray.usedElements = 0;
  arrray.capacity = 10;
  arrray.filteredRects = malloc(sizeof(FilteredRect) * arrray.capacity);
  return arrray;
}

int filteredRectsArrayPush(FilteredRectArray *array, FilteredRect element) {
  if (array->usedElements >= array->capacity) {
    void *mallocResult = realloc(array->filteredRects,
                                 sizeof(EntityRect *) * array->capacity * 2);
    if (mallocResult == NULL) {
      return 0;
    }
    array->capacity *= 2;
    array->filteredRects = mallocResult;
  }
  array->filteredRects[array->usedElements++] = element;
  return 1;
}

void filteredRectArrayDestroy(FilteredRectArray *array) {
  free(array->filteredRects);
}
