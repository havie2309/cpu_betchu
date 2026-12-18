#include "persist.h"
#include <stdio.h>


// Add all player state to a file specified by path
bool write_state(char *path, game_state_t *game) {
    FILE *fp = fopen(path, "a");

    if (fp == NULL){
        perror("Unable to open file");
        return false;
    }
        
    const char* round_names[] = {"Preflop", "Flop", "Turn", "River", "Showdown"};
    hand_t* hand = game->hand;
    fprintf(fp, "----------------------------------------\n");          // separator
    fprintf(fp, "Dealer: Player %d", game->dealer);
    if (hand != NULL) {
        fprintf(fp, " | Round: %s | Pot: %d", round_names[hand->round_status], hand->pot);
    }
    fprintf(fp, "\n");

    for (int i = 0; i < MAX_PLAYERS; i++) {
        player_t *player = &game->players[i];
        char *role;
        if (player->is_human) {
            role = "You";
        } else {
            role = "Bot";
        }
        fprintf(fp, "  %s | Player %d | Chips: %d", role, player->id, player->chips);
        if (hand != NULL) {
            seat_t *seat = &hand->seats[i]; 
            fprintf(fp, " | Round bet: %d | Total bet: %d", seat->current_round_bet, seat->total_hand_bet);
            if (seat->status == SEAT_FOLDED) {
                fprintf(fp, " | Folded");
            }
            if (seat->status == SEAT_ALL_IN) {
                fprintf(fp, " | All-in");
            }
        }
        fprintf(fp, "\n");
    }
    if (fclose(fp) != 0) {
        return false;
    }
    return true;
}

// Read the the logs and display
bool review_game(char *path) {
    FILE *fp = fopen(path, "r");
    if (fp == NULL) {
        return false;
    }

    printf("\n================ GAME REVIEW ================\n");
    char line[128];
    while (fgets(line, sizeof line, fp) != NULL) {
        printf("%s", line);
    }
    printf("============== END OF REVIEW ================\n");

    if (fclose(fp) != 0) {
        return false;
    }
    return true;
}

// Clear the file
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