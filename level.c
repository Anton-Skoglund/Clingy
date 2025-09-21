#include "level.h"
#include <math.h>

Surface surfaces[] = {
    {30, 430, 2500, 430, SURFACE_NORMAL},   // flat ground
    {500, 430, 700, 330, SURFACE_NORMAL},   // ramp up
    {700, 330, 1300, 330, SURFACE_NORMAL},  // flat platform
    {1300, 330, 1500, 430, SURFACE_NORMAL}, // ramp down
    {1300, 100, 1500, 100, SURFACE_HOOK},
    {1700, 100, 1900, 100, SURFACE_HOOK},
    {2000, 100, 2200, 100, SURFACE_NORMAL},
    {2500, 200, 2700, 200, SURFACE_HOOK},
    {3000, 200, 3200, 200, SURFACE_HOOK},
    {3400, 430, 5000, 430, SURFACE_NORMAL}, // flat ground
    {3800, 200, 4000, 200, SURFACE_HOOK},
    {5000, 430, 5200, 330, SURFACE_NORMAL}, // ramp up
    {5700, 430, 6000, 430, SURFACE_NORMAL}, // flat ground

};

int numSurfaces = sizeof(surfaces) / sizeof(surfaces[0]);

float cameraX = 0.0f;
float cameraY = 0.0f;

void resolveSurfaceCollision(Player *player)
{
    for (int i = 0; i < numSurfaces; i++)
    {
        Surface s = surfaces[i];

        // Skip hook surfaces for ground collision
        if (s.type == SURFACE_HOOK)
            continue;

        float dx = s.x2 - s.x1;
        float dy = s.y2 - s.y1;
        float angle = atan2f(dy, dx); // safe even for vertical surfaces
        float surfaceY = s.y1 + (dx != 0 ? dy / dx * (player->x - s.x1) : 0);

        // Simple bounding check
        float minX = fminf(s.x1, s.x2);
        float maxX = fmaxf(s.x1, s.x2);
        if (player->x + player->rx < minX || player->x - player->rx > maxX)
            continue;

        if (player->y + player->ry > surfaceY && player->y - player->ry < surfaceY + 1.0f)
        {
            player->onGround = 1;
            player->y = surfaceY - player->ry;

            // Velocity decomposition along slope
            float cosA = cosf(angle);
            float sinA = sinf(angle);

            float v_parallel = player->vx * cosA + player->vy * sinA;
            float v_perp = -player->vx * sinA + player->vy * cosA;

            if (v_perp > 0)
                v_perp = 0; // kill downward perpendicular velocity

            // Gravity along slope
            float gravityAccel = 0.5f;
            v_parallel += gravityAccel * sinA;

            // Rolling effect
            v_parallel += player->omega * player->rx * 0.2f;

            // Friction along slope
            float friction = 0.02f;
            if (fabsf(v_parallel) > friction)
                v_parallel -= (v_parallel > 0 ? friction : -friction);
            else
                v_parallel = 0;

            // Rebuild player velocity
            player->vx = v_parallel * cosA - v_perp * sinA;
            player->vy = v_parallel * sinA + v_perp * cosA;
        }
    }
}

// --- Collision handling (resolve surfaces, adjust velocity) ---
void handleCollisions(Player *player)
{
    player->onGround = 0;

    resolveSurfaceCollision(player);
}
