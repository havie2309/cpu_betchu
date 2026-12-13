#pragma once

#include <stdio.h>
#include <stdbool.h>
#include "utils.h"
#include "player.h"
#include "bots.h"
#include <time.h>

#define MAX_PLAYERS 6
// srand((unsigned int)time(NULL)); Goi trong main


typedef enum {
    SEAT_EMPTY,    // no one here / busted
    SEAT_ACTIVE,   // still in the hand
    SEAT_FOLDED,
    SEAT_ALL_IN
} seat_status_t;

// Player info in the game
typedef struct {
    card_t cards[2];
    int current_round_bet;
    int total_hand_bet;
    seat_status_t status;
    bool has_acted;
} seat_t;

typedef enum {
    PREFLOP,
    FLOP,
    TURN,
    RIVER,
    SHOWDOWN,
} round_status_t;

typedef struct {
    int current_highest_bet;   
    int min_raise; // Starts = big blind amount & increase = max amount raised in the round
    int turn;
} round_t;

typedef struct {
    card_t* cards_deck;
    card_t shared_cards[5];
    seat_t seats[MAX_PLAYERS];
    int pot;
    round_t* round; 
    round_status_t round_status; // Use this to calculate how many cards has been flipped
} hand_t;

typedef struct game_state {
    player_t* players;
    int dealer; // first player
    int small_blind_amount; 
    int big_blind_amount;
    hand_t* hand; // Deal in progress
} game_state_t;


// Take a game_state pointer, initialised with malloc by the caller
// Take a list of players, initialised and fill with values elsewhere
// Initialize a game with the specified players
void init_game(game_state_t* gs, player_t* players, int small_blind_amount, int big_blind_amount);

// Check if game is over: one one person left have money, others are all brankrupt. Call between hands, not in the middle of a hand.
bool is_game_over(game_state_t* gs);

// Move the dealer to the next person
void move_dealer(game_state_t* gs);

// Init a new hand with a shuffled card deck and put the pointer to it in game state
void init_hand(game_state_t* gs);
// Clean up and free all memory of a hand after its done
void clear_hand (game_state_t* gs);

// Start new round and put and put the pointer to it in hand
void init_round(game_state_t* gs);
// Clear and free any memory used in the round
void clear_round(game_state_t* gs);

// Count active players in hand
int count_players_in_hand(const hand_t* hand);
// Count active players in hand
int count_players_in_round(const hand_t* hand);

// Take the money out of blinds chips and put in the pot & change related state. Call at the start of hand.
void post_blinds(game_state_t* gs);

// Run when the hand is over
void distribute_pot(game_state_t* gs); 

// Check if round is over
bool is_round_over(game_state_t* gs); 
// Check if hand is over
bool is_hand_over(game_state_t* gs); 
// Check if a player is allowed to make this decision right now.
// amount = how much the raise adds on top of the current highest bet.
// Leave the amount as 0 if decision is not a raise.
bool is_valid_decision(game_state_t* gs, decision_t decision, int player_id, int amount); 
// Place a bet
void place_bet(game_state_t* gs, int player_index, int amount);
// Update state with the new decision
void apply_decision(game_state_t* gs, decision_t decision, int amount);

// Count how many shared cards are face up in the current round
int count_flipped_cards(game_state_t* gs);
// Return a copy of the face-up shared cards, or NULL before the flop.
// Use count_flipped_cards for how many. Caller must free it.
card_t* get_shared_flipped_cards(game_state_t* gs); 
// Return the 2 cards of a player.
// Points into the hand: don't free it, and don't use it after clear_hand.
card_t* get_player_cards(game_state_t* gs, int player_id);
