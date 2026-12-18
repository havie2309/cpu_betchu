#include "ui.h"
#include "utils.h"
#include "engine.h"
#include <stdio.h>
#include <stdbool.h> 
#include <string.h>
#include "cal.h"


static void display_card(card_t card) {
    const char* ranks[] = {"?", "?", "2", "3", "4", "5", "6", "7", "8", "9", "10", "J", "Q", "K", "A"};
    const char* suits[] = {"♣", "♦", "♥", "♠"};
    printf("[%s %s] ", ranks[card.rank], suits[card.suit]);
}

void display_move(int player_id, decision_t move, int amount) {
    // Print out the player's decision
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
    printf("\n===== Pot: %d | Round: %d =====\n", hand->pot, gs->hand->round_status);
    printf("Table: ");
    // Display only the flipped cards
    for (int i = 0; i < count_flipped_cards(gs); i++) {
        display_card(hand->shared_cards[i]);
    }
    printf("\n");

    // Only show the other players' cards at showdown
    bool showdown = hand->round_status >= SHOWDOWN && count_players_in_hand(hand) > 1;

    // Display each player's chip and if they folded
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

// Show final chip counts, ranked from most to least chips
void display_end_game(game_state_t* gs) {
    int order[MAX_PLAYERS];
    for (int i = 0; i < MAX_PLAYERS; i++) {
        order[i] = i;
    }
    // Sort player ids by chips, most first
    for (int i = 0; i < MAX_PLAYERS - 1; i++) {
        for (int j = i + 1; j < MAX_PLAYERS; j++) {
            if (gs->players[order[j]].chips > gs->players[order[i]].chips) {
                int temp = order[i];
                order[i] = order[j];
                order[j] = temp;
            }
        }
    }

    printf("\n========== GAME OVER ==========\n");
    for (int rank = 0; rank < MAX_PLAYERS; rank++) {
        int id = order[rank];
        printf("%d. Player %d", rank + 1, id);
        if (gs->players[id].is_human) {
            printf(" (You)");
        }
        printf(" | Chips: %d", gs->players[id].chips);
        if (gs->players[id].chips == 0) {
            printf(" | Busted");
        }
        printf("\n");
    }

    int winner = order[0];
    if (!is_game_over(gs)) {
        // Game stopped early (human quit or busted)
        if (gs->players[0].chips == 0) {
            printf("You are out of chips. ");
        }
        printf("Player %d leads with %d chips.\n", winner, gs->players[winner].chips);
    } else if (gs->players[winner].is_human) {
        printf("You win with %d chips!\n", gs->players[winner].chips);
    } else {
        printf("Player %d wins with %d chips.\n", winner, gs->players[winner].chips);
    }
    printf("===============================\n");
}

// Turn a calculate7 score back into its hand name.
// The score is category * 15^5 + ranks, so dividing by 15 five times leaves the category.
static const char* hand_name(int score) {
    const char* names[] = {"High Card", "One Pair", "Two Pair", "Three of a Kind", "Straight",
                           "Flush", "Full House", "Four of a Kind", "Straight Flush"};
    int category = score;
    for (int i = 0; i < 5; i++) {
        category /= 15;
    }
    return names[category];
}


// Show the board, everyone's result and chip change for the hand that just ended.
// Call after distribute_pot and before clear_hand.
// chips_before = each player's chips when the hand started.
void display_end_hand(game_state_t* gs, const int chips_before[]) {
    hand_t* hand = gs->hand;
    bool showdown = count_players_in_hand(hand) > 1;

    // round_status was already moved past the last round played,
    // so look one round back to know how many cards were face up
    int flipped = 5;
    if (!showdown) {
        int shown[] = {0, 3, 4, 5, 5};
        flipped = shown[hand->round_status - 1];
    }

    printf("\n---------- Hand over ----------\n");
    printf("Table: ");
    for (int i = 0; i < flipped; i++) {
        display_card(hand->shared_cards[i]);
    }
    printf("\n");
    // Print out each player's info
    for (int i = 0; i < MAX_PLAYERS; i++) {
        seat_t* seat = &hand->seats[i];
        if (seat->status == SEAT_EMPTY) {
            continue;
        }
        printf("Player %d", i);
        if (gs->players[i].is_human) {
            printf(" (You)");
        }

        if (seat->status == SEAT_FOLDED) {
            printf(" | Folded");
        } else if (showdown) {
            card_t cards[7] = {seat->cards[0], seat->cards[1]};
            for (int j = 0; j < 5; j++) {
                cards[j + 2] = hand->shared_cards[j];
            }
            printf(" | ");
            display_card(seat->cards[0]);
            display_card(seat->cards[1]);
            printf("%s", hand_name(calculate7(cards)));
        }

        int change = gs->players[i].chips - chips_before[i];
        printf(" | Chips: %d", gs->players[i].chips);
        if (change > 0) {
            printf(" (+%d)", change);
        } else if (change < 0) {
            printf(" (%d)", change);
        }
        printf("\n");
    }
    printf("-------------------------------\n");
}


// Ask the human whether to play another hand.
// Returns false on 'n' or when there is no more input.
bool ask_continue() {
    char input[8];
    while (true) {
        printf("Play another hand? (y/n): ");
        if (fgets(input, sizeof input, stdin) == NULL) {
            return false;
        }
        // Throw away the rest of a long line
        if (strchr(input, '\n') == NULL) {
            int ch;
            do {
                ch = getchar();
            } while (ch != '\n' && ch != EOF);
        }
        if (input[0] == 'y') {
            return true;
        }
        if (input[0] == 'n') {
            return false;
        }
        printf("Invalid input. Type y or n.\n");
    }
}