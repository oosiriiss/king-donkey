//
// Created by oosir on 27.12.2023.
//

#ifndef DONKEY_KONG_GAME_H
#define DONKEY_KONG_GAME_H

#define LADDER_VELOCITY 120
#define PLAYER_VELOCITY 150
// jump height
#define JUMP_VELOCITY (-250)
#define RECENT_POINTS_DISPLAY_DURATION 1
#define BARREL_JUMPED_POINTS 100
#define LEVEL_COMPLETE_SCORE 5000

// player invicibility after hit duration in seconds
#define PLAYER_INVINCIBLE_DURATION 1

// Gorilla



#include "render/asset_manager.h"
#include "collision.h"
#include "render/render_manager.h"
#include "level.h"

typedef struct PlayerScore_t {
	int total;
	int currentLevelScore;
	float displayTimer;
	int recent;
	int levelBonusPoints;
} PlayerScore;

typedef enum PlayerAction_t {
	PLAYER_IDLE,
	PLAYER_WALKING,
	PLAYER_JUMPING,
	PLAYER_CLIMBING,
	PLAYER_FALLING,
	PLAYER_HIT
}PlayerState;

typedef struct {
	EntityRect rect;
	EntityRect hitbox;
	Vector2D velocity;
	Animation animation;
    HorizontalDirection horiDirection;
	PlayerState  state;
	PlayerScore score;
	float currentFallDuration;
	LadderPart currentLadderPart;
	char lives;
} Player;

typedef enum GameState_t {
    QUIT,
	MENU,
	CONTINUE_DIALOG,
	SAVE_SCORE_DIALOG,
	NICKNAME_INPUT_DIALOG,
    PLAYING,
    DEAD,
    WIN,
}GameState;

typedef struct {
	GameState state;
	Player player;
	AssetManager *assetManager;
	RenderManager *renderManager;
	Level level;
    float time;
    int frames;
} Game;

typedef enum GameResult_t {
	GAME_PLAYER_WON,
	GAME_PLAYER_DEAD,
	GAME_BACK_TO_MENU,
	GAME_QUIT
} GameResult;



GameResult gameLoop(AssetManager*assetManager,RenderManager*renderManager,int levelIndex);

Game createGame( AssetManager*assetManager, RenderManager*renderManager,int levelIndex);

void destroyGame(Game *game);
void processEvent(Player*player,Game*game);
void updateGame(Game *game, float deltaTime);
void checkWinCondition(Game* game);

void handlePlayerPlatformCollision(Player*player, const PlatformTileArray * platforms, float deltaTime);
void handlePlayerLadderCollision(const LadderArray * ladders, Player * player);
void updatePlayerAnimation(Player *player,AnimationAssetArray *animations, float deltaTime);
void updatePlayerAction(Player*player,char wasJumping,float deltaTime);
void handlePlayerBarrelCollision(Player*player, const BarrelArray * barrels);
void handlePlayerBonusItemCollision(Player*player, const BonusItemArray * bonusItems);

void movePlayer(Player *player, float deltaTime);
void resetPlayer(Player*player, Point startingPos, AnimationAsset* animationAsset);
void increasePlayerScore(PlayerScore * score, int amount);

void loadLevel(Game * game, int index,int destroyOlfLevel);

void continueGame(Game*game);
void saveScore(Game*game);
void inputName(Game*game);

#endif //DONKEY_KONG_GAME_H