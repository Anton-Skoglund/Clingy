#include "hook.h"
#include "level.h" // surfaces[], numSurfaces

Hook hook = {0};

void updateHook(Player *player)
{
    if (!hook.active)
        return;

    float maxLength = 200.0f;

    // --- 1. Move hook if not attached ---
    if (!hook.attached)
    {
        hook.x += hook.vx;
        hook.y += hook.vy;

        // --- A. Retract if too far from player ---
        float dxp = player->x - hook.x;
        float dyp = player->y - hook.y;
        float distToPlayer = sqrtf(dxp * dxp + dyp * dyp);

        if (distToPlayer > maxLength)
        {
            // Start retracting
            hook.vx = dxp / distToPlayer * 10.0f; // retract speed
            hook.vy = dyp / distToPlayer * 10.0f;

            // If close enough, reset hook
            if (distToPlayer < 10.0f)
            {
                hook.active = 0;
                hook.attached = 0;
            }
        }

        // --- C. Check collision with surfaces ---
        float hx0 = hook.x - hook.vx; // previous x
        float hy0 = hook.y - hook.vy; // previous y
        float hx1 = hook.x;
        float hy1 = hook.y;

        for (int i = 0; i < numSurfaces; i++)
        {
            Surface s = surfaces[i];

            float x0 = s.x1, y0 = s.y1;
            float x1 = s.x2, y1 = s.y2;

            float denom = (x0 - x1) * (hy0 - hy1) - (y0 - y1) * (hx0 - hx1);
            if (fabsf(denom) < 1e-6f)
                continue; // parallel

            float t = ((x0 - hx0) * (hy0 - hy1) - (y0 - hy0) * (hx0 - hx1)) / denom;
            float u = -((x0 - x1) * (y0 - hy0) - (y0 - y1) * (x0 - hx0)) / denom;

            if (t >= 0 && t <= 1 && u >= 0 && u <= 1)
            {
                // Intersection point
                hook.attached = 1;
                hook.attachX = x0 + t * (x1 - x0);
                hook.attachY = y0 + t * (y1 - y0);
                hook.vx = hook.vy = 0;

                // Compute rope length
                float dx = hook.attachX - player->x;
                float dy = hook.attachY - player->y;
                hook.ropeLength = sqrtf(dx * dx + dy * dy);

                break;
            }
        }
    }

    // --- 2. Rope physics if attached ---
    // --- 2. Rope physics if attached ---
    if (hook.attached)
    {
        float dx = hook.attachX - player->x;
        float dy = hook.attachY - player->y;
        float dist = sqrtf(dx * dx + dy * dy);

        player->hooked = 1;

        // Only act if rope is stretched
        if (dist > hook.ropeLength)
        {
            float nx = dx / dist;
            float ny = dy / dist;

            // Snap player back on the rope circle
            player->x = hook.attachX - nx * hook.ropeLength;
            player->y = hook.attachY - ny * hook.ropeLength;

            // Kill outward velocity (stop stretching further)
            float dot = player->vx * nx + player->vy * ny;
            if (dot < 0)
            {
                player->vx -= dot * nx;
                player->vy -= dot * ny;
            }
        }
        else
        {
            // Optional: add a pulling force even when slack
            float nx = dx / (dist + 0.0001f);
            float ny = dy / (dist + 0.0001f);
            float pullStrength = 0.2f; // tweak this
            player->vx += nx * pullStrength;
            player->vy += ny * pullStrength;
        }
    }
    else
    {
        player->hooked = 0;
    }
}