#include "engine.h"

/// Rename to game.c
#include "persist.h"

player_t players[MAX_PLAYERS];

void play_one_round() {
    // Init round
    // Loop through each turn
    // Clear round
}

void play_one_hand(game_state_t* gs) {
    init_hand(gs);
    // Post blinds
    // Hand loop until all rounds is done
    while(true) {
        play_one_round();
        // Check if all active player has played: yes -> break
    }
    clear_hand(gs);
}

void game_loop() {
    // Play one hand
        // Check game over: yes -> break, no-> continue playing.
        // Check if human user quit or broke: yes-> break, no->continue playing.
}

int main() {
    // Get user input: name, info, vv
    // Make and init bots
    // init players
    // init gamestate
    // Game Loop
    // Display game review



// Read game log after game finished
// if (!review_game("game_log.txt")) {
//     fprintf(stderr, "Could not read game log.\n");
// }