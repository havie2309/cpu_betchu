#include "bots.h"
#include <stdio.h>
#include <stdlib.h>

void bot_init(bot_t* bot) {
    bot->difficulty = 0;
    bot->result_from_simulation = NULL;
}

decision_t bot_decision(bot_t* bot, turn_t* turn) {
    result_t* result = bot->result_from_simulation;
    if (result == NULL || result->total == 0) {
        return bot_decision_fallback(turn);
    }
    if (turn->to_call == 0) {
        return CHECK;
    }
    int cost = turn->to_call;
    if (cost > turn->chip) {
        cost = turn->chip;
    }
    // Calculate the contribution and fair share, compare with the probability of winning to decide
    double win_prob = (result->wins + result->tie / 2.0) / result->total;
    double pot_total = turn->pot + cost;
    double contribution = 0.0;
    if (pot_total > 0.0) {
        contribution = cost / pot_total;
    }

    double fair_share = 1.0/turn->num_players;
    if (win_prob > contribution || win_prob > fair_share) {
        return CALL;
    }
    return FOLD;
}

decision_t bot_decision_fallback(turn_t* turn) {
    if (turn->to_call == 0) {
        return CHECK;
    }
    if (rand() % 2 == 0) {
        return FOLD;
    }
    return CALL;
}