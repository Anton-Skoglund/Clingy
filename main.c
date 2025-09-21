#include "render.h"
#include "player.h"
#include "input.h"
#include "level.h"
#include "hook.h"
#include "state.h"
#include "config.h"

void isGameOver(Player *player, GameState *state)
{
    if (player->y > 550)
    {
        *state = STATE_MENU;
        player->x = 100;
        player->y = 430 - 25;
        player->vx = 0;
        player->vy = 0;
        hook.active = hook.attached = hook.locked = 0;
        player->onGround = 1;
    }
}

int main()
{
    SDL_Init(SDL_INIT_VIDEO);
    TTF_Init();

    TTF_Font *font = TTF_OpenFont("/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf", 24);
    TTF_Font *fontBig = TTF_OpenFont("/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf", 72);
    TTF_Font *fontSmall = TTF_OpenFont("/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf", 28);

    SDL_Window *window = SDL_CreateWindow("Rolling Ball Platformer",
                                          SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
                                          SCREEN_WIDTH, SCREEN_HEIGHT, SDL_WINDOW_SHOWN);

    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

    platformTexture = loadTexture(renderer, "./assets/platform.png");
    hookPlatformTexture = loadTexture(renderer, "./assets/hookPlatform.png");
    backgroundTexture = loadTexture(renderer, "./assets/background.png");

    Player player = {100, 430 - 25, 0, 0, 20, 20, 0, 0};
    GameState state = STATE_MENU;

    int running = 1;
    while (running)
    {
        handleInput(&player, &running, &state);

        if (state == STATE_MENU)
        {
            renderMenu(renderer, fontBig, fontSmall);
        }
        else if (state == STATE_PLAYING)
        {
            player.vy += 0.5f;
            player.x += player.vx;
            player.y += player.vy;

            handleCollisions(&player);
            updateHook(&player);
            isGameOver(&player, &state);

            cameraX = player.x - SCREEN_WIDTH / 2;
            cameraY = player.y - SCREEN_HEIGHT / 2;
            if (cameraX < 0)
                cameraX = 0;
            if (cameraY < 0)
                cameraY = 0;

            render(renderer, player, font);
        }
        SDL_Delay(16);
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}
