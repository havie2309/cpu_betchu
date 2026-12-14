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

decision_t player_decision(turn_t* turn); // cho vao UI
bool is_active(player_t player);

void init_player(player_t* players, int num_player); // THEM PLAYER INIT

int player_raise_amount(int min_raise, int max_raise);