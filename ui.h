#ifndef UI_H
#define UI_H

#include "player.h"
#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>

void drawPlayerInfo(SDL_Renderer *renderer, Player *player, float cameraX, float cameraY, TTF_Font *font);
void drawInfo(SDL_Renderer *renderer, float cameraX, float cameraY, float x, float y, char text[], TTF_Font *font);

#endif