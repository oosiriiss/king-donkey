//
// Created by oosir on 12.01.2024.
//

#ifndef DONKEY_KONG_LEADERBOARD_SCREEN_H
#define DONKEY_KONG_LEADERBOARD_SCREEN_H
#include "../leaderboard.h"
#include "SDL_render.h"
#include "../util/geometry.h"
#include "../render/render_util.h"
#include "../render/asset_manager.h"
#include "../render/render_manager.h"

// ilosc elementow na stronie
#define PAGE_SIZE 10
// ilosc pikseli przeznaczonych na kolumny pozycji nicku oraz wyniku w tabeli
#define POS_WIDTH 40
#define NICK_WIDTH 300
#define SCORE_WIDTH 60
#define LEADERBOARD_WIDTH (POS_WIDTH + NICK_WIDTH + SCORE_WIDTH)
#define LEADERBOARD_ITEM_HEIGHT 30


#define PAGE_CONTROLS_WIDTH 250

typedef enum LeaderboardResult_t {
	LEADERBOARD_QUIT,
	LEADERBOARD_BACK_TO_MENU,
} LeaderboardResult;

typedef struct LeaderboardState_t {
	Leaderboard leaderboard;
	int page;
	int pagesCount;
	LeaderboardResult result;
} LeaderboardState;

void initLeaderboard(Leaderboard *leaderboard);

LeaderboardResult leaderboard(AssetManager*assetManager,RenderManager*renderManager);

void processInputs(LeaderboardState*state,int* quit);

void drawLeaderboard(SDL_Renderer*renderer,const Leaderboard * leaderboard,Point pos,SDL_Texture*charset,int currPage);

void drawPageControls(SDL_Renderer*renderer, SDL_Texture*charset, Point center,int currPage,int pagesCount);
#endif //DONKEY_KONG_LEADERBOARD_SCREEN_H
