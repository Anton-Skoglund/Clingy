#include "player.h"

// Draw a filled circle
void drawCircle(SDL_Renderer *renderer, int cx, int cy, int r)
{
    for (int w = -r; w <= r; w++)
    {
        for (int h = -r; h <= r; h++)
        {
            if (w * w + h * h <= r * r)
            {
                SDL_RenderDrawPoint(renderer, cx + w, cy + h);
            }
        }
    }
}
