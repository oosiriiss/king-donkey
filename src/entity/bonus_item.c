#include <malloc.h>
#include "bonus_item.h"

BonusItemArray createBonusItemArray() {
	BonusItemArray array;
	array.size = 0;
	array.capacity = 10;
	array.items = malloc(sizeof(BonusItem) * array.capacity);
	return array;
}
int bonusItemArrayPush(BonusItemArray *array, BonusItem item) {
	if (array->size == array->capacity) {
		void*mallocResult =  realloc(array->items, sizeof(BonusItem) * array->capacity*2);
		if(mallocResult == NULL) {
			return -1;
		}
		array->items = mallocResult;
		array->capacity *= 2;
	}
	array->items[array->size++] = item;
	return array->size - 1;
}
void bonusItemArrayRemove(BonusItemArray *array, int index) {
	if (index < 0 || index >= array->size) {
		return;
	}
	for (int i = index; i < array->size - 1; ++i) {
		array->items[i] = array->items[i + 1];
	}
	array->size--;
}
void destroyBonusItemArray(BonusItemArray*array){
	free(array->items);
	array->items = NULL;
	array->size = 0;
	array->capacity = 0;
}
BonusItem createBonusItem(Point pos, int bonusScore) {
	return (BonusItem) {
			.rect = (EntityRect) {
					.x = pos.x,
					.y = pos.y,
					.width = BONUS_ITEM_WIDTH,
					.height = BONUS_ITEM_HEIGHT
			},
			.bonusScore = bonusScore
	};
}
