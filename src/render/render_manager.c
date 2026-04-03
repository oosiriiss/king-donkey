#include "render_manager.h"
#include "../constants.h"

void destroyRendermanager(RenderManager *renderManager) {
	SDL_DestroyRenderer(renderManager->renderer);
	SDL_DestroyWindow(renderManager->window);
	SDL_FreeSurface(renderManager->screen);
}

RenderManager createRenderManager() {
	RenderManager renderManager;

	if (SDL_Init(SDL_INIT_EVERYTHING) != 0) {
		SDL_Log("SDL_Init Error: %s\n", SDL_GetError());
		exit(1);
	}
	renderManager.window = SDL_CreateWindow("King Donkey", SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED,
	                                         SCREEN_WIDTH, SCREEN_HEIGHT, SDL_WINDOW_SHOWN);
	if (renderManager.window == NULL) {
		SDL_Log("SDL_CreateWindow Error: %s\n", SDL_GetError());
		exit(1);
	}
	renderManager.renderer = SDL_CreateRenderer(renderManager.window, -1, SDL_RENDERER_ACCELERATED |
	                                                                        SDL_RENDERER_PRESENTVSYNC);
	if (renderManager.renderer == NULL) {
		SDL_Log("SDL_CreateRenderer Error: %s\n", SDL_GetError());
		exit(1);
	}
	renderManager.screen = SDL_CreateRGBSurface(0, SCREEN_WIDTH, SCREEN_HEIGHT, 32,
	                                             0x00FF0000, 0x0000FF00, 0x000000FF, 0xFF000000);
	if (renderManager.screen == NULL) {
		SDL_Log("SDL_CreateRGBSurface Error: %s\n", SDL_GetError());
		exit(1);
	}
	return renderManager;
}