
#ifndef DONKEY_KONG_ASSET_MANAGER_H
#define DONKEY_KONG_ASSET_MANAGER_H
#include "SDL.h"
#include "util/Array.h"
#include "animation.h"

// id poszczegolnych tekstur
#define CHARSET_TEXTURE_ID 2
#define LADDER_TEXTURE_ID 3
#define PLATFORM_TEXTURE_ID 4
#define BARREL_TEXTURE_ID 5
#define HEART_TEXTURE_ID 6
#define BONUS_ITEM_TEXTURE_ID 7

typedef struct Texture_Asset_t{
	unsigned short id;
	SDL_Texture *texture;
} TextureAsset;

typedef struct TextureAssetArray_t {
	TextureAsset * assets;
	size_t usedElements;
	size_t capacity;
} TextureAssetArray;

typedef struct {
	SDL_Renderer *renderer;
	TextureAssetArray textures;
	AnimationAssetArray animationFrames;
} AssetManager;

AssetManager createAssetManager(SDL_Renderer*renderer);

void destroyAssetManager(AssetManager* assetManager);

int createTexture(AssetManager *assetManager, char* path, unsigned short ASSET_ID);

TextureAsset * findTextureAsset(TextureAssetArray* assets,unsigned short id);


TextureAssetArray createTextureAssetArray();
int textureAssetArrayPush(TextureAssetArray *array, TextureAsset textureAsset);
void destroyTextureAssetArray(TextureAssetArray *array);


#endif //DONKEY_KONG_ASSET_MANAGER_H
