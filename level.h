#ifndef LEVEL_H
#define LEVEL_H

#include "player.h"

typedef enum {
    SURFACE_NORMAL,
    SURFACE_HOOK
} SurfaceType;

typedef struct {
    float x1, y1;
    float x2, y2;
    SurfaceType type;
} Surface;

extern Surface surfaces[];
extern int numSurfaces;

extern float cameraX;
extern float cameraY;

void handleCollisions(Player *player);

#endif
