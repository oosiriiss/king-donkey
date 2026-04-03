
#ifndef DONKEY_KONG_BONUS_ITEM_H
#define DONKEY_KONG_BONUS_ITEM_H

// piksele
#define BONUS_ITEM_WIDTH 24
// piksele
#define BONUS_ITEM_HEIGHT 24

#include "../util/geometry.h"

typedef struct BonusItem_t {
	EntityRect rect;
	int bonusScore;
} BonusItem;

typedef struct BonusItemArray_t {
	BonusItem *items;
	int size;
	int capacity;

}BonusItemArray;

BonusItem createBonusItem(Point pos, int bonusScore);

BonusItemArray createBonusItemArray();
int bonusItemArrayPush(BonusItemArray *array, BonusItem item);
void bonusItemArrayRemove(BonusItemArray *array, int index);
void destroyBonusItemArray(BonusItemArray *array);


#endif //DONKEY_KONG_BONUS_ITEM_H
