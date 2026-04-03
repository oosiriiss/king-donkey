#include <malloc.h>
#include "animation.h"
#include "SDL_log.h"

void setAnimation(Animation *animation, const AnimationAssetArray *animations, unsigned short animationId) {
	if (animation->animationAsset->id == animationId)
		return;
	animation->animationAsset = arrayFindAnimationTexture(animations, animationId);
	animation->currFrameIdx = 0;
}

void incrementAnimationIndex(Animation *animation,float animationSpeed, float deltaTime) {
	animation->currFrameIdx += deltaTime*animationSpeed;

	if (animation->currFrameIdx >= animation->animationAsset->framesCount) {
		animation->currFrameIdx -= animation->animationAsset->framesCount;
	}
}

int addAnimationFrames(SDL_Renderer * renderer,AnimationAssetArray *animations, char *path, unsigned short ASSET_ID, int framesCount) {

	if(arrayFindAnimationTexture(animations,ASSET_ID) != NULL){
		SDL_Log("Animation already loaded: %s", path);
		return 1;
	}

	SDL_Surface *surface = SDL_LoadBMP(path);
	SDL_Log("Loading bitmap from %s", path);
	if (surface == NULL) {
		SDL_Log("Unable to load image %s! SDL Error: %s\n", path, SDL_GetError());
		return 0;
	}

	int width = surface->w / framesCount;
	int height = surface->h;

	SDL_Log("Bitmap loaded from %s", path);

	SDL_Texture *animationTexture = SDL_CreateTextureFromSurface(renderer, surface);

	SDL_Log("Animation Frames Texture created from bitmap: %s", path);

	if (animationTexture == NULL) {
		SDL_Log("Unable to create animationTexture from %s! SDL Error: %s\n", path, SDL_GetError());
		return 0;
	}

	SDL_Log("Animation texture created created from %s", path);

	animationAssetArrayPush(animations,
	                        (AnimationAsset) {.id = ASSET_ID, .texture =  animationTexture, .framesCount = framesCount, .frameHeight = height, .frameWidth = width});

	SDL_FreeSurface(surface);
	return 1;
}
AnimationAsset* arrayFindAnimationTexture(const AnimationAssetArray *array, unsigned short id) {
	for (int i = 0; i < array->usedElements; ++i) {
		AnimationAsset *animationAsset = &array->animations[i];
		if (animationAsset->id == id) {
			return animationAsset;
		}
	}
	return NULL;
}

AnimationAssetArray createAnimationAssetArray() {
	AnimationAssetArray array;
	array.capacity = 10;
	array.usedElements = 0;
	array.animations = malloc(sizeof(AnimationAsset) * array.capacity);
	return array;
}
int animationAssetArrayPush(AnimationAssetArray *array, AnimationAsset element) {
	if (array->usedElements >= array->capacity) {
		void *mallocResult = realloc(array->animations, sizeof(AnimationAsset) * array->capacity*2);
		if(mallocResult == NULL){
			return 0;
		}
		array->capacity *= 2;
		array->animations = mallocResult;
	}
	array->animations[array->usedElements++] = element;
	return 1;
}
void destroyAnimationAssetArray(AnimationAssetArray *array){

	for(int i = 0; i < array->usedElements; ++i){
		SDL_DestroyTexture(array->animations[i].texture);
	}

	free(array->animations);
}