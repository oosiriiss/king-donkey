#include "gorilla.h"
void
initGorilla(Gorilla *gorilla, Point pos, HorizontalDirection barrelThrowDirection, AnimationAsset *animationAsset) {
	gorilla->rect = (EntityRect) {.x = (float) pos.x, .y = (float) pos.y, .width = GORILLA_WIDTH, .height = GORILLA_HEIGHT};
	gorilla->state = GORILLA_IDLE;
	gorilla->animation = (Animation) {.currFrameIdx = 0, .animationAsset = animationAsset};
	gorilla->horiDirection = barrelThrowDirection;
	gorilla->ballThrown = 0;
	int barrelStartX = pos.x -BARREL_WIDTH/4   + (barrelThrowDirection==RIGHT)*(GORILLA_WIDTH + BARREL_WIDTH/2);
	gorilla->barrelStartingPos = point(barrelStartX, pos.y + GORILLA_HEIGHT - BARREL_HEIGHT - 20);
	gorilla->actionTimer = 0;
}
void updateGorilla(Gorilla * gorilla,BarrelArray*barrels ,float deltaTime, const AnimationAssetArray * animations) {
	updateGorillaState(gorilla, deltaTime, animations);

	if (gorilla->state == GORILLA_THROWING && !gorilla->ballThrown) {

		Barrel barrel = createBarrel(gorilla->barrelStartingPos,gorilla->horiDirection);
		barrelArrayPush(barrels, barrel);
		gorilla->ballThrown = 1;

	}



	gorilla->animation.currFrameIdx += deltaTime * GORILLA_ANIMATION_SPEED;

	incrementAnimationIndex(&gorilla->animation,GORILLA_ANIMATION_SPEED, deltaTime);

}
void updateGorillaState(Gorilla *gorilla, float deltaTime, const AnimationAssetArray *animations) {
	gorilla->actionTimer += deltaTime;

	if (gorilla->actionTimer < GORILLA_ACTION_DURATION_SECONDS) {
		gorilla->state = GORILLA_IDLE;
		setAnimation(&gorilla->animation, animations, GORILLA_IDLE_ANIMATION_ID);
	} else if (gorilla->actionTimer < 2 * GORILLA_ACTION_DURATION_SECONDS) {
		gorilla->state = GORILLA_HOLDING_BARREL;
		setAnimation(&gorilla->animation, animations, GORILLA_HOLD_BARREL_ANIMATION_ID);
	} else if (gorilla->actionTimer < 3 * GORILLA_ACTION_DURATION_SECONDS) {
		gorilla->state = GORILLA_THROWING;
		setAnimation(&gorilla->animation, animations, GORILLA_THROW_ANIMATION_ID);
	} else if (gorilla->actionTimer < 4 * GORILLA_ACTION_DURATION_SECONDS){
		gorilla->state = GORILLA_DANCE;
		setAnimation(&gorilla->animation, animations, GORILLA_DANCE_ANIMATION_ID);
	}else {
		gorilla->actionTimer = 0;
		gorilla->ballThrown = 0;
	}
}