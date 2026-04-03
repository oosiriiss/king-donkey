#include <stdio.h>
#include <string.h>
#include "render_game.h"
#include "../constants.h"
#include "render_util.h"


void drawBonusItems(SDL_Renderer *renderer, const BonusItemArray *bonusItems, SDL_Texture *bonusItemTexture) {
	for (int i = 0; i < bonusItems->size; ++i) {
		BonusItem *bonusItem = &bonusItems->items[i];
		SDL_Rect bonusItemRect = entityRectToSDL_Rect(bonusItem->rect);
		SDL_RenderCopy(renderer, bonusItemTexture, NULL, &bonusItemRect);
	}

}

void drawPlayer(SDL_Renderer *renderer, const Player *const player) {
	AnimationAsset *animationAsset = player->animation.animationAsset;

	SDL_Rect destRect = entityRectToSDL_Rect(player->rect);

	SDL_Rect srcRect = {
			animationAsset->frameWidth * (int) player->animation.currFrameIdx,
			0,
			(int) animationAsset->frameWidth,
			(int) animationAsset->frameHeight
	};
	SDL_RendererFlip flip = player->horiDirection > 0 ? SDL_FLIP_HORIZONTAL : SDL_FLIP_NONE;

	SDL_RenderCopyEx(renderer, animationAsset->texture, &srcRect, &destRect, 0, NULL, flip);
	// points above head of player
}

void drawRecentPoints(SDL_Renderer *renderer, Point pos, const PlayerScore *score, SDL_Texture *charset) {
	if (score->displayTimer <= 0) return;

	char pointsStr[6];
	_itoa_s(score->recent, pointsStr, 6, 10);
	drawStringCentered(renderer, pos.x, pos.y, pointsStr, charset, 8);

}

void drawPlatforms(SDL_Renderer *renderer, const PlatformTileArray *const platformTiles, SDL_Texture *platformTexture) {

	// division cache 1/0.0018
	const float radToDegCache = 55.555555555555f;

	for (int j = 0; j < platformTiles->usedElements; ++j) {
		PlatformTile *tile = &platformTiles->tiles[j];
		SDL_Rect tileRect = entityRectToSDL_Rect(tile->rect);

		float angleDegrees = tile->tiltAngleRadians * radToDegCache;


		SDL_RenderCopyEx(renderer, platformTexture, NULL, &tileRect, angleDegrees, NULL, SDL_FLIP_NONE);
	}
}

void drawLadders(SDL_Renderer *renderer, const LadderArray *ladders, SDL_Texture *ladderTexture) {
	for (int i = 0; i < ladders->usedElements; ++i) {
		Ladder *ladder = &ladders->ladders[i];
		SDL_Rect ladderRect = entityRectToSDL_Rect(ladder->rect);
		SDL_RenderSetClipRect(renderer, &ladderRect);

		int tileCount = ladderRect.h / TILE_SIZE;
		for (int j = 0; j < tileCount; ++j) {
			SDL_Rect tileRect = {
					ladderRect.x,
					ladderRect.y + j * TILE_SIZE,
					TILE_SIZE,
					TILE_SIZE};
			SDL_RenderCopy(renderer, ladderTexture, NULL, &tileRect);
		}
		if (ladderRect.h % TILE_SIZE != 0) {
			SDL_Rect tileRect = {
					ladderRect.x,
					ladderRect.y + tileCount * TILE_SIZE,
					TILE_SIZE,
					ladderRect.h % TILE_SIZE};
			SDL_RenderCopy(renderer, ladderTexture, NULL, &tileRect);
		}
	}
	SDL_RenderSetClipRect(renderer, NULL);

}

void drawBarrels(SDL_Renderer *renderer, const BarrelArray *barrels, SDL_Texture *barrelTexture) {
	for (int i = 0; i < barrels->usedElements; ++i) {
		Barrel *barrel = &barrels->barrels[i];
		SDL_Rect barrelRect = entityRectToSDL_Rect(barrel->rect);
		SDL_RenderCopyEx(renderer, barrelTexture, NULL, &barrelRect, barrel->rotationDegrees, NULL, SDL_FLIP_NONE);
	}
}

void drawGorilla(SDL_Renderer *renderer, const Gorilla *gorilla) {
	AnimationAsset *animationAsset = gorilla->animation.animationAsset;

	SDL_Rect destRect = entityRectToSDL_Rect(gorilla->rect);

	SDL_Rect srcRect = {
			animationAsset->frameWidth * (int) gorilla->animation.currFrameIdx,
			0,
			(int) animationAsset->frameWidth,
			(int) animationAsset->frameHeight
	};
	SDL_RendererFlip flip = gorilla->horiDirection > 0 ? SDL_FLIP_HORIZONTAL : SDL_FLIP_NONE;

	SDL_RenderCopyEx(renderer, animationAsset->texture, &srcRect, &destRect, 0, NULL, flip);

}

void drawGame(const Game *const game) {
	SDL_Renderer *renderer = game->renderManager->renderer;
	AssetManager *assetManager = game->assetManager;
	const Player *player = &game->player;
	Level level = game->level;
	SDL_Texture *charset = findTextureAsset(&assetManager->textures, CHARSET_TEXTURE_ID)->texture;

	SDL_RenderClear(renderer);

	// background
	SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
	for (int i = 0; i < SCREEN_HEIGHT; ++i) {
		SDL_RenderDrawLine(renderer, 0, i, SCREEN_WIDTH, i);
	}

	drawTopBar(renderer, charset,game->time,
	           game->frames, player->score.total + player->score.currentLevelScore, player->lives,
	           findTextureAsset(&game->assetManager->textures, HEART_TEXTURE_ID)->texture,
			   player->score.levelBonusPoints);

	drawPlatforms(renderer, &level.platforms,
	              findTextureAsset(&assetManager->textures, PLATFORM_TEXTURE_ID)->texture);

	drawLadders(renderer, &level.ladders,
	            findTextureAsset(&assetManager->textures, LADDER_TEXTURE_ID)->texture);

	drawBarrels(renderer, &level.barrels,
	            findTextureAsset(&assetManager->textures, BARREL_TEXTURE_ID)->texture);

	drawPlayer(renderer, player);

	drawRecentPoints(renderer, point(player->rect.x + player->rect.width / 2, player->rect.y - 10),
	                 &player->score, charset);

	drawGorilla(renderer, &level.gorilla);

	drawBonusItems(renderer, &level.bonusItems,
	               findTextureAsset(&assetManager->textures, BONUS_ITEM_TEXTURE_ID)->texture);
	// finish area
	SDL_SetRenderDrawColor(renderer, 0, 255, 0, 80);
	SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);

	drawRectangle(renderer, level.finishRect.x, level.finishRect.y, level.finishRect.width, level.finishRect.height);

//	drawHitboxes(renderer, &level.platforms, &game->level.ladders, &game->level.barrels,
//	             player);

	if (game->state == WIN) {
		if (game->level.id == LAST_LEVEL_ID)
			alert(renderer, charset,
			      "Game finished!", 30);
		else
			alert(renderer, charset,
			      "Level complete!", 30);
	} else if (game->state == DEAD) {
		if(game->time > game->level.timeLimit)
			alert(renderer, charset,
			      "Time limit exceeded!", 30);
		else
			alert(renderer, charset,
		      "You died!", 30);
	}
	SDL_RenderPresent(renderer);
}

void drawTopBar(SDL_Renderer *renderer, SDL_Texture *charset, short time, int frames, int score, int lives,
                SDL_Texture *heartTexture,int bonusPoints) {
	char text[128];
	SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
	//	drawRectangle(screen, 0, 0, 640, 16, czarny, white);
	int fontSize = 12;
	sprintf(text, "Current time:%hd", time);
	drawString(renderer, 5, 20, text, charset, fontSize);
	sprintf(text, "Bonus points:%d", bonusPoints);
	drawString(renderer, SCREEN_WIDTH - strlen(text)*fontSize - 10, 60, text, charset, fontSize);
	sprintf(text, "FPS:%d", frames);
	drawString(renderer, 5, 25 + fontSize, text, charset, fontSize);
	sprintf(text, "Score:%d", score);
	drawString(renderer, 5, 30 + 2 * fontSize, text, charset, fontSize);
	for (int i = 0; i < lives; ++i) {
		SDL_Rect destRect = {i * 40 + SCREEN_WIDTH - 120, 10, 32, 32};
		SDL_RenderCopy(renderer, heartTexture, NULL, &destRect);
	}
}
