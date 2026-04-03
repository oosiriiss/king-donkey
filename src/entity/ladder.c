#include <malloc.h>
#include "ladder.h"
#include "../collision.h"
#include "SDL_log.h"

void createLadder(LadderArray *ladders, int x, int y, int height) {
	Ladder ladder = {
			.rect = {x, y, LADDER_WIDTH, height},
			.hitbox = {x + LADDER_WIDTH / 2 - 2, y, 4, height}
	};
	ladderArrayPush(ladders, ladder);
}

LadderArray createLadderArray() {
	LadderArray array;
	array.capacity = 10;
	array.usedElements = 0;
	array.ladders = malloc(sizeof(Ladder) * array.capacity);
	return array;
}
int ladderArrayPush(LadderArray *array, Ladder element) {
	if (array->usedElements >= array->capacity) {
		void *mallocResult = realloc(array->ladders, sizeof(Ladder) * array->capacity*2);
		if(mallocResult == NULL){
			return 0;
		}
		array->capacity *= 2;
		array->ladders = mallocResult;
	}
	array->ladders[array->usedElements++] = element;
	return 1;
}
void destroyLadderArray(LadderArray *array){
	free(array->ladders);
}


LadderPart playerLadderCollision(const EntityRect*playerHitbox, const EntityRect *ladderRect){
	if(AABBCollision(playerHitbox, ladderRect)){
		if(playerHitbox->y <= ladderRect->y){
			return LADDER_PART_TOP;
		}else if(playerHitbox->y +playerHitbox->height>= ladderRect->y + ladderRect->height - 15){
			return LADDER_PART_BOTTOM;
		}else{
			return LADDER_PART_MIDDLE;
		}
	}
	return LADDER_PART_NONE;
}