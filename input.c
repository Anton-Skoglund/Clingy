
#include "input.h"
#include <math.h>
#include "level.h"  // for cameraX, cameraY
#include "player.h" // for Hook
#include "hook.h"
#include "state.h"

extern Hook hook;

void handleInput(Player *player, int *running, GameState *state)
{
    SDL_Event e;
    while (SDL_PollEvent(&e))
    {

        if (e.type == SDL_QUIT)
            *running = 0;

        if (e.type == SDL_KEYDOWN)
        {

            if (e.key.keysym.sym == SDLK_ESCAPE)
                *running = 0;

            if (*state == STATE_MENU)
            {
                if (e.type == SDL_KEYDOWN && e.key.keysym.sym == SDLK_SPACE)
                {
                    *state = STATE_PLAYING;
                }
            }

            else if (*state == STATE_PLAYING)
            {
                if (e.key.keysym.sym == SDLK_SPACE)
                {
                    if (player->onGround)
                    {
                        player->vy = -10.0f; // jump
                        player->onGround = 0;
                    }
                }

                if (e.key.keysym.sym == SDLK_a)
                {
                    if (!player->onGround && player->hooked)
                    {
                        player->vx -= 0.5f; // swing left
                    }
                }

                if (e.key.keysym.sym == SDLK_d)
                {
                    if (!player->onGround && player->hooked)
                    {
                        player->vx += 0.5f; // swing right
                    }
                }
            }
        }

        // --- MOUSE HANDLING ---
        // In handleInput or in an update function
        // In handleInput or in an update function
        // --- Mouse handling ---
        int mouseState = SDL_GetMouseState(NULL, NULL);

        // Left mouse = shoot/release hook
        if (mouseState & SDL_BUTTON(SDL_BUTTON_LEFT))
        {
            if (!hook.active)
            {
                int mx, my;
                SDL_GetMouseState(&mx, &my);
                float mouseX = mx + cameraX;
                float mouseY = my + cameraY;

                float dx = mouseX - player->x;
                float dy = mouseY - player->y;

                float len = sqrtf(dx * dx + dy * dy);
                if (len > 0)
                {
                    dx /= len;
                    dy /= len;
                }

                // Fire hook
                hook.active = 1;
                hook.attached = 0;
                hook.locked = 0;
                hook.x = player->x;
                hook.y = player->y;
                hook.vx = dx * 15.0f;
                hook.vy = dy * 15.0f;
            }
        }
        else
        {
            // Release hook when LMB is released
            hook.active = 0;
            hook.attached = 0;
            hook.locked = 0;
        }

        // Right mouse = lock/unlock rope
        if (mouseState & SDL_BUTTON(SDL_BUTTON_RIGHT) || (e.type == SDL_KEYDOWN && e.key.keysym.sym == SDLK_LCTRL))
        {
            if (hook.active && hook.attached)
            {
                if (!hook.locked)
                {
                    hook.locked = 1;
                    float dx = hook.attachX - player->x;
                    float dy = hook.attachY - player->y;
                    hook.ropeLength = sqrtf(dx * dx + dy * dy);
                }
            }
        }
        else
        {
            // Unlock rope when RMB released
            hook.locked = 0;
        }
    }
}

/*
// --- KEYBOARD STATE (continuous) ---
const Uint8 *keys = SDL_GetKeyboardState(NULL);
float torque = 0.02f;
float airFactor = 1.5f;
float maxOmega = 0.2f;
float angFriction = 0.005f; // angular friction

int left = keys[SDL_SCANCODE_LEFT];
int right = keys[SDL_SCANCODE_RIGHT];

if (left)
{
    if (!player->onGround)
        player->omega -= torque * airFactor;
    else
        player->omega -= torque;
}
if (right)
{
    if (!player->onGround)
        player->omega += torque * airFactor;
    else
        player->omega += torque;
}

// Apply angular friction if neither left nor right is pressed
if (!left && !right)
{
    if (player->omega > 0)
    {
        player->omega -= angFriction;
        if (player->omega < 0)
            player->omega = 0;
    }
    else if (player->omega < 0)
    {
        player->omega += angFriction;
        if (player->omega > 0)
            player->omega = 0;
    }
}

// Clamp omega
if (player->omega > maxOmega)
    player->omega = maxOmega;
if (player->omega < -maxOmega)
    player->omega = -maxOmega;
    */
