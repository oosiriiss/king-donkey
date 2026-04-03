#ifndef DONKEY_KONG_CHOOSE_LEVEL_H
#define DONKEY_KONG_CHOOSE_LEVEL_H

#include "../render/asset_manager.h"
#include "../render/render_manager.h"

typedef enum ChooseLevelOption_t {
	CHOOSE_LEVEL_QUIT,
	CHOOSE_LEVEL_BACK_TO_MENU,
	CHOOSE_LEVEL_START_GAME,

} ChooseLevelOption;

typedef struct ChooseLevelResult_t {
	int levelIndex;
	ChooseLevelOption option;
} ChooseLevelResult;

typedef struct ChooseLevelState_t {
	int levelsCount;
	int selectedIndex;
	int quit;
	ChooseLevelOption option;
} ChooseLevelState;

ChooseLevelResult chooseLevel(AssetManager *assetManager, RenderManager *renderManager);

void processChooseLevelInputs(ChooseLevelState*state);

void drawChooseLevel(SDL_Renderer *renderer, const ChooseLevelState *state, SDL_Texture *charset);



#endif //DONKEY_KONG_CHOOSE_LEVEL_H
