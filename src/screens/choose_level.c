#include "choose_level.h"
#include "../render/render_util.h"
#include "../constants.h"
ChooseLevelState createChooseLevelState(){
	ChooseLevelState state;

	state.option = CHOOSE_LEVEL_BACK_TO_MENU;
	state.quit = 0;
	state.levelsCount = 3;
	state.selectedIndex = 0;


	return state;
}
ChooseLevelResult chooseLevel(AssetManager *assetManager, RenderManager *renderManager) {
	ChooseLevelState state = createChooseLevelState();

	SDL_Texture *charset = findTextureAsset(&assetManager->textures, CHARSET_TEXTURE_ID)->texture;

	while (!state.quit) {
		processChooseLevelInputs(&state);
		drawChooseLevel(renderManager->renderer, &state,charset);

	}



	return (ChooseLevelResult){
			.option = state.option,
			.levelIndex = state.selectedIndex
	};
}

void drawChooseLevel(SDL_Renderer *renderer, const ChooseLevelState *state, SDL_Texture *charset) {
	SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
	SDL_RenderClear(renderer);

	drawString(renderer, 10, 10, "Press q to go back to menu", charset, 10);

	drawStringCentered(renderer, SCREEN_WIDTH/2,100,"Choose Level",charset,50);

	char buf[10] = "Level ";
	for(int i = 0; i < state->levelsCount; i++){

		if(i == state->selectedIndex){
			drawChar(renderer,SCREEN_WIDTH/2 - 50,200 + i*50,ARROW_RIGHT_CHAR,charset,30);
		}

		_itoa_s(i+1,buf+6,4,10);

		drawString(renderer, SCREEN_WIDTH/2,200 + i*50,buf,charset,20);
	}

	SDL_RenderPresent(renderer);
}

void processChooseLevelInputs(ChooseLevelState *state){
	SDL_Event event;
	while (SDL_PollEvent(&event)) {
		switch (event.type) {
			case SDL_KEYDOWN:
				switch (event.key.keysym.sym) {
					case SDLK_UP:
						state->selectedIndex--;
						if (state->selectedIndex < 0) {
							state->selectedIndex = state->levelsCount - 1;
						}
						break;
					case SDLK_DOWN:
						state->selectedIndex++;
						if (state->selectedIndex >= state->levelsCount) {
							state->selectedIndex = 0;
						}
						break;
					case SDLK_RETURN:
						state->option = CHOOSE_LEVEL_START_GAME;
						state->quit = 1;
						break;
					case SDLK_ESCAPE:
						state->option = CHOOSE_LEVEL_QUIT;
						state->quit = 1;
						break;
					case SDLK_q:
						state->option = CHOOSE_LEVEL_BACK_TO_MENU;
						state->quit = 1;
						break;
				}
				break;
			case SDL_QUIT:
				state->option = CHOOSE_LEVEL_QUIT;
				state->quit = 1;
				break;
		}
	}
}