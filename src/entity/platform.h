
#ifndef DONKEY_KONG_PLATFORM_H
#define DONKEY_KONG_PLATFORM_H
#include "../util/geometry.h"


#define PLATFORM_TILE_SIZE 24

typedef struct PlatformTile_t{
	float tiltAngleRadians;
	EntityRect rect;
	EntityRect hitbox;
} PlatformTile;

typedef struct PlatformTileArray_t {
	PlatformTile *tiles;
	size_t usedElements;
	size_t capacity;
} PlatformTileArray;


void createPlatform(PlatformTileArray *platforms, int sx, int sy, int ex, int ey);

PlatformTileArray createPlatformTileArray();

int platformTileArrayPush(PlatformTileArray *array, PlatformTile element);

void destroyPlatformTileArray(PlatformTileArray *array);

EntityRectArray hitboxArrayFromPlatformsArray( const PlatformTileArray * platforms);

#endif //DONKEY_KONG_PLATFORM_H
