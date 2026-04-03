#include "../constants.h"
#include <math.h>
#include "barrel.h"


Barrel createBarrel(Point pos, HorizontalDirection dir) {
	Barrel barrel;
	barrel.rect = (EntityRect) {pos.x, pos.y, BARREL_WIDTH, BARREL_HEIGHT};
	barrel.hitbox = (EntityRect) {pos.x + BARREL_WIDTH / 2 - BARREL_HITBOX_WIDTH / 2,
	                              pos.y + BARREL_HEIGHT / 2 - BARREL_HITBOX_HEIGHT / 2,
	                              BARREL_HITBOX_WIDTH,
	                              BARREL_HITBOX_HEIGHT};
	barrel.velocity = vec2d((dir == RIGHT ? 1 : -1) * BARREL_THROW_VELOCITY, 0);
	barrel.direction = dir;
	barrel.rotationDegrees = 0;
	barrel.isPlayerJumpedOver = 0;
	return barrel;
}


void updateBarrels(BarrelArray *barrels, const PlatformTileArray *platformTiles, float deltaTime,EntityRect finishArea) {

	EntityRectArray platformHitboxes = hitboxArrayFromPlatformsArray(platformTiles);

	for (int i = 0; i < barrels->usedElements; ++i) {
		Barrel *barrel = &barrels->barrels[i];

		if(barrelInFinishArea(barrel,&finishArea)){
			barrelArrayRemove(barrels,i);
			continue;
		}

		barrel->velocity.y += GRAVITY_ACCELERATION * deltaTime;

		if (fabsf(barrel->velocity.x) > MAX_BARREL_VELOCITY)
			barrel->velocity.x = barrel->direction * MAX_BARREL_VELOCITY;


		CollidedRectArray collidedRects = checkCollisions(&barrel->hitbox, &platformHitboxes, barrel->velocity,
		                                                  deltaTime);

		resolveBarrelCollision(&collidedRects, barrel, platformTiles, deltaTime);

		destroyCollidedRectArray(&collidedRects);

		moveBarrel(barrel, deltaTime);

		barrel->rotationDegrees += barrel->velocity.x * deltaTime * BARREL_ROTATION_MULTIPLIER;
	}
	destroyEntityRectArray(&platformHitboxes);
}
void
resolveBarrelCollision(CollidedRectArray *collidedRects, Barrel *barrel, const PlatformTileArray *const platformTiles,
                       const float deltaTime) {

	for (int j = 0; j < collidedRects->usedElements; j++) {

		CollidedRect *collidedRect = &collidedRects->collidedRects[j];

		// accelerating on a tilted platform
		if (collidedRect->collisionNormal.y == -1) {
			PlatformTile *currTile = &platformTiles->tiles[collidedRect->originalIndex];

			float platformAngle = currTile->tiltAngleRadians;
			if (fabsf(platformAngle) > 0)
				barrel->velocity.x += sinf(platformAngle) * (barrel->velocity.y + GRAVITY_ACCELERATION) * deltaTime;

//
//			 Basic barrel acceleration on flat surface
//
//			else
//				barrel->velocity.x += barrel->direction * BASE_BARREL_ACCELERATION * deltaTime;
		}

		Collision c = areRectsCollided(&barrel->hitbox, collidedRect->rect, barrel->velocity, deltaTime);
		if (c.isCollision) {

			float fallVelocity = barrel->velocity.y;
			float horizontalVelocity = barrel->velocity.x;

			barrel->velocity.x += c.collisionNormal.x * fabsf(barrel->velocity.x) * (1 - c.collisionRatio);
			barrel->velocity.y += c.collisionNormal.y * fabsf(barrel->velocity.y) * (1 - c.collisionRatio);

			// vertical ball bounce
			if (c.collisionNormal.y != 0 ) {
				barrel->velocity.y = -fallVelocity * BARREL_BOUNCE_MULTIPLIER;
			}
			// horizontal ball bounce
			if (c.collisionNormal.x != 0) {
				barrel->velocity.x = -horizontalVelocity * BARREL_BOUNCE_MULTIPLIER;
				barrel->direction = (c.collisionNormal.x == 1) ? RIGHT : LEFT;
			}
		}
	}
}

void moveBarrel(Barrel *barrel, float deltaTime) {

	barrel->rect.x += barrel->velocity.x * deltaTime;
	barrel->rect.y += barrel->velocity.y * deltaTime;

	if (barrel->rect.x + barrel->rect.width > SCREEN_WIDTH) {
		barrel->rect.x = SCREEN_WIDTH - barrel->rect.width;
		barrel->velocity.x = -barrel->velocity.x;
		barrel->direction = LEFT;
	} else if (barrel->rect.x < 0) {
		barrel->rect.x = 0;
		barrel->velocity.x = -barrel->velocity.x;
		barrel->direction = RIGHT;
	}

	barrel->hitbox.x = barrel->rect.x + barrel->rect.width / 2 - barrel->hitbox.width / 2;
	barrel->hitbox.y = barrel->rect.y + barrel->rect.height - barrel->hitbox.height;
}

BarrelArray createBarrelArray() {
	BarrelArray array;
	array.capacity = 10;
	array.usedElements = 0;
	array.barrels = malloc(sizeof(Barrel) * array.capacity);
	return array;
}

int barrelArrayPush(BarrelArray *array, Barrel element) {
	if (array->usedElements >= array->capacity) {
		void *mallocResult = realloc(array->barrels, sizeof(Barrel) * array->capacity * 2);
		if (mallocResult == NULL) {
			return 0;
		}
		array->capacity *= 2;
		array->barrels = mallocResult;
	}
	array->barrels[array->usedElements++] = element;
	return 1;
}
void barrelArrayRemove(BarrelArray *array, int index) {
	if (index < 0 || index >= array->usedElements)
		return;
	for (int i = index; i < array->usedElements - 1; ++i) {
		array->barrels[i] = array->barrels[i + 1];
	}
	array->usedElements--;

}

void destroyBarrelArray(BarrelArray *array) {
	free(array->barrels);
}
int barrelInFinishArea(const Barrel*barrel,const EntityRect*barrelFinishArea){
	return AABBCollision(&barrel->rect,barrelFinishArea);
}
EntityRectArray hitboxArrayFromBarrelsArray(const BarrelArray *barrels) {
	EntityRectArray hitboxes = createEntityRectArray();

	for (int i = 0; i < barrels->usedElements; i++) {
		Barrel *barrel = &barrels->barrels[i];

		entityRectArrayPush(&hitboxes, barrel->rect);
	}
	return hitboxes;
}
