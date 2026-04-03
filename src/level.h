
#ifndef DONKEY_KONG_LEVEL_H
#define DONKEY_KONG_LEVEL_H


#include "util/geometry.h"
#include "entity/platform.h"
#include "entity/ladder.h"
#include "entity/barrel.h"
#include "entity/bonus_item.h"
#include "entity/gorilla.h"
// indeks ostatniego zaimplementowanego poziomu liczony od 0
#define LAST_LEVEL_ID 2

typedef struct {
	short id;
	Point playerStartPos;
	PlatformTileArray platforms;
	LadderArray ladders;
	EntityRect finishRect;
	EntityRect barrelFinishRect;
	BarrelArray barrels;
	BonusItemArray bonusItems;
	Gorilla gorilla;
	Point gorillaPos;
	HorizontalDirection gorillaDir;
	unsigned short width;
	unsigned short height;
	short timeLimit;
} Level;



Level loadLevelFromFile(int index);
void destroyLevel(Level * level);
#endif //DONKEY_KONG_LEVEL_H
