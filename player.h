#ifndef PLAYER_H
#define PLAYER_H

#include <SDL2/SDL.h>

typedef struct
{
    float x, y;     // Center position
    float vx, vy;   // Velocity
    int rx, ry;     // Radius
    int onGround;   // Is player on ground?
    float rotation; // Rotation angle for rolling effect
    float omega;    // Angular velocity
    float angle;    // Current angle
    float hooked;
} Player;

// Drawing
void drawCircle(SDL_Renderer *renderer, int cx, int cy, int r);

#endif
