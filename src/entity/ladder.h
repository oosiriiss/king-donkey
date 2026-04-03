
#ifndef DONKEY_KONG_LADDER_H
#define DONKEY_KONG_LADDER_H

// piksele
#define LADDER_WIDTH 24


#include "../util/geometry.h"

typedef enum LadderPart_t {
	LADDER_PART_NONE,
	LADDER_PART_TOP,
	LADDER_PART_MIDDLE,
	LADDER_PART_BOTTOM
} LadderPart;

typedef struct Ladder_t{
	EntityRect rect;
	EntityRect hitbox;
} Ladder;


typedef struct LadderArray_t {
	Ladder *ladders;
	size_t usedElements;
	size_t capacity;
} LadderArray;

void createLadder(LadderArray *ladders, int x, int y,int height);

LadderPart playerLadderCollision(const EntityRect*playerHitbox, const EntityRect *ladderRect);

LadderArray createLadderArray();
int ladderArrayPush(LadderArray *array, Ladder element);
void destroyLadderArray(LadderArray *array);

#endif //DONKEY_KONG_LADDER_H
