#pragma once

#include <stdbool.h>
#include "engine.h"

// Write game state to a file specified by path
bool write_state(char *path, game_state_t *game);
// Display the logs for review
bool review_game(char *path);
// Clear the file
bool clear(char *path);
