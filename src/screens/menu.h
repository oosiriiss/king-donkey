//
// Created by oosir on 10.01.2024.
//

#ifndef DONKEY_KONG_MENU_H
#define DONKEY_KONG_MENU_H
#include "../render/asset_manager.h"
#include "../render/render_manager.h"
#include "../leaderboard.h"
#include "../util/geometry.h"


// ilosc opcji w menu
#define MENU_ITEMS_COUNT 4
// wysokosc opcji w menu w pikselach
#define MENU_ITEM_HEIGHT 20
// odstep miedzy ramka a tekstem w pikselach
#define MENU_ITEM_PADDING 10
// odstep miedzy opcjami w menu w pikselach
#define MENU_ITEM_SPACING 10
// rozmiar czcionki w pikselach
#define MENU_ITEM_FONT_SIZE 20


typedef enum MenuOption_t {
	MENU_START_GAME,
	MENU_LEADERBOARD,
	MENU_CHOOSE_LEVEL,
	MENU_QUIT_GAME,
} MenuOption;
typedef struct MenuItem_t {
	MenuOption option;
	char* text;
} MenuItem;

typedef enum MenuState_t {
	MENU_RUNNING,
	MENU_OPTION_SELECTED,
	MENU_QUIT,
} MenuState;

typedef struct Menu_t {
	AssetManager * assetManager;
	RenderManager * renderManager;
	MenuState state;
	MenuItem menuItems[MENU_ITEMS_COUNT];
	int selectedIdx;
} Menu;

void drawMenu(const Menu* menu);

MenuOption menu(AssetManager*assetManager,RenderManager*renderManager);

void drawMenuOptions(SDL_Renderer * renderer,const MenuItem menuItems[MENU_ITEMS_COUNT],Point pos,SDL_Texture *charset,int selectedIdx);

void initMenu(Menu*menu,AssetManager*assetManager,RenderManager*renderManager);

void handleInputs(Menu*menu);

void changeSelectedItem(Menu *menu,int item);

#endif //DONKEY_KONG_MENU_H
