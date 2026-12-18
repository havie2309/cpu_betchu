#include "engine.h"
#include "player.h"
#include "utils.h"
#include "cal.h"
#include <stdbool.h>
#include <stdlib.h>
#include <limits.h>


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
    // Continue until it reaches an active player or it loops one whole round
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
    // Count the number of active players
    for(int i=0; i< MAX_PLAYERS; i++) {
        if (is_active(gs->players[i])) {
            active_count ++;
        }
    }
    return active_count <= 1;
}

// Actionable seat does not include fold or all in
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
        // Handle preflop differently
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
        gs->hand->seats[i].has_acted = false;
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
    // Get the 5 community cards
    for (int i=0; i< 5; i++) {
        new_hand->shared_cards[i] = new_hand->cards_deck[top_of_deck];
        top_of_deck++;
    }
    // Initialise the seats
    for(int i=0; i<MAX_PLAYERS; i++) {
        // Get 2 cards for each seat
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

// Count players who can perform betting actions, does not include all-in.
int count_players_in_round(const hand_t* hand) {
    int count = 0;
    for (int i = 0; i < MAX_PLAYERS; i++) {
        if (hand->seats[i].status == SEAT_ACTIVE) {
            count++;
        }
    }
    return count;
}

// Move the money from player's chips to pot
void place_bet(game_state_t* gs, int player_index, int amount) {
    player_t* player = &gs->players[player_index];
    seat_t* seat = &gs->hand->seats[player_index];

    // Handle players who cannot afford the full amount, they goes all in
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

    place_bet(gs, small_blind, gs->small_blind_amount);
    place_bet(gs, big_blind, gs->big_blind_amount);

    // Recalculate the first turn in case a blind went all-in.
    gs->hand->round->turn = get_next_actionable_seat(big_blind, gs->hand->seats);
}

// Score a seat's best 5-card hand. Returns -1 if the seat can't win.
static int evaluate_seat(const seat_t* seat, const card_t shared_cards[5]) {
    if (seat->status == SEAT_EMPTY || seat->status == SEAT_FOLDED) {
        return -1;
    }

    // 2 hole cards + 5 shared cards
    card_t cards[7];
    cards[0] = seat->cards[0];
    cards[1] = seat->cards[1];
    for (int i = 0; i < 5; i++) {
        cards[i + 2] = shared_cards[i];
    }

    return calculate7(cards);
}

// Everyone else folded: the last player takes the whole pot.
// Only call when count_players_in_hand == 1.
static void distribute_to_last_player(game_state_t* gs) {
    hand_t* hand = gs->hand;
    for (int i = 0; i < MAX_PLAYERS; i++) {
        if (hand->seats[i].status == SEAT_ACTIVE || hand->seats[i].status == SEAT_ALL_IN) {
            gs->players[i].chips += hand->pot;
            hand->pot = 0;
            return;
        }
    }
}

// Award one pot layer to the best eligible hand(s).
// Odd chips go to the first winners left of the dealer.
static void distribute_layer(game_state_t* gs, int pot, const bool eligible[], const int score[]) {
    // Find the best score and how many players share it
    int best = -1;
    // Count the number of winners
    int winners = 0;
    for (int i = 0; i < MAX_PLAYERS; i++) {
        // Skip if not eligible
        if (!eligible[i]) {
            continue;
        }
        // Reset the best and winners count if there is a better score
        if (score[i] > best) {
            best = score[i];
            winners = 1;
        } else if (score[i] == best) {
            winners++;
        }
    }
    if (winners == 0) {
        return;
    }

    // Split evenly, then hand out leftover chips one at a time
    int share = pot / winners;
    int odd = pot % winners;
    for (int k = 1; k <= MAX_PLAYERS; k++) {
        int i = (gs->dealer + k) % MAX_PLAYERS;
        if (eligible[i] && score[i] == best) {
            int bonus = 0;
            // Bonus if the pot doesn't distribute evenly
            if (odd > 0) {
                bonus = 1;
                odd--;
            }
            gs->players[i].chips += share + bonus;
        }
    }
}

// Split the pot into layers (main pot + side pots) and award each one.
static void distribute_showdown(game_state_t* gs) {
    hand_t* hand = gs->hand;
    int contribution[MAX_PLAYERS];
    int score[MAX_PLAYERS]; // -1 = folded / empty
    // Get the contribution and score of each player
    for (int i = 0; i < MAX_PLAYERS; i++) {
        contribution[i] = hand->seats[i].total_hand_bet;
        score[i] = evaluate_seat(&hand->seats[i], hand->shared_cards);
    }

    // Calculate and distribute each layer
    while (true) {
        // Get the lowest level: smallest contribution of a live player
        int level = INT_MAX;
        for (int i = 0; i < MAX_PLAYERS; i++) {
            if (score[i] >= 0 && contribution[i] > 0 && contribution[i] < level) {
                level = contribution[i];
            }
        }

        // Take up to `level` from everyone, folded players included
        int pot = 0;
        bool eligible[MAX_PLAYERS];
        for (int i = 0; i < MAX_PLAYERS; i++) {
            if (score[i] >= 0 && contribution[i] >= level) {
                eligible[i] = true;
            } else {
                eligible[i] = false;
            }

            int take = level;
            if (contribution[i] < level) {
                take = contribution[i];
            }
            pot += take;
            contribution[i] -= take;
        }

        bool live_left = false;
        for (int i = 0; i < MAX_PLAYERS; i++) {
            if (score[i] >= 0 && contribution[i] > 0) {
                live_left = true;
            }
        }
        // No more layers is comming, so sweep in any money left if there are any
        if (!live_left) {
            for (int i = 0; i < MAX_PLAYERS; i++) {
                pot += contribution[i];
                contribution[i] = 0;
            }
            distribute_layer(gs, pot, eligible, score);
            break;
        }
        distribute_layer(gs, pot, eligible, score);
    }
    hand->pot = 0;
}

// Run when the hand is over
void distribute_pot(game_state_t* gs) {
    if (count_players_in_hand(gs->hand) == 1) {
        distribute_to_last_player(gs);
    } else {
        distribute_showdown(gs);
    }
}

// A betting round is over when every player who can still bet
// has matched the highest bet and had a chance to act.
bool is_round_over(game_state_t* gs) {
    hand_t* hand = gs->hand;

    // Everyone else folded
    if (count_players_in_hand(hand) <= 1) {
        return true;
    }

    int actionable = count_players_in_round(hand);
    for (int i = 0; i < MAX_PLAYERS; i++) {
        seat_t* seat = &hand->seats[i];
        if (seat->status != SEAT_ACTIVE) { 
            continue;
        }

        // Still owes chips: must call, raise or fold
        if (seat->current_round_bet < hand->round->current_highest_bet) {
            return false;
        }
        // Hasn't acted yet, and someone is left to bet against
        if (!seat->has_acted && actionable > 1) {
            return false;
        }
    }
    return true;
}

// A hand is over when only one player is left, or the river betting is done.
bool is_hand_over(game_state_t* gs) {
    if (count_players_in_hand(gs->hand) <= 1) {
        return true;
    }
    return gs->hand->round_status == SHOWDOWN;
}

// Check if a player is allowed to make this decision right now.
// amount = how much the raise adds on top of the current highest bet.
// Leave the amount as 0 if decision is not a raise.
bool is_valid_decision(game_state_t* gs, decision_t decision, int player_id, int amount) {
    hand_t* hand = gs->hand;
    round_t* round = hand->round;

    // Is the player id valid?
    if (player_id < 0 || player_id >= MAX_PLAYERS) {
        return false;
    }
    // Is this the player's turn?
    if (round->turn != player_id) {
        return false;
    }
    // Is the seat active in the game?
    seat_t* seat = &hand->seats[player_id];
    if (seat->status != SEAT_ACTIVE) {
        return false;
    }
    // Only a raise carries an amount
    if (decision != RAISE && amount != 0) {
        return false;
    }

    int to_call = round->current_highest_bet - seat->current_round_bet;
    int chips = gs->players[player_id].chips;

    switch (decision) {
        case FOLD:
            return true;
        case CHECK:
            return to_call == 0;
        case CALL:
            return to_call > 0;
        case RAISE: {
            // Can only raise if there are other opponents
            if (count_players_in_round(hand) <= 1) {
                return false;
            }
            // Can't raise negative amount
            if (amount <= 0) {
                return false;
            }
            int total = to_call + amount;
            // Can't bet more than the player has
            if (total > chips) {
                return false;
            }
            if (amount >= round->min_raise) {
                // A full raise
                return true;
            } else if (total == chips) {
                // Short raise, but all-in
                return true;
            } else {
                return false;
            }
        }
        default:
            return false;
    }
}

// Apply the decision of the player whose turn it is, then move the turn to the next person.
// amount = how much the raise adds on top of the current highest bet.
// Leave the amount as 0 if decision is not a raise.
void apply_decision(game_state_t* gs, decision_t decision, int amount) {
    hand_t* hand = gs->hand;
    round_t* round = hand->round;
    int player_id = round->turn;

    // Does nothing if the decision is invalid.
    if (!is_valid_decision(gs, decision, player_id, amount)) {
        return;
    }

    seat_t* seat = &hand->seats[player_id];
    int to_call = round->current_highest_bet - seat->current_round_bet;

    if (decision == FOLD) {
        seat->status = SEAT_FOLDED;
    } else if (decision == CALL) {
        // If the player don't have enough chips to call, place_bet handles it, they go all in
        place_bet(gs, player_id, to_call);
    } else if (decision == RAISE) {
        place_bet(gs, player_id, to_call + amount);
        round->current_highest_bet = seat->current_round_bet;
        // A short all-in raise doesn't change the min raise
        if (amount >= round->min_raise) {
            round->min_raise = amount;
        }
    }
    // CHECK changes nothing except has_acted

    seat->has_acted = true;
    round->turn = get_next_actionable_seat(player_id, hand->seats);
}

// Number of shared cards face up, based on the current round
int count_flipped_cards(game_state_t* gs) {
    switch (gs->hand->round_status) {
        case PREFLOP:
            return 0;
        case FLOP:
            return 3;
        case TURN:
            return 4;
        default:
            // RIVER and SHOWDOWN
            return 5;
    }
}

// Return a copy of the face-up shared cards, or NULL before the flop.
// Use count_flipped_cards for how many. Caller must free the returned card_t*.
card_t* get_shared_flipped_cards(game_state_t* gs) {
    int flipped = count_flipped_cards(gs);
    if (flipped == 0) {
        return NULL;
    }

    card_t* cards = malloc(sizeof(card_t) * flipped);
    for (int i = 0; i < flipped; i++) {
        cards[i] = gs->hand->shared_cards[i];
    }
    return cards;
}

// Return the 2 cards of a player.
// the card_t* points into the hand: don't free it, and don't use it after clear_hand.
card_t* get_player_cards(game_state_t* gs, int player_id) {
    if (player_id < 0 || player_id >= MAX_PLAYERS) {
        return NULL;
    }
    return gs->hand->seats[player_id].cards;
}