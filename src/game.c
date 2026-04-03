#include <stdio.h>
#include "game.h"
#include "SDL.h"
#include "render/render_game.h"
#include "constants.h"
#include "render/render_util.h"
#include "leaderboard.h"
#include "string.h"
#include <math.h>


float getDeltaTime(unsigned *t1) {
	unsigned t2 = SDL_GetTicks();
	float delta = (float) (t2 - *t1) * 0.001f;
	*t1 = t2;
	return delta;
}


GameResult gameLoop(AssetManager *assetManager, RenderManager *renderManager, int levelIndex) {
	Game game = createGame(assetManager, renderManager, levelIndex);

	double fpsTimer = 0;
	int frames = 0;
	float deltaTime;

	float deadTimer = 0;
	float winTimer = 0;

	unsigned t1 = SDL_GetTicks();

	while (game.state != QUIT && game.state != MENU) {

		deltaTime = getDeltaTime(&t1);

		processEvent(&game.player, &game);

		if (game.state == WIN) {
			winTimer += deltaTime;

			if (winTimer > 4) {
				if (game.level.id == LAST_LEVEL_ID)
					game.state = SAVE_SCORE_DIALOG;
				else
					loadLevel(&game, (game.level.id + 1) % 3, 1);
				winTimer = 0;
			}
		}
		if (game.state == PLAYING) {
			updateGame(&game, deltaTime);
			game.time += deltaTime;
		} else if (game.state == DEAD) {

			updatePlayerAnimation(&game.player, &game.assetManager->animationFrames, deltaTime);
			deadTimer += deltaTime;
			if (deadTimer > 4) {
				if (game.player.lives > 0)
					game.state = CONTINUE_DIALOG;
				else
					game.state = SAVE_SCORE_DIALOG;

				deadTimer = 0;
			}
		}
		drawGame(&game);

		if (game.state == CONTINUE_DIALOG) {
			continueGame(&game);
			t1 = SDL_GetTicks();
		} else if (game.state == SAVE_SCORE_DIALOG) {
			saveScore(&game);
			t1 = SDL_GetTicks();
		} else if (game.state == NICKNAME_INPUT_DIALOG) {
			inputName(&game);
			t1 = SDL_GetTicks();
		}

		if (fpsTimer > 1) {
			fpsTimer = 0;
			game.frames = frames;
			frames = 0;
		}
		frames++;
		fpsTimer += deltaTime;
	}
	destroyGame(&game);

	if (game.state == QUIT)
		return GAME_QUIT;
	else if (game.state == DEAD)
		return GAME_PLAYER_DEAD;
	return GAME_BACK_TO_MENU;
}
void continueGame(Game*game) {
	char text[50];
	sprintf(text, "Points scored: %d. Try again? (Y/N)", game->player.score.total + game->player.score.currentLevelScore);
	DialogResult r = dialog(game->renderManager->renderer,
	                        findTextureAsset(&game->assetManager->textures, CHARSET_TEXTURE_ID)->texture,
	                        text, 15);
	if (r == YES) {
		loadLevel(game, game->level.id, 1);
	}
	else
		game->state = SAVE_SCORE_DIALOG;
}

void saveScore(Game*game) {
	DialogResult r2 = dialog(game->renderManager->renderer,
	                         findTextureAsset(&game->assetManager->textures, CHARSET_TEXTURE_ID)->texture,
	                         "Save score? (Y/N)", 20);
	if (r2 == YES)
		game->state = NICKNAME_INPUT_DIALOG;
	else
		game->state = MENU;
}
void inputName(Game* game) {
	char nickBuf[MAX_NICKNAME_LEN] = {"\0"};
	DialogResult r = textInputDialog(game->renderManager->renderer,
	                                 findTextureAsset(&game->assetManager->textures, CHARSET_TEXTURE_ID)->texture,
	                                 nickBuf, MAX_NICKNAME_LEN, 20, "Enter nickname");

	if (r == YES) {
		LeaderboardEntry entry = {.score = game->player.score.total};
		memcpy(entry.name, nickBuf, MAX_NICKNAME_LEN);
		insertLeaderboardEntry(entry);
	}
	game->state = MENU;
}
void processEvent(Player *player, Game *game) {
	SDL_Event event;
	while (SDL_PollEvent(&event)) {
		switch (event.type) {
			case SDL_KEYDOWN:
				switch (event.key.keysym.sym) {
					case SDLK_ESCAPE:
						game->state = QUIT;
						break;
					case SDLK_q:
						game->state = MENU;
						break;
					case SDLK_UP:

						if(player->currentLadderPart == LADDER_PART_BOTTOM){
							player->state = PLAYER_CLIMBING;
						}
						if (player->currentLadderPart != LADDER_PART_NONE && player->state == PLAYER_CLIMBING){
							player->velocity.y = -LADDER_VELOCITY;
						}
						break;
					case SDLK_DOWN:
						if(player->currentLadderPart == LADDER_PART_TOP){
							player->state = PLAYER_CLIMBING;
						}
						if (player->currentLadderPart!= LADDER_PART_NONE && player->state == PLAYER_CLIMBING) {
							player->velocity.y = LADDER_VELOCITY;
						}
						break;
					case SDLK_SPACE:
						if (player->state != PLAYER_JUMPING && player->state != PLAYER_FALLING &&
						    player->state != PLAYER_CLIMBING) {
							player->velocity.y = JUMP_VELOCITY;
						}
						break;
					case SDLK_LEFT:
						if (player->state != PLAYER_CLIMBING) {
							player->velocity.x = -PLAYER_VELOCITY;
							player->horiDirection = LEFT;
						}
						break;
					case SDLK_RIGHT:
						if (player->state != PLAYER_CLIMBING) {
							player->velocity.x = PLAYER_VELOCITY;
							player->horiDirection = RIGHT;
						}
						break;
					case SDLK_1:
						loadLevel(game, 0, 1);
						break;
					case SDLK_2:
						loadLevel(game, 1, 1);
						break;
					case SDLK_3:
						loadLevel(game, 2, 1);
						break;
					default:
						break;
				}
				break;
			case SDL_KEYUP:
				switch (event.key.keysym.sym) {
					case SDLK_UP:
					case SDLK_DOWN:
						if (player->currentLadderPart != LADDER_PART_NONE) {
							player->velocity.y = 0;
						}
						break;
					case SDLK_LEFT:
					case SDLK_RIGHT:
							player->velocity.x = 0;
						break;
					default:
						break;
				}
				break;
			case SDL_QUIT:
				game->state = QUIT;
				break;
			default:
				break;
		}
	}
}

void updatePlayerAction(Player *player, char wasJumping, float deltaTime) {

	if ((player->currentLadderPart != LADDER_PART_NONE && player->state == PLAYER_CLIMBING) || player->state == PLAYER_HIT) {
		return;
	}
	if (player->velocity.y > 0)
		player->currentFallDuration += deltaTime;
	else
		player->currentFallDuration = 0;

	if (player->currentFallDuration >= 0.2) {
		player->state = PLAYER_FALLING;
	} else if (player->velocity.y < 0){
		player->state = PLAYER_JUMPING;
	}
	else if (!wasJumping) {
		if (player->velocity.x != 0 && player->velocity.y == 0) {
			player->state = PLAYER_WALKING;
		}
		if (player->velocity.x == 0 && player->velocity.y == 0)
			player->state = PLAYER_IDLE;
	}
}

void movePlayer(Player *player, float deltaTime) {

	player->rect.x += deltaTime * player->velocity.x;
	player->rect.y += deltaTime * player->velocity.y;

	if (player->rect.x + player->hitbox.width > SCREEN_WIDTH)
		player->rect.x = SCREEN_WIDTH - player->hitbox.width;
	else if (player->rect.x < 0)
		player->rect.x = 0;
	else if (player->rect.y < 0) {
		player->rect.y = 0;
		player->velocity.y = 0;
	} else if (player->rect.y > SCREEN_HEIGHT) {
		player->rect.y = SCREEN_HEIGHT - player->hitbox.height;
		player->velocity.y = 0;
	}

	player->hitbox.x = player->rect.x + player->rect.width / 2 - player->hitbox.width / 2;
	player->hitbox.y = player->rect.y + player->rect.height - player->hitbox.height;
}

void updateGame(Game *game, float deltaTime) {

	if(game->time > game->level.timeLimit){
		game->player.lives -=1;
		game->state = DEAD;
		return;
	}

	updateGorilla(&game->level.gorilla, &game->level.barrels, deltaTime, &game->assetManager->animationFrames);

	Player *player = &game->player;

	char wasJumping = (char) (player->velocity.y < 0);

	if (player->state != PLAYER_CLIMBING) {
		player->velocity.y += deltaTime * GRAVITY_ACCELERATION;
	}

	handlePlayerLadderCollision(&game->level.ladders, player);
	if (player->currentLadderPart == LADDER_PART_NONE || (player->currentLadderPart == LADDER_PART_BOTTOM && player->velocity.y > 0) || (player->currentLadderPart== LADDER_PART_TOP && player->state != PLAYER_CLIMBING)) {
		handlePlayerPlatformCollision(player, &game->level.platforms, deltaTime);
	}

	updateBarrels(&game->level.barrels, &game->level.platforms, deltaTime, game->level.barrelFinishRect);

	movePlayer(player, deltaTime);

	handlePlayerBonusItemCollision(player, &game->level.bonusItems);

	handlePlayerBarrelCollision(player, &game->level.barrels);

	updatePlayerAction(player, wasJumping, deltaTime);

	updatePlayerAnimation(player, &game->assetManager->animationFrames, deltaTime);

	checkWinCondition(game);

	if (player->state == PLAYER_HIT) {
		game->state = DEAD;
	}

	player->score.levelBonusPoints = LEVEL_COMPLETE_SCORE - ((int)((game->time/game->level.timeLimit)*LEVEL_COMPLETE_SCORE)/100)*100;
}

void checkWinCondition(Game *game) {
	if (AABBCollision(&game->player.hitbox, &game->level.finishRect)) {
		game->player.score.currentLevelScore += game->player.score.levelBonusPoints;
		game->player.score.total += game->player.score.currentLevelScore;
		game->player.score.currentLevelScore = 0;
		game->state = WIN;
	}
}


void handlePlayerBarrelCollision(Player *player, const BarrelArray *barrels) {

	EntityRectArray barrelHitBoxes = hitboxArrayFromBarrelsArray(barrels);

	for (int i = 0; i < barrelHitBoxes.usedElements; i++) {
		Barrel *barrel = &barrels->barrels[i];
		if (AABBCollision(&player->hitbox, &barrel->hitbox)) {
			player->state = PLAYER_HIT;
			player->lives -= 1;
			destroyEntityRectArray(&barrelHitBoxes);
			return;
		}

		// checking if player jumped over the barrel
		// creating temporary rect over the barrel to check for collisions
		if (!barrel->isPlayerJumpedOver && (player->state == PLAYER_JUMPING || player->state == PLAYER_FALLING)) {
			EntityRect verticalRay = (EntityRect) {
					.x = barrel->rect.x + barrel->rect.width / 2,
					.y = barrel->rect.y - 38,
					.width = 1,
					.height = 55,
			};
			if (AABBCollision(&player->hitbox, &verticalRay)) {
				barrel->isPlayerJumpedOver = 1;
				increasePlayerScore(&player->score, BARREL_JUMPED_POINTS);
			}
		}
	}
	destroyEntityRectArray(&barrelHitBoxes);
}

void increasePlayerScore(PlayerScore *score, int amount) {
	score->recent = amount;
	score->displayTimer = RECENT_POINTS_DISPLAY_DURATION;
	score->currentLevelScore += amount;
}


void handlePlayerPlatformCollision(Player *player, const PlatformTileArray *platformTiles, float deltaTime) {
	EntityRectArray platformHitboxes = hitboxArrayFromPlatformsArray(platformTiles);

	CollidedRectArray collidedRects = checkCollisions(&player->hitbox, &platformHitboxes, player->velocity, deltaTime);

	// resolving collision from the closest one and checking for collision again
	for (int i = 0; i < collidedRects.usedElements; i++) {

		EntityRect *currentRect = collidedRects.collidedRects[i].rect;

		Collision c = areRectsCollided(&player->hitbox, currentRect, player->velocity, deltaTime);
		if (c.isCollision) {
			// player came down the ladder
			if(player->state == PLAYER_CLIMBING && player->currentLadderPart == LADDER_PART_BOTTOM && player->velocity.y > 0){
				player->state = PLAYER_WALKING;
			}

			if (entityMovingOnTiltedPlatform(c.collisionNormal, player->hitbox, *currentRect) &&
			    player->state == PLAYER_WALKING){

				player->rect.y = currentRect->y - player->rect.height;

			}
			else
				player->velocity.x += c.collisionNormal.x * fabsf(player->velocity.x) * (1 - c.collisionRatio);

			player->velocity.y += c.collisionNormal.y * fabsf(player->velocity.y) * (1 - c.collisionRatio);
		}
	}

	destroyEntityRectArray(&platformHitboxes);
	destroyCollidedRectArray(&collidedRects);
}

void handlePlayerBonusItemCollision(Player *player, const BonusItemArray *bonusItems) {
	for (int i = 0; i < bonusItems->size; i++) {
		BonusItem *item = &bonusItems->items[i];
		if (AABBCollision(&player->hitbox, &item->rect)) {
			increasePlayerScore(&player->score, item->bonusScore);
			bonusItemArrayRemove((BonusItemArray *) bonusItems, i);
			return;
		}
	}

}

void handlePlayerLadderCollision(const LadderArray *const ladders, Player *const player) {
	// ladders do not need ray casting collision check aabb is enough

	for (int i = 0; i < ladders->usedElements; i++) {
		Ladder *ladder = &ladders->ladders[i];

		player->currentLadderPart = playerLadderCollision(&player->hitbox, &ladder->hitbox);


		if(player->currentLadderPart != LADDER_PART_NONE)
			return;
	}
	// no ladder collision found;
	player->currentLadderPart = LADDER_PART_NONE;
}


void updatePlayerAnimation(Player *player, AnimationAssetArray *animations, float deltaTime) {

	switch (player->state) {
		case PLAYER_IDLE:
			setAnimation(&player->animation, animations, PLAYER_WALKING_ANIMATION_ID);
			player->animation.currFrameIdx = 2;
			break;
		case PLAYER_WALKING:
			setAnimation(&player->animation, animations, PLAYER_WALKING_ANIMATION_ID);
			break;
		case PLAYER_JUMPING:
			setAnimation(&player->animation, animations, PLAYER_JUMP_ANIMATION_ID);
			break;
		case PLAYER_CLIMBING:
			setAnimation(&player->animation, animations, PLAYER_CLIMB_ANIMATION_ID);
			if (player->velocity.y == 0)
				player->animation.currFrameIdx = (int) player->animation.currFrameIdx % 2;
			break;
		case PLAYER_FALLING:
			setAnimation(&player->animation, animations, PLAYER_FALLING_ANIMATION_ID);
			break;
		case PLAYER_HIT:
			setAnimation(&player->animation, animations, PLAYER_DYING_ANIMATION_ID);
			break;
	}

	incrementAnimationIndex(&player->animation, PLAYER_ANIMATION_SPEED, deltaTime);
	player->score.displayTimer -= deltaTime;
}

Game createGame(AssetManager *assetManager, RenderManager *renderManager, int levelIndex) {
	Game game;
	game.state = PLAYING;
	game.frames = 0;
	game.time = 0;

	/////// GRAPHICS ///////
	game.renderManager = renderManager;
	game.assetManager = assetManager;
	/////// GRAPHICS ///////

	/////// ASSETS ///////
	createTexture(game.assetManager, "../assets/charset.bmp", CHARSET_TEXTURE_ID);
	createTexture(game.assetManager, "../assets/ladder.bmp", LADDER_TEXTURE_ID);
	createTexture(game.assetManager, "../assets/platform_tile.bmp", PLATFORM_TEXTURE_ID);
	createTexture(game.assetManager, "../assets/barrel.bmp", BARREL_TEXTURE_ID);
	createTexture(game.assetManager, "../assets/heart.bmp", HEART_TEXTURE_ID);
	createTexture(game.assetManager, "../assets/trophy.bmp", BONUS_ITEM_TEXTURE_ID);


	addAnimationFrames(game.renderManager->renderer, &game.assetManager->animationFrames,
	                   "../assets/player/mario_run.bmp", PLAYER_WALKING_ANIMATION_ID,
	                   3);
	addAnimationFrames(game.renderManager->renderer, &game.assetManager->animationFrames,
	                   "../assets/player/climb.bmp", PLAYER_CLIMB_ANIMATION_ID, 2);
	addAnimationFrames(game.renderManager->renderer, &game.assetManager->animationFrames, "../assets/player/jump.bmp",
	                   PLAYER_JUMP_ANIMATION_ID, 1);
	addAnimationFrames(game.renderManager->renderer, &game.assetManager->animationFrames, "../assets/player/fall.bmp",
	                   PLAYER_FALLING_ANIMATION_ID, 1);
	addAnimationFrames(game.renderManager->renderer, &game.assetManager->animationFrames,
	                   "../assets/player/dying.bmp", PLAYER_DYING_ANIMATION_ID, 4);

	// gorilla nimations
	addAnimationFrames(game.renderManager->renderer, &game.assetManager->animationFrames,
	                   "../assets/gorilla/dance.bmp", GORILLA_DANCE_ANIMATION_ID, 2);
	addAnimationFrames(game.renderManager->renderer, &game.assetManager->animationFrames,
	                   "../assets/gorilla/idle.bmp", GORILLA_IDLE_ANIMATION_ID, 1);
	addAnimationFrames(game.renderManager->renderer, &game.assetManager->animationFrames,
	                   "../assets/gorilla/throw.bmp", GORILLA_THROW_ANIMATION_ID, 1);
	addAnimationFrames(game.renderManager->renderer, &game.assetManager->animationFrames,
	                   "../assets/gorilla/hold_barrel.bmp", GORILLA_HOLD_BARREL_ANIMATION_ID, 1);

	SDL_Log("ASSETS_INITIALIZED");
	/////// ASSETS ///////
	game.player.score = (PlayerScore) {.total = 0, .recent = 0, .displayTimer = 0};
	game.player.lives = 3;
	loadLevel(&game, levelIndex, 0);
	SDL_Log("LEVEL_INITIALIZED");
	/////// LEVEL //////
	////// PLAYER //////

	SDL_Log("PLAYER_INITIALIZED");
	////// PLAYER ///////
	return game;
}

void resetPlayer(Player *player, Point startingPos, AnimationAsset *animationAsset) {
	player->rect = (EntityRect) {.x = (float) startingPos.x, .y = (float) startingPos.y, .width = 40, .height = 40};
	player->hitbox = (EntityRect) {.x = 150, .y = 300, .width = 30, .height = 40};
	player->velocity = (Vector2D) {.x = 0, .y = 0};
	player->animation = (Animation) {.currFrameIdx = 0, .animationAsset = animationAsset};
	player->state = PLAYER_IDLE;
	player->currentFallDuration = 0;
	player->score.currentLevelScore = 0;
	player->currentLadderPart = LADDER_PART_NONE;
	// total points shouldn't change
	player->score.displayTimer = 0;
	player->score.recent = 0;
}


void destroyGame(Game *game) {
	destroyLevel(&game->level);
}


void loadLevel(Game *game, int index, int destroyOldLevel) {
	Level level = loadLevelFromFile(index);
	game->state = PLAYING;
	game->time = 0;
	if (destroyOldLevel)
		destroyLevel(&game->level);
	initGorilla(&level.gorilla, level.gorillaPos, level.gorillaDir,
	            arrayFindAnimationTexture(&game->assetManager->animationFrames, GORILLA_IDLE_ANIMATION_ID));
	resetPlayer(&game->player, point(level.playerStartPos.x, level.playerStartPos.y),
	            arrayFindAnimationTexture(&game->assetManager->animationFrames, PLAYER_WALKING_ANIMATION_ID));
	game->level = level;
}
