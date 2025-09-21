#ifndef INPUT_H
#define INPUT_H

#include <SDL2/SDL.h>
#include "player.h"
#include "state.h"

void handleInput(Player *player, int *running, GameState *state);

#endif
