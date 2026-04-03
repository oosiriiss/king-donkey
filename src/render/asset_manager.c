#include <stdio.h>
#include "asset_manager.h"
#include <malloc.h>

AssetManager createAssetManager(SDL_Renderer *renderer) {

	AssetManager assetManager;

	assetManager.animationFrames = createAnimationAssetArray();
	assetManager.textures = createTextureAssetArray();
	assetManager.renderer = renderer;

	return assetManager;
}
void destroyAssetManager(AssetManager *assetManager) {

	destroyTextureAssetArray(&assetManager->textures);
	destroyAnimationAssetArray(&assetManager->animationFrames);
}

int createTexture(AssetManager *assetManager, char *path, unsigned short ASSET_ID) {

	if(findTextureAsset(&assetManager->textures,ASSET_ID) != NULL){
		SDL_Log("Texture already loaded: %s", path);
		return 1;
	}

	SDL_Surface *surface = SDL_LoadBMP(path);
	SDL_Log("Loading bitmap from %s", path);

	if (surface == NULL) {
		printf("Unable to load image %s! SDL Error: %s\n", path, SDL_GetError());
		return 0;
	}
	SDL_Log("Bitmap loaded from %s", path);
	SDL_Texture *texture = SDL_CreateTextureFromSurface(assetManager->renderer, surface);
	SDL_Log("Texture created from bitmap: %s", path);
	if (texture == NULL) {
		printf("Unable to create texture from %s! SDL Error: %s\n", path, SDL_GetError());
		return 0;
	}
	SDL_Log("Texture created from %s", path);
	textureAssetArrayPush(&assetManager->textures, (TextureAsset) {ASSET_ID, texture});
	SDL_FreeSurface(surface);
	return 1;
}
//-------------------------
// returns null on failure
TextureAsset *findTextureAsset(TextureAssetArray* assets, unsigned short id) {
	for (int i = 0; i < assets->usedElements; ++i) {
		TextureAsset *textureAsset = &assets->assets[i];
		if (textureAsset->id == id) {
			return textureAsset;
		}
	}
	return NULL;
}

TextureAssetArray createTextureAssetArray() {
	return (TextureAssetArray) {
			.assets = malloc(sizeof(TextureAsset) * 10),
			.usedElements = 0,
			.capacity = 10
	};
}
int textureAssetArrayPush(TextureAssetArray *array, TextureAsset textureAsset) {
	if (array->usedElements >= array->capacity) {
		void *mallocResult = realloc(array->assets, sizeof(TextureAsset) * array->capacity * 2);
		if (mallocResult == NULL) {
			printf("Unable to allocate memory for textureAssetArrayPush\n");
			return 0;
		}
		array->assets = mallocResult;
		array->capacity *= 2;
	}
	array->assets[array->usedElements++] = textureAsset;
	return 1;
}
void destroyTextureAssetArray(TextureAssetArray *array) {
	for(int i = 0;i < array->usedElements;++i){
		SDL_DestroyTexture(array->assets[i].texture);
	}
	free(array->assets);
}