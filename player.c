#include "player.h"
#include <stdbool.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#define STARTING_CHIPS 100


bool is_active(player_t player) {
    return player.chips > 0;
}

decision_t valid_decision(char input[], turn_t* turn) {
    switch (input[0]) {
        case 'f': return FOLD;
        case 'k': return turn->to_call == 0 ? CHECK : INVALID;
        case 'c': return turn->to_call > 0  ? CALL  : INVALID;
        case 'r': return turn->max_raise > 0 ? RAISE : INVALID;
        default:  return INVALID;
    }
}

void init_player(player_t* players, int num_player) {
    for (int i = 0; i < num_player; i++) {
        players[i].id = i;
        players[i].chips = STARTING_CHIPS;
        players[i].is_human = (i == 0);
        players[i].bot = NULL;
        if (!players[i].is_human) {
            players[i].bot = malloc(sizeof(bot_t));
            bot_init(players[i].bot);
            // Higher difficulty gets more tickets, so more simulations
            players[i].bot->difficulty = i;
        }
    }
}

static void print_card(card_t card) {
    const char* ranks[] = {"?", "?", "2", "3", "4", "5", "6", "7", "8", "9", "10", "J", "Q", "K", "A"};
    const char* suits[] = {"♣", "♦", "♥", "♠"};
    printf("[%s %s] ", ranks[card.rank], suits[card.suit]);
}

static void skip_line(const char input[]) {
    if (strchr(input, '\n') == NULL) {
        int ch;
        do {
            ch = getchar();
        } while (ch != '\n' && ch != EOF);
    }
}

// Ask how much to raise, returns 0 if there is no more input
static int raise_amount(turn_t* turn) {
    char input[16];
    while (true) {
        printf("Raise by (%d - %d): ", turn->min_raise, turn->max_raise);
        if (fgets(input, sizeof input, stdin) == NULL) {
            return 0;
        }
        int amount = atoi(input);
        if (amount >= turn->min_raise && amount <= turn->max_raise) {
            return amount;
        }
        skip_line(input);
        printf("Invalid amount. Type again.\n");
    }
}

// Ask how much to raise on top of the current highest bet
// Returns 0 if there is no more input
int player_raise_amount(int min_raise, int max_raise) {
    char input[16];
    while (true) {
        printf("Raise by (%d - %d): ", min_raise, max_raise);
        if (fgets(input, sizeof input, stdin) == NULL) {
            return 0;
        }
        int amount = atoi(input);
        if (amount >= min_raise && amount <= max_raise) {
            return amount;
        }

        if (strchr(input, '\n') == NULL) {
            int ch;
            do {
                ch = getchar();
            } while (ch != '\n' && ch != EOF);
        }
        printf("Invalid amount. Type again.\n");
    }
}

decision_t player_decision(turn_t* turn) {
    char input[4];
    printf("\nYour cards: ");
    print_card(turn->cards[0]);
    print_card(turn->cards[1]);
    printf("\nTable: ");
    for (int i = 0; i < turn->num_shared; i++) {
        print_card(turn->shared[i]);
    }
    printf("\n");
    // Ask repeatedly until the player provides a valid decision
    while (true) {
        printf("Your chips: %d | Pot: %d | To call: %d\n", turn->chip, turn->pot, turn ->to_call);
        printf("Choose an action (k c r f): ");
        if (fgets(input, sizeof input, stdin) == NULL) {
            return turn->to_call == 0 ? CHECK : FOLD;
        }
        skip_line(input);
        decision_t decision = valid_decision(input, turn);
        if (decision == RAISE) {
            turn->amount = raise_amount(turn);
            // No more input
            if (turn->amount == 0) {
                return FOLD;
            }
        }
        if (decision != INVALID) {
            return decision;
        }
        printf("Invalid input. Type again.\n");
    }
}
