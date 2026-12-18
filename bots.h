#pragma once
#include "utils.h"

typedef struct result {
    int wins;
    int tie;
    int total;
} result_t;

typedef struct bot {
    int difficulty;
    result_t* result_from_simulation;
} bot_t;

// Fill a struct bot with emty values
void bot_init(bot_t* bot);

// Make decision for the bot using the results from simulations
decision_t bot_decision(bot_t* bot, turn_t* turn); 

// A fall back if the bot cant make a proper decision
decision_t bot_decision_fallback(turn_t* turn);