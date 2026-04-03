#ifndef DONKEY_KONG_RENDER_GAME_H
#define DONKEY_KONG_RENDER_GAME_H

#include "SDL_render.h"
#include "../game.h"

// rozmiary w pikselach
#define TILE_SIZE 24
#define BARREL_SIZE 30



// ANIMATIONS
#define PLAYER_ANIMATION_SPEED (10)

void drawPlayer(SDL_Renderer *renderer, const Player *player);

void drawRecentPoints(SDL_Renderer *renderer, Point pos, const PlayerScore *score, SDL_Texture *charset);

void drawPlatforms(SDL_Renderer *renderer, const PlatformTileArray *platforms, SDL_Texture *platformTexture);

void drawLadders(SDL_Renderer *renderer, const LadderArray *ladders, SDL_Texture *ladderTexture);

void drawGame(const Game *game);

void drawTopBar(SDL_Renderer *renderer, SDL_Texture *charset, short time, int frames, int score, int lives,
                SDL_Texture *heartTexture, int bonusPoints);

void drawBarrels(SDL_Renderer *renderer, const BarrelArray *barrels, SDL_Texture *barrelTexture);

void drawGorilla(SDL_Renderer *renderer, const Gorilla *gorilla);


void drawBonusItems(SDL_Renderer *renderer, const BonusItemArray *bonusItems, SDL_Texture *bonusItemTexture);

#endif //DONKEY_KONG_RENDER_GAME_H
