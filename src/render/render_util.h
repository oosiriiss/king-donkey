#ifndef DONKEY_KONG_RENDER_UTIL_H
#define DONKEY_KONG_RENDER_UTIL_H
#include "SDL_render.h"

// kod znaku strzalki w ASCII
#define ARROW_LEFT_CHAR 0x11
#define ARROW_RIGHT_CHAR 0x10

// piksele
#define ALERT_PADDING 50
// piksele
#define INPUT_PADDING 50

void drawString(SDL_Renderer *renderer, int x, int y, const char *text,
                SDL_Texture *charset,int fontSize);
void drawStringCentered(SDL_Renderer *renderer, int x, int y, const char *text,
                SDL_Texture *charset,int fontSize);
void drawSurface(SDL_Surface *surface, SDL_Surface *sprite, int x, int y);

void drawPixel(SDL_Surface *surface, int x, int y, Uint32 color);

void drawLine(SDL_Surface *surface, int x, int y, int l, int dx, int dy, Uint32 color);

void drawRectangle(SDL_Renderer *renderer, int x, int y, int l, int k);

void drawChar(SDL_Renderer *renderer, int x, int y, char charCode, SDL_Texture *charset,int fontSize);

void alert(SDL_Renderer *renderer, SDL_Texture *charset, const char *text,int fontSize);

typedef enum DialogResult_t {
	YES,
	NO
} DialogResult;

DialogResult dialog(SDL_Renderer *renderer, SDL_Texture *charset, const char *text,int fontSize);

DialogResult textInputDialog(SDL_Renderer *renderer, SDL_Texture *charset, char *text,int bufSize,int fontSize,const char *header);

#endif //DONKEY_KONG_RENDER_UTIL_H
