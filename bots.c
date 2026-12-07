#include "bots.h"
#include <stdio.h>
#include <stdlib.h>

bot_t* bot_init(bot_t* bot) {
    bot->difficulty = 0;
    bot->result_from_simulation = NULL;
    return bot;
}

decision_t bot_decision(bot_t* bot, turn_t* turn) {
    result_t *result = bot->result_from_simulation;
    int total = bot->result_from_simulation->total;
    if (bot->result_from_simulation == NULL || total == 0){
        return bot_decision_fallback(turn);
    } 
    if (turn->check) {
        return CHECK;
    }
    int cost = turn->to_call;
    if (turn->call){
        if (cost > turn->chip){
            // All-in
            cost = turn->chip;
        }
    } 

    double win_prob = ((result->wins + result->tie) / 2.0) / total;
    // The total pot after call
    double pot_total = turn->pot + cost;
    double contribution = 0.0;
    // Caculate the contribution
    if (pot_total > 0.0) {
        contribution = cost / pot_total;
    }

    if (win_prob > contribution) {
        if (turn->raise) {
            return RAISE;
        }
        if (turn->call) {
            return CALL;
        }
    }
    if (turn->fold){
        return FOLD;
    }
    return bot_decision_fallback(turn);
}

decision_t bot_decision_fallback(turn_t* turn) {
    if (turn->check || turn->call) {
        if (turn->fold && rand() % 2 == 0) {
            return FOLD;
        }
        return turn->check ? CHECK : CALL;
    }
    return FOLD;
}