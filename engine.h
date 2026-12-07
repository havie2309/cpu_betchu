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

// Functions to implement
bool is_round_over(game_state_t* gs); 
bool is_hand_over(game_state_t* gs); 
bool is_valid_decision(); 
void apply_decision(); // update state with the new decision
card_t* get_shared_flipped_cards(game_state_t* gs); // Show the fliped card in a hand
card_t* get_player_cards(game_state_t* gs);