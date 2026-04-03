//
// Created by oosir on 12.01.2024.
//
#include <stdio.h>
#include "leaderboard_screen.h"
LeaderboardResult leaderboard(AssetManager* assetManager,RenderManager* renderManager) {
	LeaderboardState state;
	state.leaderboard = getLeaderboard();
	state.page = 0;
	state.pagesCount = state.leaderboard.itemsCount / PAGE_SIZE + (state.leaderboard.itemsCount % PAGE_SIZE > 1);

	int quit = 0;
	while(!quit) {
		processInputs(&state,&quit);

		SDL_Renderer * renderer = renderManager->renderer;
		SDL_Texture *charset= findTextureAsset(&assetManager->textures,CHARSET_TEXTURE_ID)->texture;

		SDL_RenderClear(renderer);

		drawString(renderer,10,10,"Press Q to go back to menu",charset,10);

		drawStringCentered(renderer,SCREEN_WIDTH/2,30,"Leaderboard",
		                   charset,30);

		drawLeaderboard(renderer,&state.leaderboard,point(SCREEN_WIDTH/2 ,100),
		                charset,state.page);

		drawPageControls(renderer, charset, point(SCREEN_WIDTH / 2, SCREEN_HEIGHT - 50), state.page, state.pagesCount);

		SDL_RenderPresent(renderer);

	}

	destroyLeaderboard(&state.leaderboard);

	return state.result;
}
void changePage(LeaderboardState *state, int delta) {
	if(state->page + delta >= 0 && state->page + delta < state->pagesCount){
		state->page += delta;
	}
}

void processInputs(LeaderboardState *state,int*quit) {
	SDL_Event event;
	while (SDL_PollEvent(&event)) {
		switch (event.type) {
			case SDL_QUIT:
				*quit = 1;
				state->result = LEADERBOARD_QUIT;
				break;
			case SDL_KEYDOWN:
				switch (event.key.keysym.sym) {
					case SDLK_ESCAPE:
						*quit = 1;
						state->result = LEADERBOARD_QUIT;
						break;
					case SDLK_q:
						*quit = 1;
						state->result = LEADERBOARD_BACK_TO_MENU;
						break;
					case SDLK_LEFT:
						changePage(state,-1);
						break;
					case SDLK_RIGHT:
						changePage(state,1);
					default:
						break;
				}
				break;
			default:
				break;
		}
	}
}
void drawLeaderboard(SDL_Renderer * renderer,const Leaderboard *const leaderboard,Point centerPos,SDL_Texture*charset,int currPage) {

	int currPageItems = PAGE_SIZE;
	if(currPage == leaderboard->itemsCount / PAGE_SIZE){
		currPageItems = leaderboard->itemsCount % PAGE_SIZE;
	}

	SDL_Rect borderRect= (SDL_Rect) {
			.x = centerPos.x - LEADERBOARD_WIDTH/2,
			.y = centerPos.y,
			.w = LEADERBOARD_WIDTH,
			.h = LEADERBOARD_ITEM_HEIGHT*currPageItems,
	};

	char scoreString[10];
	char positionString[10];

	SDL_SetRenderDrawColor(renderer,255,0,0,255);

	// column separators
	SDL_RenderDrawLine(renderer,centerPos.x-  LEADERBOARD_WIDTH/2 + POS_WIDTH,centerPos.y,centerPos.x  - LEADERBOARD_WIDTH/2 + POS_WIDTH,centerPos.y + currPageItems*LEADERBOARD_ITEM_HEIGHT);
	SDL_RenderDrawLine(renderer,centerPos.x + LEADERBOARD_WIDTH/2 - SCORE_WIDTH,centerPos.y,centerPos.x + LEADERBOARD_WIDTH/2 - SCORE_WIDTH,centerPos.y + currPageItems*LEADERBOARD_ITEM_HEIGHT);
	// Table outline
	SDL_RenderDrawRect(renderer,&borderRect);
	//  row separators
	for(int i = 0;i < currPageItems ;++i){
		SDL_RenderDrawLine(renderer,centerPos.x - LEADERBOARD_WIDTH/2,centerPos.y + (i+1)*LEADERBOARD_ITEM_HEIGHT,centerPos.x + LEADERBOARD_WIDTH/2,centerPos.y + (i+1)*LEADERBOARD_ITEM_HEIGHT);
	}

	int posX = centerPos.x + POS_WIDTH/2 - LEADERBOARD_WIDTH/2;
	int nickX = centerPos.x + POS_WIDTH + NICK_WIDTH/2 - LEADERBOARD_WIDTH/2;
	int scoreX = centerPos.x + POS_WIDTH + NICK_WIDTH + SCORE_WIDTH/2 - LEADERBOARD_WIDTH/2;

	int itemHeight = centerPos.y + 10;

	for(short i = PAGE_SIZE*currPage;i < leaderboard->itemsCount && i < PAGE_SIZE*(currPage+1);++i){

		_itoa_s(leaderboard->entries[i].score,scoreString,10,10);
		_itoa_s(i+1,positionString,10,10);

		drawStringCentered(renderer,posX,itemHeight,positionString,charset,10);

		drawStringCentered(renderer,nickX,itemHeight,leaderboard->entries[i].name,charset,10);

		drawStringCentered(renderer,scoreX,itemHeight,scoreString,charset,10);

		itemHeight += LEADERBOARD_ITEM_HEIGHT;
	}

	SDL_SetRenderDrawColor(renderer,0,0,0,255);
}
void drawPageControls(SDL_Renderer*renderer, SDL_Texture*charset, Point center,int currPage,int pagesCount) {


	int buttonSizePx = 30;

	SDL_Rect buttonBorderRect = {
			center.x - PAGE_CONTROLS_WIDTH/2,
			center.y,
			buttonSizePx,
			buttonSizePx
	};
	// buttons
	SDL_SetRenderDrawColor(renderer,255,255,255,255);

	drawChar(renderer,buttonBorderRect.x,buttonBorderRect.y,ARROW_LEFT_CHAR,charset,buttonSizePx);
	SDL_RenderDrawRect(renderer,&buttonBorderRect);

	buttonBorderRect.x += PAGE_CONTROLS_WIDTH - buttonSizePx;

	drawChar(renderer,buttonBorderRect.x,buttonBorderRect.y,ARROW_RIGHT_CHAR,charset,buttonSizePx);
	SDL_RenderDrawRect(renderer,&buttonBorderRect);

	SDL_SetRenderDrawColor(renderer,0,0,0,255);
	// page number
	char pageString[10];

	sprintf_s(pageString,10,"%d/%d",currPage+1,pagesCount);

	drawStringCentered(renderer,center.x,center.y + buttonSizePx/4,pageString,charset,20);
}
