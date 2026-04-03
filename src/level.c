#include <stdio.h>
#include <tchar.h>
#include "level.h"

#define NEW_LEVEL_TOKEN "L"
#define PLAYER_START_POS_TOKEN "P"
#define PLATFORM_TOKEN "p"
#define LADDER_TOKEN "l"
#define BARREL_TOKEN "b"
#define BONUS_ITEM_TOKEN "t"
#define GORILLA_TOKEN "G"
#define FINISH_TOKEN "F"
#define BARREL_END_TOKEN "B"

void initLevel(Level*level){
	level->platforms = createPlatformTileArray();
	level->ladders = createLadderArray();
	level->barrels = createBarrelArray();
	level->bonusItems = createBonusItemArray();
	level->gorillaPos = point(0,0);
	level->playerStartPos = point(0,0);
}
int power10(int n){
	int result = 1;
	for(int i = 0;i < n;++i){
		result *= 10;
	}
	return result;
}
int tokenHash(char*token){
	int hash = 0;
	int len = strlen(token);
	for(int i = 0;i < len;++i){
		hash += token[i] * power10(len - i);
	}
	return hash;
}
void loadPlayerPos(char*rest,Level*level){

	int percentageX,percentageY;

	sscanf_s(rest, "%d %d", &percentageX, &percentageY);

	level->playerStartPos.x = (int)(percentageX * level->width *0.01);
	level->playerStartPos.y = (int)(percentageY * level->height *0.01);
}
void loadPlatform(char*rest,Level*level){
	Point beginPercentage, endPercentage;
	sscanf_s(rest, "%d %d %d %d", &beginPercentage.x, &beginPercentage.y, &endPercentage.x, &endPercentage.y);



	int startX = (int)(beginPercentage.x * level->width * 0.01);
	int startY = (int)(beginPercentage.y * level->height * .01);
	int endX = (int)(endPercentage.x * level->width  * 0.01);
	int endY = (int)(endPercentage.y * level->height * 0.01);

	createPlatform(&level->platforms, startX, startY, endX, endY);
}
void loadLadder(char*rest,Level*level){
	int percentageX,percentageY,percentageHeight;

	sscanf_s(rest, "%d %d %d", &percentageX,&percentageY,&percentageHeight);

	int x = (int)(percentageX * level->width * 0.01);
	int y = (int)(percentageY * level->height * 0.01);
	int height = (int)(percentageHeight * level->height * 0.01);

	createLadder(&level->ladders,x,y,height);
}
void loadBarrel(char*rest,Level*level){
	int percentageX,percentageY;
	HorizontalDirection dir;
	sscanf_s(rest, "%d %d %d", &percentageX,&percentageY,&dir);

	int x = (int)(percentageX * level->width * 0.01);
	int y = (int)(percentageY * level->height * 0.01);

	barrelArrayPush(&level->barrels,createBarrel(point(x,y),dir));
}
void loadBonusItem(char*rest,Level*level){
	int percentageX,percentageY,points;
	sscanf_s(rest, "%d %d %d", &percentageX,&percentageY,&points);

	int x = (int)(percentageX * level->width * 0.01);
	int y = (int)(percentageY * level->height * 0.01);

	bonusItemArrayPush(&level->bonusItems, createBonusItem(point(x,y),points));
}
void loadGorillaPos(char*rest,Level*level){

	int percentageX,percentageY;

	sscanf_s(rest, "%d %d %d", &percentageX, &percentageY, &level->gorillaDir);

	level->gorillaPos.x = (int)(percentageX * level->width * 0.01f);
	level->gorillaPos.y = (int)(percentageY * level->height * 0.01f);

}
void loadFinish(char*rest,Level*level){
	int percentageX,percentageY,percentageWidth,percentageHeight;
	sscanf_s(rest, "%d %d %d %d", &percentageX,&percentageY,&percentageWidth,&percentageHeight);

	int x = (int)(percentageX * level->width * 0.01);
	int y = (int)(percentageY * level->height * 0.01);
	int w = (int)(percentageWidth * level->width * 0.01);
	int h = (int)(percentageHeight * level->height * 0.01);

	level->finishRect = (EntityRect) {x,y,w,h};
}
void loadBarrelFinish(char*rest,Level*level){
	int percentageX,percentageY,percentageWidth,percentageHeight;
	sscanf_s(rest, "%d %d %d %d", &percentageX,&percentageY,&percentageWidth,&percentageHeight);

	int x = (int)(percentageX * level->width * 0.01);
	int y = (int)(percentageY * level->height * 0.01);
	int w = (int)(percentageWidth * level->width * 0.01);
	int h = (int)(percentageHeight * level->height * 0.01);

	level->barrelFinishRect = (EntityRect) {x,y,w,h};
}
// wczytanie poziomu z pliku znajdujacego sie w assets/levels.txt
// koordynaty obiektow w pilku zapisane sa jako procent szerokosci i wysokosci daanego poziomu
Level loadLevelFromFile(int index){
	FILE* fp = NULL;
	if(fopen_s(&fp, "../assets/levels.txt", "r")){
		printf("Error opening file");
		return (Level){0};
	}
	Level level;
	initLevel(&level);
	level.timeLimit = 10*(index+5);
	char line[256];
	char *token;
	int tHash;
	char *rest;
	int levelCounter = 0;

	char skip = 0;

	while(!feof(fp)){
		if(fgets(line,256,fp) == NULL){
			break;
		}
		// removing \n charcter
		line[strcspn(line, "\n")] = 0;

		token = strtok_s(line, " ", &rest);
		tHash = tokenHash(token);

		if(tHash != tokenHash(NEW_LEVEL_TOKEN) && skip){
			continue;
		}

		if(tHash == tokenHash(NEW_LEVEL_TOKEN)) {
			skip = 0;
			if (levelCounter < index)
				skip = 1;
			else if(levelCounter == index) {
				unsigned short x,y;
				sscanf_s(rest, "%hu %hu", &x,&y);
				level.id = index;
				level.width = x;
				level.height = y;
			}
			else if(levelCounter  > index) {
				break;
			}
			levelCounter++;
		}
		else if (tHash == tokenHash(PLAYER_START_POS_TOKEN)) {
			loadPlayerPos(rest,&level);
		}
		else if (tHash == tokenHash(PLATFORM_TOKEN)) {
			loadPlatform(rest,&level);
		}
		else if (tHash == tokenHash(LADDER_TOKEN)) {
			loadLadder(rest,&level);
		}
		else if (tHash == tokenHash(BARREL_TOKEN)) {
			loadBarrel(rest,&level);
		}
		else if (tHash == tokenHash(BONUS_ITEM_TOKEN)) {
			loadBonusItem(rest,&level);
		}
		else if (tHash == tokenHash(GORILLA_TOKEN)) {
			loadGorillaPos(rest,&level);
		}
		else if (tHash == tokenHash(FINISH_TOKEN)) {
			loadFinish(rest,&level);
		}else if(tHash == tokenHash(BARREL_END_TOKEN)){
			loadBarrelFinish(rest,&level);
		}
	}
	fclose(fp);
	return level;
}

void destroyLevel(Level *level) {
	destroyPlatformTileArray(&level->platforms);
	destroyLadderArray(&level->ladders);
	destroyBarrelArray(&level->barrels);
	destroyBonusItemArray(&level->bonusItems);
}