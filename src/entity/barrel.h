#ifndef DONKEY_KONG_BARREL_H
#define DONKEY_KONG_BARREL_H
#include "../collision.h"
#include "platform.h"
// piksele
#define BARREL_WIDTH 30
#define BARREL_HEIGHT 30
#define BARREL_HITBOX_WIDTH 16
#define BARREL_HITBOX_HEIGHT 16
// poczatkowa predkosc beczki po wyrzuceniu przez konga
#define BARREL_THROW_VELOCITY MAX_BARREL_VELOCITY

#define MAX_BARREL_VELOCITY 150

#define BARREL_ROTATION_MULTIPLIER (1.5f)

#define BASE_BARREL_ACCELERATION 70
// wspolczynik predkosci po odbiciu beczki
#define BARREL_BOUNCE_MULTIPLIER (0.4f)

typedef struct Barrel_t {
	float rotationDegrees;
	EntityRect rect;
	EntityRect hitbox;
	Vector2D velocity;
	HorizontalDirection direction;
	char isPlayerJumpedOver;
} Barrel;
typedef struct BarrelArray_t {
	Barrel *barrels;
	size_t usedElements;
	size_t capacity;
} BarrelArray;


Barrel createBarrel(Point pos, HorizontalDirection dir);

void updateBarrels(BarrelArray * barrels,const PlatformTileArray * platforms, float deltaTime,EntityRect finishArea);

void resolveBarrelCollision(CollidedRectArray *collidedRectArray, Barrel *barrel, const PlatformTileArray * platformTiles, float  deltaTime);

void moveBarrel(Barrel* barrel,float deltaTime);

int barrelInFinishArea(const Barrel*barrel,const EntityRect*barrelFinishArea);

BarrelArray createBarrelArray();

int barrelArrayPush(BarrelArray *array, Barrel element);

void barrelArrayRemove(BarrelArray *array, int index);

void destroyBarrelArray(BarrelArray *array);

EntityRectArray hitboxArrayFromBarrelsArray( const BarrelArray* barrels);


#endif //DONKEY_KONG_BARREL_H
