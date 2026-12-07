#include "engine.h"
#include "player.h"
#include "utils.h"
#include "cal.h"
#include <stdbool.h>
#include <stdlib.h>
#include <limits.h>

/// Rename to state.c

void init_game(game_state_t* gs, player_t* players, int small_blind_amount, int big_blind_amount) {
    gs->players = players;
    gs->dealer = 0;
    gs->small_blind_amount = small_blind_amount; 
    gs->big_blind_amount = big_blind_amount;
    gs->hand = NULL;
}

static int get_next_active_player(int current_player, player_t* players){
    int holder = current_player;
    int next_active = holder;
    while(true) {
        holder = (holder + 1) % MAX_PLAYERS;
        if (holder == current_player) {
            // Break if it loops 1 round
            break;
        }
        if (is_active(players[holder])) {
            next_active = holder;
            break;
        }
    }
    return next_active;
}

static int get_small_blind(game_state_t* gs) {
    if (count_players_in_hand(gs->hand) == 2) {
        return gs->dealer;
    }

    return get_next_active_player(gs->dealer, gs->players);
}

static int get_big_blind(game_state_t* gs) {
    return get_next_active_player(get_small_blind(gs), gs->players);
}

// Set new dealer to be the next active player in gs_state
void move_dealer(game_state_t* gs) {
    gs->dealer = get_next_active_player(gs->dealer, gs->players);
}

bool is_game_over(game_state_t* gs) {
    int active_count = 0;
    for(int i=0; i< MAX_PLAYERS; i++) {
        if (is_active(gs->players[i])) {
            active_count ++;
        }
    }
    return active_count <= 1;
}

static int get_next_actionable_seat(int current, seat_t* seats) {
    for (int i = 1; i <= MAX_PLAYERS; i++) {
        int next = (current + i) % MAX_PLAYERS;
        if (seats[next].status == SEAT_ACTIVE) {
            return next;
        }
    }
    return -1;
}

// Start new round
void init_round(game_state_t* gs) {
    round_t* new_round = malloc(sizeof(round_t));
    new_round->min_raise = gs->big_blind_amount;
    if(gs->hand->round_status == PREFLOP) {
        new_round->turn = -1;
        new_round->current_highest_bet = gs->big_blind_amount;
    } else {
        new_round->turn = get_next_actionable_seat(gs->dealer, gs->hand->seats);
        new_round->current_highest_bet = 0;
    }
    gs->hand->round = new_round;
    // Reset each seat current bet to 0
    for(int i=0; i<MAX_PLAYERS; i++) {
        gs->hand->seats[i].current_round_bet = 0;
    }
}
// Clear and free any memory used in the round
void clear_round(game_state_t* gs) {
    free(gs->hand->round);
    gs->hand->round = NULL;
}

void init_hand(game_state_t* gs) {
    hand_t* new_hand = malloc(sizeof(hand_t));
    new_hand->cards_deck = shuffle_cards();
    int top_of_deck = 0;
    for (int i=0; i< 5; i++) {
        new_hand->shared_cards[i] = new_hand->cards_deck[top_of_deck];
        top_of_deck++;
    }
    // Initialise the seats
    for(int i=0; i<MAX_PLAYERS; i++) {
        for (int j=0; j<2; j++) {
            new_hand->seats[i].cards[j] = new_hand->cards_deck[top_of_deck];
            top_of_deck++;
        }
        new_hand->seats[i].current_round_bet = 0;
        new_hand->seats[i].total_hand_bet = 0;
        if (is_active(gs->players[i])) {
            new_hand->seats[i].status = SEAT_ACTIVE;
        } else {
            new_hand->seats[i].status = SEAT_EMPTY;
        }
        new_hand->seats[i].has_acted = false;

    }

    new_hand->pot = 0;
    new_hand->round = NULL;
    new_hand->round_status = PREFLOP;

    gs->hand = new_hand;
}

void clear_hand (game_state_t* gs) {
    clear_cards(gs->hand->cards_deck);
    clear_round(gs);
    free(gs->hand);

    gs->hand = NULL;
}

// Count players still competing in the current hand.
// Includes all-in players but excludes folded players.
int count_players_in_hand(const hand_t* hand) {
    int count = 0;
    for (int i = 0; i < MAX_PLAYERS; i++) {
        if (hand->seats[i].status == SEAT_ACTIVE ||
            hand->seats[i].status == SEAT_ALL_IN) {
            count++;
        }
    }
    return count;
}

// Count players who can perform betting actions.
int count_players_in_round(const hand_t* hand) {
    int count = 0;
    for (int i = 0; i < MAX_PLAYERS; i++) {
        if (hand->seats[i].status == SEAT_ACTIVE) {
            count++;
        }
    }
    return count;
}


static void post_blind(game_state_t* gs, int player_index, int amount) {
    player_t* player = &gs->players[player_index];
    seat_t* seat = &gs->hand->seats[player_index];

    // Handle players who cannot afford the full blind.
    if (amount > player->chips) {
        amount = player->chips;
    }

    player->chips -= amount;
    seat->current_round_bet += amount;
    seat->total_hand_bet += amount;
    gs->hand->pot += amount;

    if (player->chips == 0) {
        seat->status = SEAT_ALL_IN;
    }
}

void post_blinds(game_state_t* gs) {
    int small_blind = get_small_blind(gs);
    int big_blind = get_big_blind(gs);

    post_blind(gs, small_blind, gs->small_blind_amount);
    post_blind(gs, big_blind, gs->big_blind_amount);

    // Recalculate the first turn in case a blind went all-in.
    gs->hand->round->turn = get_next_actionable_seat(big_blind, gs->hand->seats);
}

static int evaluate_seat(const seat_t* seat, const card_t shared_cards[5]) {
    if (seat->status == SEAT_EMPTY ||
        seat->status == SEAT_FOLDED) {
        return -1;
    }

    card_t cards[7];

    cards[0] = seat->cards[0];
    cards[1] = seat->cards[1];

    for (int i = 0; i < 5; i++) {
        cards[i + 2] = shared_cards[i];
    }

    return calculate7(cards);
}

static void distribute_to_last_player(game_state_t* gs) {
    if (count_players_in_hand(gs->hand) != 1) {
        return;
    }

    hand_t* hand = gs->hand;

    for (int i = 0; i < MAX_PLAYERS; i++) {
        if (hand->seats[i].status == SEAT_ACTIVE ||
            hand->seats[i].status == SEAT_ALL_IN) {

            gs->players[i].chips += hand->pot;
            hand->pot = 0;
            return;
        }
    }
}

// Award one pot layer to the best eligible hand(s).
// Odd chips go to the first winners left of the dealer.
// Assumes calculate7: higher score = stronger hand.
static void distribute_layer(game_state_t* gs, int pot, const bool eligible[], const int score[]) {
    int best = -1;
    int winners = 0;
    for (int i = 0; i < MAX_PLAYERS; i++) {
        if (!eligible[i]) continue;
        if (score[i] > best) {
            best = score[i];
            winners = 1;
        } else if (score[i] == best) {
            winners++;
        }
    }
    if (winners == 0) return;

    int share = pot / winners;
    int odd = pot % winners;
    for (int k = 1; k <= MAX_PLAYERS; k++) {
        int i = (gs->dealer + k) % MAX_PLAYERS;
        if (eligible[i] && score[i] == best) {
            gs->players[i].chips += share + (odd > 0 ? 1 : 0);
            if (odd > 0) odd--;
        }
    }
}

static void distribute_showdown(game_state_t* gs) {
    hand_t* hand = gs->hand;
    int contribution[MAX_PLAYERS];
    int score[MAX_PLAYERS];   // -1 = folded / empty

    for (int i = 0; i < MAX_PLAYERS; i++) {
        contribution[i] = hand->seats[i].total_hand_bet;
        score[i] = evaluate_seat(&hand->seats[i], hand->shared_cards);
    }

    while (true) {
        // Next layer = smallest remaining contribution of a live player
        int level = INT_MAX;
        for (int i = 0; i < MAX_PLAYERS; i++) {
            if (score[i] >= 0 && contribution[i] > 0 && contribution[i] < level) {
                level = contribution[i];
            }
        }
        if (level == INT_MAX) break;

        int pot = 0;
        bool eligible[MAX_PLAYERS];
        for (int i = 0; i < MAX_PLAYERS; i++) {
            eligible[i] = score[i] >= 0 && contribution[i] >= level;
            int take = contribution[i] < level ? contribution[i] : level;
            pot += take;
            contribution[i] -= take;
        }

        // Top layer: sweep in dead money from folded seats
        bool live_left = false;
        for (int i = 0; i < MAX_PLAYERS; i++) {
            if (score[i] >= 0 && contribution[i] > 0) live_left = true;
        }
        if (!live_left) {
            for (int i = 0; i < MAX_PLAYERS; i++) {
                pot += contribution[i];
                contribution[i] = 0;
            }
        }

        distribute_layer(gs, pot, eligible, score);
    }
    hand->pot = 0;
}

void distribute_pot(game_state_t* gs) {
    if (count_players_in_hand(gs->hand) == 1) {
        distribute_to_last_player(gs);
    } else {
        distribute_showdown(gs);
    }
}