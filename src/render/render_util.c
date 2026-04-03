#include "render_util.h"
#include "../constants.h"
#include "SDL_events.h"
#include "stdlib.h"
#include "string.h"

void drawString(SDL_Renderer *renderer, int x, int y, const char *text,
                SDL_Texture *charset, int fontSize) {
  int px, py, c;
  SDL_Rect s, d;
  s.w = 8;
  s.h = 8;
  d.w = fontSize;
  d.h = fontSize;
  while (*text) {
    c = *text & 255;
    px = (c % 16) * 8;
    py = (c / 16) * 8;
    s.x = px;
    s.y = py;
    d.x = x;
    d.y = y;
    // render charset texture onto the screen surface
    SDL_RenderCopy(renderer, charset, &s, &d);
    x += fontSize;
    text++;
  }
}
void drawStringCentered(SDL_Renderer *renderer, int x, int y, const char *text,
                        SDL_Texture *charset, int fontSize) {
  int hOffset = (int)strlen(text) * fontSize / 2;
  drawString(renderer, x - hOffset, y, text, charset, fontSize);
}

// narysowanie na ekranie screen powierzchni sprite w punkcie (x, y)
// (x, y) to punkt �rodka obrazka sprite na ekranie
// draw a surface sprite on a surface screen in point (x, y)
// (x, y) is the center of sprite on screen
void drawSurface(SDL_Surface *surface, SDL_Surface *sprite, int x, int y) {
  SDL_Rect dest;
  dest.x = x - sprite->w / 2;
  dest.y = y - sprite->h / 2;
  dest.w = sprite->w;
  dest.h = sprite->h;
  SDL_BlitSurface(sprite, NULL, surface, &dest);
}

void drawPixel(SDL_Surface *surface, int x, int y, Uint32 color) {
  int bpp = surface->format->BytesPerPixel;
  Uint8 *p = (Uint8 *)surface->pixels + y * surface->pitch + x * bpp;
  *(Uint32 *)p = color;
}

void drawLine(SDL_Surface *surface, int x, int y, int l, int w, int h,
              Uint32 color) {
  for (int i = 0; i < l; i++) {
    drawPixel(surface, x, y, color);
    x += w;
    y += h;
  }
}

void drawRectangle(SDL_Renderer *renderer, int x, int y, int w, int h) {
  int i;
  for (i = y; i < y + h; i++)
    SDL_RenderDrawLine(renderer, x, i, x + w, i);
}
void drawChar(SDL_Renderer *renderer, int x, int y, char charCode,
              SDL_Texture *charset, int fontSize) {
  SDL_Rect s, d;
  s.x = (charCode % 16) * 8;
  s.y = (charCode / 16) * 8;
  s.w = 8;
  s.h = 8;
  d.x = x;
  d.y = y;
  d.w = fontSize;
  d.h = fontSize;
  SDL_RenderCopy(renderer, charset, &s, &d);
}

void alert(SDL_Renderer *renderer, SDL_Texture *charset, const char *text,
           int fontSize) {

  SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);

  short boxWidth = fontSize * strlen(text) + 2 * ALERT_PADDING;
  short boxHeight = fontSize + 2 * ALERT_PADDING;

  short x = SCREEN_WIDTH / 2 - boxWidth / 2;
  short y = SCREEN_HEIGHT / 2 - boxHeight / 2 + fontSize / 2;

  for (int i = 0; i < boxHeight; ++i) {
    SDL_RenderDrawLine(renderer, x, y + i, x + boxWidth, y + i);
  }
  drawStringCentered(renderer, SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2, text,
                     charset, fontSize);
}

DialogResult dialog(SDL_Renderer *renderer, SDL_Texture *charset,
                    const char *text, int fontSize) {
  alert(renderer, charset, text, fontSize);
  SDL_RenderPresent(renderer);
  SDL_Event e;
  while (1) {
    if (SDL_PollEvent(&e)) {
      if (e.type == SDL_KEYDOWN) {
        if (e.key.keysym.sym == SDLK_y) {
          return YES;
        } else if (e.key.keysym.sym == SDLK_n) {
          return NO;
        }
      } else if (e.type == SDL_QUIT) {
        return NO;
      }
    }
  }
}
DialogResult textInputDialog(SDL_Renderer *renderer, SDL_Texture *charset,
                             char *text, int bufSize, int fontSize,
                             const char *header) {
  SDL_Event e;
  int i = 0;

  int boxlen = strlen(text);
  if (boxlen > 400) {
    boxlen = 400;
  }
  int headerFontSize = fontSize;
  while (1) {
    if (SDL_PollEvent(&e)) {
      if (e.type == SDL_KEYDOWN) {
        if (e.key.keysym.sym == SDLK_RETURN) {
          return YES;
        } else if (e.key.keysym.sym == SDLK_BACKSPACE) {
          if (i > 0) {
            text[--i] = 0;
          }
        } else if (e.key.keysym.sym >= SDLK_SPACE &&
                   e.key.keysym.sym <= SDLK_z) {
          if (i < bufSize - 1) {
            text[i++] = e.key.keysym.sym;
            text[i] = 0;
          }
        }
      } else if (e.type == SDL_QUIT) {
        return NO;
      }
    }
    drawRectangle(renderer, SCREEN_WIDTH / 2 - boxlen / 2 - INPUT_PADDING,
                  SCREEN_HEIGHT / 2 - headerFontSize - 2 * INPUT_PADDING,
                  boxlen + 2 * INPUT_PADDING,
                  3 * INPUT_PADDING + headerFontSize + fontSize);
    drawStringCentered(renderer, SCREEN_WIDTH / 2,
                       SCREEN_HEIGHT / 2 - headerFontSize - INPUT_PADDING,
                       header, charset, headerFontSize);
    alert(renderer, charset, text, fontSize);
    SDL_RenderPresent(renderer);
  }
}
