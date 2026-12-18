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

// Check if the human input is valid, if not then ask again
decision_t valid_decision(char input[], turn_t* turn);
// Ask for human input and return a corresponding decision 
decision_t player_decision(turn_t* turn); 
// Check if player is active
bool is_active(player_t player);
// Init an array of players with num_player players
void init_player(player_t* players, int num_player); 
// Ask for the raise amount and return that number, ask again if input is invalid
int player_raise_amount(int min_raise, int max_raise);