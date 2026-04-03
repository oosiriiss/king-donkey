#include <string.h>
#include "menu.h"
#include "../render/render_util.h"


MenuOption menu(AssetManager *assetManager, RenderManager *renderManager) {
	Menu menu;
	SDL_Log("initing menu");
	initMenu(&menu, assetManager, renderManager);

	SDL_Log("menu initialized");


	while (menu.state == MENU_RUNNING) {
		handleInputs(&menu);
		drawMenu(&menu);
	}
	if (menu.state == MENU_OPTION_SELECTED) {
		return menu.menuItems[menu.selectedIdx].option;
	}
	return MENU_QUIT_GAME;
}


void drawMenu(const Menu *const menu) {
	SDL_Renderer *renderer = menu->renderManager->renderer;
	SDL_Texture *charset = findTextureAsset(&menu->assetManager->textures, CHARSET_TEXTURE_ID)->texture;

	SDL_RenderClear(renderer);

	SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
	drawStringCentered(renderer, SCREEN_WIDTH / 2, 10, "King donkey", charset, 50);
	drawMenuOptions(renderer, menu->menuItems,point(SCREEN_WIDTH/2,100), charset,menu->selectedIdx);

	SDL_RenderPresent(renderer);
}

void drawMenuOptions(SDL_Renderer *renderer, const MenuItem menuItems[MENU_ITEMS_COUNT],Point pos , SDL_Texture *charset,
                     int selectedIdx) {

	for (int i = 0; i < MENU_ITEMS_COUNT; i++) {

		int y = pos.y + i * (MENU_ITEM_HEIGHT + MENU_ITEM_SPACING + 2*MENU_ITEM_PADDING)  +MENU_ITEM_PADDING;

		drawStringCentered(renderer, pos.x, y, menuItems[i].text, charset,
		                   MENU_ITEM_FONT_SIZE);

		if (i == selectedIdx) {
			int textLenPx = strlen(menuItems[i].text) *MENU_ITEM_FONT_SIZE;

			SDL_SetRenderDrawColor(renderer, 255, 0,0, 255);

			SDL_RenderDrawRect(renderer, &(SDL_Rect) {
					.x = pos.x - MENU_ITEM_PADDING -1- textLenPx/2,
					.y = y - MENU_ITEM_PADDING -1,
					.w = textLenPx+2*MENU_ITEM_PADDING +2,
					.h = MENU_ITEM_HEIGHT +2*MENU_ITEM_PADDING +2
			});
			SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
		}
	}
	SDL_RenderPresent(renderer);
}

void handleInputs(Menu *menu) {
	SDL_Event event;
	while (SDL_PollEvent(&event)) {
		switch (event.type) {
			case SDL_KEYDOWN:
				switch (event.key.keysym.sym) {
					case SDLK_UP:
						changeSelectedItem(menu, menu->selectedIdx - 1);
						break;
					case SDLK_DOWN:
						changeSelectedItem(menu, menu->selectedIdx + 1);
						break;
					case SDLK_RETURN:
						menu->state = MENU_OPTION_SELECTED;
						break;
					default:
						break;
				}
				break;
			case SDL_QUIT:
				menu->state = MENU_QUIT;
				break;
			default:
				break;
		}
	}
}

void changeSelectedItem(Menu *menu, int item) {
	if (item < 0) {
		item = 0;
	} else if (item >= MENU_ITEMS_COUNT) {
		item = MENU_ITEMS_COUNT - 1;
	}
	menu->selectedIdx = item;
}

void initMenu(Menu *menu, AssetManager *assetManager, RenderManager *renderManager) {
	menu->assetManager = assetManager;
	menu->renderManager = renderManager;
	menu->state = MENU_RUNNING;
	menu->selectedIdx = 0;
	createTexture(assetManager, "../assets/charset.bmp", CHARSET_TEXTURE_ID);

	menu->menuItems[0].option = MENU_START_GAME;
	menu->menuItems[0].text = "Start Game";
	menu->menuItems[1].option = MENU_LEADERBOARD;
	menu->menuItems[1].text = "Leaderboard";
	menu->menuItems[2].option = MENU_CHOOSE_LEVEL;
	menu->menuItems[2].text = "Choose Level";
	menu->menuItems[3].option = MENU_QUIT_GAME;
	menu->menuItems[3].text = "Quit Game";
}
