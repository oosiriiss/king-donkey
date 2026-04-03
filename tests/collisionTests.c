//
// Created by oosir on 04.01.2024.
//
#include <stdio.h>
#include "SDL.h"
#include "../src/util/geometry.h"
#include "../src/collision.h"
#include "../src/game.h"


double getDeltaTime(unsigned *t1) {
	unsigned t2 = SDL_GetTicks();
	double delta = (t2 - *t1) * 0.001;
	*t1 = t2;
	return delta;
}

void rectRayCollisionTest() {
	SDL_Init(SDL_INIT_EVERYTHING);

	SDL_Window *window = SDL_CreateWindow("Title", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, 640, 480,
	                                      SDL_WINDOW_SHOWN);

	SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED |
	                                                        SDL_RENDERER_PRESENTVSYNC);
	SDL_Surface *screen = SDL_CreateRGBSurface(0, 480, 640, 32,
	                                           0x00FF0000, 0x0000FF00, 0x000000FF, 0xFF000000);

	double fpsTimer = 0;
	int frames = 0;
	double deltaTime = 0;
	unsigned t1 = SDL_GetTicks();
	deltaTime = 0;
	int quit = 0;
	while (!quit) {

		deltaTime = getDeltaTime(&t1);

		// ray rect collsiion test
		EntityRect testRect = {50, 50, 200, 200};
		SDL_Rect rect = entityRectToSDL_Rect(testRect);
		Vector2D rayPos = {100, 100};
		int x, y;
		SDL_GetMouseState(&x, &y);
		Vector2D rayDirection = vec2dSub(vec2d(x, y), rayPos);


		SDL_RenderClear(renderer);
		SDL_RenderCopy(renderer, SDL_CreateTextureFromSurface(renderer,
		                                                      screen), NULL, NULL);

		SDL_SetRenderDrawColor(renderer, 0, 255, 255, 255);
		SDL_RenderDrawLine(renderer, rayPos.x, rayPos.y, x, y);

		Collision collision = rayRectCollision(rayPos, rayDirection, &testRect);
		SDL_Rect collisionPointRect = (SDL_Rect) {collision.point.x, collision.point.y, 10, 10};

		if (collision.isCollision) {
			SDL_SetRenderDrawColor(renderer, 0, 0, 255, 255);
			for (int i = 0; i < collisionPointRect.h; i++) {
				SDL_RenderDrawLine(renderer, collisionPointRect.x, collisionPointRect.y + i,
				                   collisionPointRect.x + collisionPointRect.w, collisionPointRect.y + i);
			}
			SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
			SDL_RenderDrawRect(renderer, &rect);
		} else {
			SDL_SetRenderDrawColor(renderer, 0, 255, 0, 255);
			SDL_RenderDrawRect(renderer, &rect);
		}
		SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);

		SDL_RenderPresent(renderer);


		SDL_Event event;
		while (SDL_PollEvent(&event)) {
			switch (event.type) {
				case SDL_QUIT:
					quit = 1;
					break;
				default:
					break;
			}
		}
	}
	SDL_Quit();
}

void rectsCollisionTest() {
	SDL_Init(SDL_INIT_EVERYTHING);

	SDL_Window *window = SDL_CreateWindow("Title", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, 640, 480,
	                                      SDL_WINDOW_SHOWN);

	SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED |
	                                                        SDL_RENDERER_PRESENTVSYNC);
	SDL_Surface *screen = SDL_CreateRGBSurface(0, 480, 640, 32,
	                                           0x00FF0000, 0x0000FF00, 0x000000FF, 0xFF000000);

	double fpsTimer = 0;
	int frames = 0;
	double deltaTime = 0;
	unsigned t1 = SDL_GetTicks();
	deltaTime = 0;
	int quit = 0;

	EntityRect playerRect = {0, 0, 80, 80};
	Vector2D playerVel = {1, 1};

	EntityRectArray rects = createEntityRectArray();
//	arrayPush(&rects, &(EntityRect) {0, 0, 50, 50});
//	arrayPush(&rects, &(EntityRect) {50, 250, 50, 50});
//	arrayPush(&rects, &(EntityRect) {100, 250, 50, 50});
//	arrayPush(&rects, &(EntityRect) {150, 250, 50, 50});

	entityRectArrayPush(&rects, (EntityRect) {200, 250, 50, 50});
	entityRectArrayPush(&rects, (EntityRect) {250, 250, 50, 50});
	entityRectArrayPush(&rects, (EntityRect) {300, 250, 50, 50});
	entityRectArrayPush(&rects, (EntityRect) {350, 250, 50, 50});
//	entityRectArrayPush(&rects, (EntityRect) {400, 250, 50, 50});
//	entityRectArrayPush(&rects, (EntityRect) {450, 250, 50, 50});
//	entityRectArrayPush(&rects, (EntityRect) {500, 250, 50, 50});
	entityRectArrayPush(&rects, (EntityRect) {550, 250, 50, 50});

	while (!quit) {

		deltaTime = getDeltaTime(&t1);

		SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
		SDL_RenderClear(renderer);
		SDL_RenderCopy(renderer, SDL_CreateTextureFromSurface(renderer,
		                                                      screen), NULL, NULL);

		CollidedRectArray collisions = checkCollisions(&playerRect, &rects, playerVel, deltaTime);

		for (int i = 0; i < collisions.usedElements; i++) {

			CollidedRect *colrect = &collisions.collidedRects[i];
			SDL_Log("colrect->rect %f %f %f %f", colrect->rect->x, colrect->rect->y, colrect->rect->width,
			        colrect->rect->height);

			Collision c = areRectsCollided(&playerRect, colrect->rect, playerVel, deltaTime);
			if (c.isCollision) {
				playerVel = vec2dAdd(playerVel, vec2dMul(
						vec2dMulVec2d(c.collisionNormal, vec2d(fabsf(playerVel.x), fabsf(playerVel.y))),
						(1 - c.collisionRatio)));
			}
		}
		destroyCollidedRectArray(&collisions);
		for (int i = 0; i < rects.usedElements; i++) {
			EntityRect *rect = &rects.rects[i];


			EntityRect expandedTarget = {
					rect->x - playerRect.width / 2,
					rect->y - playerRect.height / 2,
					rect->width + playerRect.width,
					rect->height + playerRect.width,
			};
			SDL_Rect r = entityRectToSDL_Rect(*rect);
			SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
			SDL_RenderDrawRect(renderer, &r);
			SDL_SetRenderDrawColor(renderer, 0, 255, 0, 255);
			r = entityRectToSDL_Rect(expandedTarget);
			SDL_RenderDrawRect(renderer, &r);
		}




		playerRect.x += playerVel.x * deltaTime;
		playerRect.y += playerVel.y * deltaTime;


		SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
		for (int i = 0; i < playerRect.height; i++) {
			SDL_RenderDrawLine(renderer, playerRect.x, playerRect.y + i,
			                   playerRect.x + playerRect.width, playerRect.y + i);
		}
		SDL_RenderDrawLine(renderer, 0, playerRect.y, playerRect.x, playerRect.y);
		SDL_RenderDrawLine(renderer, playerRect.x, 0, playerRect.x, playerRect.y);
		SDL_SetRenderDrawColor(renderer, 0, 255, 255, 255);
		SDL_RenderDrawLine(renderer, playerRect.x + playerRect.width / 2, playerRect.y + playerRect.height / 2,
		                   playerRect.x + playerRect.width / 2 + playerVel.x,
		                   playerRect.y + playerRect.height / 2 + playerVel.y);

		SDL_RenderPresent(renderer);

		int x, y;
		if (SDL_GetMouseState(&x, &y) && SDL_BUTTON(SDL_BUTTON_LEFT)) {
			Vector2D pos = vec2dNorm(vec2d(x - playerRect.x, y - playerRect.y));
//			playerVel = vec2dAdd(playerVel, vec2dMul(pos, 10));
			playerVel = vec2dAdd(playerVel, vec2dMul(pos, 3));
		}

		SDL_Event event;
		while (SDL_PollEvent(&event)) {
			switch (event.type) {
				case SDL_MOUSEBUTTONDOWN:


					break;
				case SDL_QUIT:
					quit = 1;
					break;
				default:
					break;
			}
		}
	}
	destroyArray(&rects);
	SDL_Quit();
}

int main(int argc, char **argv) {
//	rectRayCollisionTest();
	rectsCollisionTest();


	return 0;
}
