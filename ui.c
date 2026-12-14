#include "ui.h"
#include "utils.h"
#include "engine.h"
#include <stdio.h>
#include <stdbool.h> 


static void display_card(card_t card) {
    const char* ranks[] = {"?", "?", "2", "3", "4", "5", "6", "7", "8", "9", "10", "J", "Q", "K", "A"};
    const char suits[] = {'C', 'D', 'H', 'S'};
    printf("[%s-%c] ", ranks[card.rank], suits[card.suit]);
}

void display_move(int player_id, decision_t move, int amount) {
    if (move == FOLD) {
        printf("Player %d folds\n", player_id);
    } else if (move == CHECK) {
        printf("Player %d checks\n", player_id);
    } else if (move == CALL) {
        printf("Player %d calls\n", player_id);
    } else if (move == RAISE) {
        printf("Player %d raises by %d\n", player_id, amount);
    }
}

void display_table(game_state_t* gs) {
    hand_t* hand = gs->hand;
    printf("\n===== Pot: %d | Dealer: Player %d =====\n", hand->pot, gs->dealer);
    printf("Table: ");
    for (int i = 0; i < count_flipped_cards(gs); i++) {
        display_card(hand->shared_cards[i]);
    }
    printf("\n");

    // Only show the other players' cards at showdown
    bool showdown = hand->round_status >= SHOWDOWN && count_players_in_hand(hand) > 1;
    for (int i = 0; i < MAX_PLAYERS; i++) {
        seat_t* seat = &hand->seats[i];
        if (seat->status == SEAT_EMPTY) {
            continue;
        }
        printf("Player %d%s | Chips: %d", i, gs->players[i].is_human ? " (You)" : "", gs->players[i].chips);
        if (seat->status == SEAT_FOLDED) {
            printf(" | Folded");
        } else if (gs->players[i].is_human || showdown) {
            printf(" | ");
            display_card(seat->cards[0]);
            display_card(seat->cards[1]);
        }
        printf("\n");
    }
}