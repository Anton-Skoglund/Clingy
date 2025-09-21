#ifndef HOOK_H
#define HOOK_H

typedef struct {
    float x, y;      // current position
    float vx, vy;    // velocity
    int active;      // is hook flying
    int attached;    // is it stuck to a surface
    int locked;      // is rope length locked
    float ropeLength; // locked rope length
    float attachX, attachY; // where it hit
} Hook;

extern Hook hook;

#endif
