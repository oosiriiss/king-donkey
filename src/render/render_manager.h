#ifndef DONKEY_KONG_RENDER_MANAGER_H
#define DONKEY_KONG_RENDER_MANAGER_H
#include "SDL.h"

typedef struct {
	SDL_Renderer *renderer;
	SDL_Window *window;
	SDL_Surface *screen;
} RenderManager;


void destroyRendermanager(RenderManager *renderManager);

RenderManager createRenderManager();

#endif //DONKEY_KONG_RENDER_MANAGER_H
