
#ifndef DONKEY_KONG_GORILLA_H

#define DONKEY_KONG_GORILLA_H
// piksele
#define GORILLA_WIDTH 128
#define GORILLA_HEIGHT 128
// odstep miedzy akcjami Konga w sekundach
#define GORILLA_ACTION_DURATION_SECONDS 2
// predkosc animacji Konga
#define GORILLA_ANIMATION_SPEED 3

#include "../render/animation.h"
#include "barrel.h"

typedef enum GorillaState_t {
	GORILLA_IDLE,
	GORILLA_HOLDING_BARREL,
	GORILLA_THROWING,
	GORILLA_DANCE,
}GorillaState;

typedef struct Gorilla_t {
	Animation animation;
	EntityRect rect;
	Point barrelStartingPos;
	HorizontalDirection horiDirection;
	GorillaState state;
	char ballThrown;
	float actionTimer;
}Gorilla;

void initGorilla(Gorilla *gorilla,Point pos,HorizontalDirection barrelThrowDirection,AnimationAsset *animationAsset);
void updateGorilla(Gorilla*gorilla,BarrelArray *barrels, float deltaTime,const AnimationAssetArray* animations);
void updateGorillaState(Gorilla*gorilla,float deltaTime,const AnimationAssetArray* animations);

#endif //DONKEY_KONG_GORILLA_H
