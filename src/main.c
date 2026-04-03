#include <stdio.h>
#include "game.h"
#include "screens/menu.h"
#include "leaderboard.h"
#include "screens/leaderboard_screen.h"
#include "screens/choose_level.h"


typedef enum Screen_t {
	SCREEN_MAIN_MENU,
	SCREEN_GAME,
	SCREEN_LEADERBOARD,
	SCREEN_CHOOSE_LEVEL,
	EXIT
} Screen;

int main(int argc, char *argv[]){

	RenderManager renderManager =  createRenderManager();

	AssetManager assetManager = createAssetManager(renderManager.renderer);
	Screen screen = SCREEN_MAIN_MENU;

	int selectedLevel = 0;

	while(screen != EXIT) {
		switch(screen){
			case SCREEN_MAIN_MENU:
				MenuOption choice = menu(&assetManager,&renderManager);
				if(choice == MENU_START_GAME)
					screen = SCREEN_GAME;
				else if(choice == MENU_LEADERBOARD)
					screen = SCREEN_LEADERBOARD;
				else if(choice == MENU_CHOOSE_LEVEL)
					screen = SCREEN_CHOOSE_LEVEL;
				else if(choice == MENU_QUIT_GAME)
					screen = EXIT;
				break;
			case SCREEN_LEADERBOARD:
				LeaderboardResult r = leaderboard(&assetManager,&renderManager);
				if(r == LEADERBOARD_QUIT)
					screen = EXIT;
				else if(r == LEADERBOARD_BACK_TO_MENU)
					screen = SCREEN_MAIN_MENU;
				break;
			case SCREEN_GAME:
				GameResult result = gameLoop(&assetManager,&renderManager,selectedLevel);
				if(result == GAME_PLAYER_DEAD)
					screen = SCREEN_MAIN_MENU;
				else if(result == GAME_QUIT)
					screen = EXIT;
				else if(result == GAME_PLAYER_WON)
					screen = SCREEN_LEADERBOARD;
				else if (result == GAME_BACK_TO_MENU)
					screen = SCREEN_MAIN_MENU;
				break;
			case SCREEN_CHOOSE_LEVEL:
				ChooseLevelResult clr = chooseLevel(&assetManager,&renderManager);
				if(clr.option == CHOOSE_LEVEL_QUIT)
					screen = EXIT;
				else if(clr.option == CHOOSE_LEVEL_BACK_TO_MENU)
					screen = SCREEN_MAIN_MENU;
				else if(clr.option == CHOOSE_LEVEL_START_GAME) {
					selectedLevel = clr.levelIndex;
					screen = SCREEN_GAME;
				}
			case EXIT:
				break;
		}
	}
	destroyAssetManager(&assetManager);
	destroyRendermanager(&renderManager);
	SDL_Quit();
	return 0;

}
