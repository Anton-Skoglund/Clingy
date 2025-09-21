#include "ui.h"
#include <stdio.h>

void drawPlayerInfo(SDL_Renderer *renderer, Player *player, float cameraX, float cameraY, TTF_Font *font)
{
    char buffer[128];
    snprintf(buffer, sizeof(buffer), "X: %.1f  Y: %.1f  VX: %.2f  VY: %.2f",
             player->x, player->y, player->vx, player->vy);

    SDL_Color color = {0, 0,0, 255};
    SDL_Surface *textSurface = TTF_RenderText_Solid(font, buffer, color);
    SDL_Texture *texture = SDL_CreateTextureFromSurface(renderer, textSurface);
    SDL_Rect rect = {10, 10, textSurface->w, textSurface->h};
    SDL_RenderCopy(renderer, texture, NULL, &rect);

    SDL_FreeSurface(textSurface);
    SDL_DestroyTexture(texture);
}


void drawInfo(SDL_Renderer *renderer, float cameraX, float cameraY, float x, float y, char text[], TTF_Font *font)
{
    char buffer[128];
    snprintf(buffer, sizeof(buffer), text);

    SDL_Color color = {0, 0, 0, 255};
    SDL_Surface *textSurface = TTF_RenderText_Solid(font, buffer, color);
    SDL_Texture *texture = SDL_CreateTextureFromSurface(renderer, textSurface);
    SDL_Rect rect = {x, y, textSurface->w, textSurface->h};
    SDL_RenderCopy(renderer, texture, NULL, &rect);

    SDL_FreeSurface(textSurface);
    SDL_DestroyTexture(texture);
}