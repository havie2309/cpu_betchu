#include "engine.h"

/// Rename to game.c
#include "persist.h"
#include "bots.h"
#include <stdbool.h>
#define NUM_HUMAN 1
#define SMALL_BLIND_AMOUNT 5
#define BIG_BLIND_AMOUNT 10

void play_one_round(game_state_t* gs) {
    init_round(gs);
    if (gs->hand->round_status == PREFLOP) {
        post_blinds(gs);
    }
    while (!is_round_over(gs)) {
        int player_turn = gs->hand->round->turn;
        if (gs->players[player_turn].is_human) {
            // Prompt for user input: ui - Vy
            turn_t* turn;
            decision_t human_decision = player_decision(turn); // Them return amount 
            int amount;
            while(!is_valid_decision(gs, human_decision, player_turn, amount)) {
                // Ask for user input again - Vy
            }
            apply_decision(gs, human_decision, amount);
        } else {
            turn_t* turn; // Vy lam not
            int amount; // Vy lam not
            decision_t bot_d = bot_decision(gs->players[player_turn].bot, turn);
            if(!is_valid_decision(gs, bot_d, player_turn, amount)) {
                bot_d = FOLD;
            }
            apply_decision(gs, bot_d, amount);
        }
        write_state("game_log.txt", gs); // Log to file: persist
        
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
            write_state("game_log.txt", gs);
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
    // Make and init bots
int main() {
    player_t players[MAX_PLAYERS];
    init_player(players, MAX_PLAYERS); // VY VIET

    game_state_t* gs = malloc(sizeof(game_state_t));
    init_game(gs, players, SMALL_BLIND_AMOUNT, BIG_BLIND_AMOUNT);
    gs->players[0].is_human = true;

    for (int i=0; i<MAX_PLAYERS - 1; i++) {
        gs->players[i + 1].is_human = false;
    }

    for (int i=NUM_HUMAN; i<MAX_PLAYERS; i++) {
        bot_t* newBot=malloc(sizeof(bot_t));
        bot_init(newBot);
        gs->players[i+1].bot = newBot;
    }

    
    // Game Loop
    // Display game review: persist & ui



// Read game log after game finished
// if (!review_game("game_log.txt")) {
//     fprintf(stderr, "Could not read game log.\n");
// }
}