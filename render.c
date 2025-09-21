#include "render.h"
#include "config.h"
#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include <SDL2/SDL_image.h>

SDL_Texture *platformTexture = NULL;
SDL_Texture *hookPlatformTexture = NULL;
SDL_Texture *backgroundTexture = NULL;

SDL_Texture *loadTexture(SDL_Renderer *renderer, const char *path)
{
    SDL_Surface *surface = IMG_Load(path);
    if (!surface)
    {
        printf("Failed to load image %s: %s\n", path, IMG_GetError());
        return NULL;
    }

    SDL_Texture *texture = SDL_CreateTextureFromSurface(renderer, surface);
    SDL_FreeSurface(surface);

    if (!texture)
        printf("Failed to create texture: %s\n", SDL_GetError());

    return texture;
}

void drawPlatform(SDL_Renderer *renderer, Surface s, float cameraX, float cameraY)
{
    float dx = s.x2 - s.x1;
    float dy = s.y2 - s.y1;
    float length = hypotf(dx, dy);
    float angle = atan2f(dy, dx) * (180.0f / M_PI);

    SDL_Rect dst;
    dst.x = (int)(s.x1 - cameraX);
    dst.y = (int)(s.y1 - cameraY);
    dst.w = (int)length;
    dst.h = 40;

    SDL_Point pivot = {0, 0};

    if (s.type == SURFACE_HOOK)
        SDL_RenderCopyEx(renderer, hookPlatformTexture, NULL, &dst, angle, &pivot, SDL_FLIP_NONE);
    else
        SDL_RenderCopyEx(renderer, platformTexture, NULL, &dst, angle, &pivot, SDL_FLIP_NONE);
}

void drawBackground(SDL_Renderer *renderer, SDL_Texture *bg, float cameraX, float cameraY, int screenW, int screenH)
{
    int texW, texH;
    SDL_QueryTexture(bg, NULL, NULL, &texW, &texH);

    int startX = (int)cameraX % texW;
    int startY = (int)cameraY % texH;

    for (int y = -startY; y < screenH; y += texH)
    {
        for (int x = -startX; x < screenW; x += texW)
        {
            SDL_Rect dst = {x, y, texW, texH};
            SDL_RenderCopy(renderer, bg, NULL, &dst);
        }
    }
}

void render(SDL_Renderer *renderer, Player player, TTF_Font *font)
{
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderClear(renderer);

    drawBackground(renderer, backgroundTexture, cameraX * 0.5f, cameraY * 0.5f, SCREEN_WIDTH, SCREEN_HEIGHT);

    for (int i = 0; i < numSurfaces; i++)
        drawPlatform(renderer, surfaces[i], cameraX, cameraY);

    // --- Hook ---
    if (hook.active)
    {
        SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
        if (hook.attached)
        {
            SDL_RenderDrawLine(renderer,
                               (int)(player.x - cameraX), (int)(player.y - cameraY),
                               (int)(hook.attachX - cameraX), (int)(hook.attachY - cameraY));
        }
        else
        {
            SDL_RenderDrawLine(renderer,
                               (int)(player.x - cameraX), (int)(player.y - cameraY),
                               (int)(hook.x - cameraX), (int)(hook.y - cameraY));
        }
    }

    // --- Draw player and hook (same as before) ---
    SDL_SetRenderDrawColor(renderer, 64, 64, 64, 255);
    drawCircle(renderer,
               (int)(player.x - cameraX),
               (int)(player.y - cameraY),
               player.rx);

    float lineLength = player.rx;
    player.rotation += player.omega;

    // drawPlayerInfo(renderer, &player, cameraX, cameraY, font);
    SDL_RenderPresent(renderer);
}

void renderMenu(SDL_Renderer *renderer, TTF_Font *fontBig, TTF_Font *fontSmall)
{
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderClear(renderer);
    drawBackground(renderer, backgroundTexture, 0, 0, SCREEN_WIDTH, SCREEN_HEIGHT);

    SDL_Color white = {255, 255, 255, 255};
    SDL_Color black = {0, 0, 0, 255};

    SDL_Surface *surf = TTF_RenderText_Solid(fontBig, "Clingy", black);
    SDL_Texture *text = SDL_CreateTextureFromSurface(renderer, surf);
    SDL_Rect dst = {(SCREEN_WIDTH - surf->w) / 2, 150, surf->w, surf->h};
    SDL_RenderCopy(renderer, text, NULL, &dst);
    SDL_FreeSurface(surf);
    SDL_DestroyTexture(text);

    surf = TTF_RenderText_Solid(fontSmall, "Press SPACE to Start", black);
    text = SDL_CreateTextureFromSurface(renderer, surf);
    dst.x = (SCREEN_WIDTH - surf->w) / 2;
    dst.y = 300;
    dst.w = surf->w;
    dst.h = surf->h;
    SDL_RenderCopy(renderer, text, NULL, &dst);
    SDL_FreeSurface(surf);
    SDL_DestroyTexture(text);

    // Info box
    SDL_Rect infoBox = {100, 400, SCREEN_WIDTH - 200, 220};
    SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 180);
    SDL_RenderFillRect(renderer, &infoBox);

    const char *infoLines[] = {
        "Controls:",
        "Space = Jump",
        "Left Mouse = Grappling Hook",
        "A/D = Swing",
        "Esc = Quit"};
    int numLines = sizeof(infoLines) / sizeof(infoLines[0]);

    for (int i = 0; i < numLines; i++)
    {
        surf = TTF_RenderText_Solid(fontSmall, infoLines[i], white);
        text = SDL_CreateTextureFromSurface(renderer, surf);
        SDL_Rect textRect = {infoBox.x + 20, infoBox.y + 20 + i * (surf->h + 5), surf->w, surf->h};
        SDL_RenderCopy(renderer, text, NULL, &textRect);
        SDL_FreeSurface(surf);
        SDL_DestroyTexture(text);
    }

    SDL_RenderPresent(renderer);
}
