#include "engine.h"

/// Rename to game.c
#include "persist.h"
#include "bots.h"

player_t players[MAX_PLAYERS];

void play_one_round(game_state_t* gs) {
    init_round(gs);
    if (gs->hand->round_status == PREFLOP) {
        post_blinds(gs);
    }
    while (!is_round_over(gs)) {
        int turn = gs->hand->round->turn;
        if (gs->players[turn].is_human) {
            // Prompt for user input: ui
            // is_valid_decision? -> no: prompt again, yes, continue
            // apply_decision(): change the state, set the next turn
        } else {
            // decision = bot_decision();
            // is_valid_decision? -> no: default to fold, yes, continue
            // apply_decision(gs, decision, amount)
        }
        // Log to file: persist
    }
    clear_round(gs);
}

void play_one_hand(game_state_t* gs) {
    init_hand(gs);
    // Hand loop until all rounds is done
    while(true) {
        play_one_round(gs);
        gs->hand->round_status+=1;
        if (is_hand_over(gs)) {
            distribute_pot(gs);
            // Log to file the distributed pot: persist
            break;
        }
    }
    clear_hand(gs);
}

void game_loop(game_state_t* gs) {
    while (!is_game_over(gs)) {
        play_one_hand(gs);
        move_dealer(gs);
        // Check if human quits or runs out of chips -> yes -> break, no -> continue
    }
}

int main() {
    // Get user input: name, info, vv : ui
    // Make and init bots
    // init players
    // init gamestate
    // Game Loop
    // Display game review: persist & ui



// Read game log after game finished
// if (!review_game("game_log.txt")) {
//     fprintf(stderr, "Could not read game log.\n");
// }
}