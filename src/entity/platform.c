#include "platform.h"
#include <malloc.h>
#include <math.h>
void createPlatform(PlatformTileArray *platformTiles, int sx, int sy, int ex,
                    int ey) {
  if (sx > ex) {
    int temp = sx;
    sx = ex;
    ex = temp;
    temp = sy;
    sy = ey;
    ey = temp;
  }
  float tiltAngle = atanf((float)(ey - sy) / (float)(ex - sx));
  int deltaWidth = ex - sx;
  int deltaHeight = ey - sy;
  int tilesAmount = deltaWidth / PLATFORM_TILE_SIZE;

  for (int i = 0; i < tilesAmount; i++) {
    PlatformTile tile = {
        .rect =
            {
                (int)(sx + i * PLATFORM_TILE_SIZE),
                (int)(sy + deltaHeight * ((double)i / tilesAmount)),
                PLATFORM_TILE_SIZE,
                PLATFORM_TILE_SIZE,
            },
        .hitbox =
            {
                (int)(sx + i * PLATFORM_TILE_SIZE),
                (int)(sy + deltaHeight * ((double)i / tilesAmount)),
                .width = PLATFORM_TILE_SIZE,
                .height = 4,
            },
        .tiltAngleRadians = tiltAngle};
    platformTileArrayPush(platformTiles, tile);
  }
  if (abs(deltaWidth) % PLATFORM_TILE_SIZE != 0) {
    PlatformTile tile = {
        .rect =
            {
                (int)(sx + tilesAmount * PLATFORM_TILE_SIZE),
                (int)(sy + deltaHeight * ((double)tilesAmount / tilesAmount)),
                (int)(abs(deltaWidth) % PLATFORM_TILE_SIZE),
                PLATFORM_TILE_SIZE,
            },
        .hitbox =
            {
                (int)(sx + tilesAmount * PLATFORM_TILE_SIZE),
                (int)(sy + deltaHeight * ((double)tilesAmount / tilesAmount)),
                .width = (int)(abs(deltaWidth) % PLATFORM_TILE_SIZE),
                .height = 4,
            },
        .tiltAngleRadians = tiltAngle};
    platformTileArrayPush(platformTiles, tile);
  }
}
EntityRectArray
hitboxArrayFromPlatformsArray(const PlatformTileArray *platformTiles) {

  EntityRectArray hitboxes = createEntityRectArray();

  for (int j = 0; j < platformTiles->usedElements; j++) {
    PlatformTile tile = platformTiles->tiles[j];
    entityRectArrayPush(&hitboxes, tile.hitbox);
  }

  return hitboxes;
}
PlatformTileArray createPlatformTileArray() {
  PlatformTileArray array;
  array.capacity = 10;
  array.usedElements = 0;
  array.tiles = malloc(sizeof(PlatformTile) * array.capacity);
  return array;
}
int platformTileArrayPush(PlatformTileArray *array, PlatformTile element) {
  if (array->usedElements >= array->capacity) {
    void *mallocResult =
        realloc(array->tiles, sizeof(PlatformTile) * array->capacity * 2);
    if (mallocResult == NULL) {
      return 0;
    }
    array->capacity *= 2;
    array->tiles = mallocResult;
  }
  array->tiles[array->usedElements++] = element;
  return 1;
}
void destroyPlatformTileArray(PlatformTileArray *array) { free(array->tiles); }
