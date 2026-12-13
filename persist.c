#include "persist.h"
#include <stdio.h>

// Write to file when the game state is changed
// Read from file (for game review after the game ends)

// Add all player state
bool write_state(char *path, game_state_t *game) {
    FILE *fp = fopen(path, "a");

    if (fp == NULL){
        perror("Unable to open file");
        return false;
    }
        
    hand_t* hand = game->hand;
    fprintf(fp, "\nGame state\n");
    fprintf(fp, "Dealer seat: %d\n", game->dealer);    
    if (hand != NULL) {
        fprintf(fp, "Round: %d | Pot: %d\n", (int)hand->round_status, hand->pot);
    }

    for (int i = 0; i < MAX_PLAYERS; i++) {
        player_t *player = &game->players[i];
        char *role;
        if (player->is_human) {
            role = "You";
        } else {
            role = "Bot";
        }
        fprintf(fp, "%s | Player ID %d | Chips: %d", role, player->id, player->chips);
        if (hand != NULL) {
            seat_t *seat = &hand->seats[0];
            fprintf(fp, " | Round bet: %d | Total bet: %d", seat->current_round_bet, seat->total_hand_bet);
            if (seat->status == SEAT_FOLDED) {
                fprintf(fp, " | Folded");
            }
            if (seat->status == SEAT_ALL_IN) {
                fprintf(fp, " | All-in");
            }
        }
    }
    if (fclose(fp) != 0) {
        return false;
    }
    return true;
}

// Read the history
bool review_game(char *path) {
    FILE *fp = fopen(path, "r");
    if (fp == NULL) {
        return false;
    }

    char line[128];
    while (fgets(line, sizeof line, fp) != NULL) {
        printf("%s", line);
    }

    if (fclose(fp) != 0) {
        return false;
    }
    return true;
}

// Clear the old history before add new
bool clear(char *path) {
    FILE *fp = fopen(path, "w");
    if (fp == NULL) {
        return false;
    }

    if (fclose(fp) != 0) {
        return false;
    }
    return true;
}