#pragma once

#include <stdbool.h>
#include "engine.h"

bool write_state(char *path, game_state_t *game);
bool review_game(char *path);
bool clear(char *path);
