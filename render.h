#ifndef RENDER_H
#define RENDER_H

#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include "player.h"
#include "level.h"
#include "hook.h"
#include "state.h"

extern SDL_Texture *platformTexture;
extern SDL_Texture *hookPlatformTexture;
extern SDL_Texture *backgroundTexture;

SDL_Texture *loadTexture(SDL_Renderer *renderer, const char *path);

void drawPlatform(SDL_Renderer *renderer, Surface s, float cameraX, float cameraY);
void drawBackground(SDL_Renderer *renderer, SDL_Texture *bg, float cameraX, float cameraY, int screenW, int screenH);

void render(SDL_Renderer *renderer, Player player, TTF_Font *font);
void renderMenu(SDL_Renderer *renderer, TTF_Font *fontBig, TTF_Font *fontSmall);

#endif
