#pragma once

#include "bots.h"
#include <stdbool.h>

// Dont need id in player, access player by index in the array
typedef struct {
    int id;
    int chips;
    bool is_human;
    bot_t* bot;            // NULL for the human (replaces void* something)
} player_t;

decision_t valid_decision(char input[], turn_t* turn);

void player_decision(bot_t* bot, turn_t* turn); // cho vao UI
bool is_active(player_t player);
