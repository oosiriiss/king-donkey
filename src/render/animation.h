
#ifndef DONKEY_KONG_ANIMATION_H
#define DONKEY_KONG_ANIMATION_H


// id poszczegolnych animacji
#define PLAYER_WALKING_ANIMATION_ID 5
#define PLAYER_FALLING_ANIMATION_ID 6
//#define PLAYER_IDLE_ANIMATION_ID 7
#define PLAYER_CLIMB_ANIMATION_ID 8
#define PLAYER_JUMP_ANIMATION_ID 9
#define PLAYER_DYING_ANIMATION_ID 11
#define GORILLA_DANCE_ANIMATION_ID 12
#define GORILLA_IDLE_ANIMATION_ID 13
#define GORILLA_THROW_ANIMATION_ID 14
#define GORILLA_HOLD_BARREL_ANIMATION_ID 15

#include "SDL_render.h"

typedef struct AnimationAsset_t{
	unsigned short id;
	SDL_Texture *texture;
	int frameWidth;
	int frameHeight;
	int framesCount;
} AnimationAsset;

typedef struct {
	AnimationAsset *animationAsset;
	double currFrameIdx;
} Animation;



typedef struct AnimationAssetArray_t {
	AnimationAsset * animations;
	size_t usedElements;
	size_t capacity;
}AnimationAssetArray;

int addAnimationFrames(SDL_Renderer * renderer,AnimationAssetArray *animations, char* path, unsigned short ASSET_ID, int framesCount);

AnimationAsset *arrayFindAnimationTexture(const AnimationAssetArray *array, unsigned short id);

void setAnimation(Animation *animation, const AnimationAssetArray *animations, unsigned short animationId);

void incrementAnimationIndex(Animation *animation,float animationSpeed, float deltaTime);

AnimationAssetArray createAnimationAssetArray();
int animationAssetArrayPush(AnimationAssetArray *array, AnimationAsset element);
void destroyAnimationAssetArray(AnimationAssetArray *array);
#endif //DONKEY_KONG_ANIMATION_H
