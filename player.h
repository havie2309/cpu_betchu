#pragma once

#include "bots.h"
#include <stdbool.h>

typedef struct {
    int id;
    int chips;
    bool is_human;
    bot_t* bot;            // NULL for the human (replaces void* something)
} player_t;

decision_t valid_decision(char input[], turn_t* turn);

void player_decision(bot_t* bot, turn_t* turn);
bool is_active(player_t player);
